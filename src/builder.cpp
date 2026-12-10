#include "cono/builder.hpp"
#include "cono/build_filer.hpp"
#include "utils.hpp"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <json.hpp>
#include <mutex>
#include <thread>

Builder::Builder(const Building_Data &building_data, Build_Mode build_mode)
    : building_data(building_data), build_mode(build_mode) {}

void Builder::set_building_data(const Building_Data &building_data) {
  this->building_data = building_data;
}
void Builder::set_build_mode(Build_Mode build_mode) {
  this->build_mode = build_mode;
}

bool Builder::compile() {
  std::size_t next_source = 0;
  std::mutex mutex;
  std::mutex log_mutex;
  const Compiler &compiler = building_data.get_compiler();
  const Include_Dires &include_dirs = building_data.get_include_dirs();
  Sources sources = building_data.get_sources();
  const Output &output = building_data.get_output();
  Build_Mode mode = build_mode;
  if (mode == Build_Mode::EMPTY) {
    if (output.type == "debug")
      mode = Build_Mode::DEBUG;
    else if (output.type == "release")
      mode = Build_Mode::RELEASE;
    else if (output.type == "relwithdebinfo")
      mode = Build_Mode::RELWITHDEBINFO;
  }
  build_mode = mode;
  std::filesystem::path object_directory =
      std::filesystem::path(output.directory);
  std::filesystem::path dependency_directory =
      std::filesystem::path(output.directory);
  switch (build_mode) {
  case Build_Mode::DEBUG:
    object_directory /= "debug";
    dependency_directory /= "debug";
    break;
  case Build_Mode::RELEASE:
    object_directory /= "release";
    dependency_directory /= "release";
    break;
  case Build_Mode::RELWITHDEBINFO:
    object_directory /= "relwithdebinfo";
    dependency_directory /= "relwithdebinfo";
    break;
  case Build_Mode::EMPTY:
    break;
  }
  Build_Filter filter(building_data);
  building_data = filter.parse();
  const Sources &to_build_sources = building_data.get_sources();
  if (to_build_sources.empty()) {
    Print_Message message("Nothing to compile. All targets are up to date.",
                          MessageType::INFO, false, Color::bright_cyan);
    message.print();
    return false;
  }
  object_directory /= "obj";
  dependency_directory /= "temp";
  std::filesystem::create_directories(object_directory);
  std::filesystem::create_directories(dependency_directory);
  std::string command;
  command = compiler.program;
  command += " -std=" + compiler.standard;
  switch (build_mode) {
  case Build_Mode::DEBUG:
    command += " -g -O0";
    break;
  case Build_Mode::RELEASE:
    command += " -O2 -DNDEBUG";
    break;
  case Build_Mode::RELWITHDEBINFO:
    command += " -O2 -g";
    break;
  case Build_Mode::EMPTY:
    break;
  }
  for (const auto &flag : compiler.flags) {
    command += " " + flag;
  }
  for (const auto &include_dir : include_dirs) {
    command += " -I" + include_dir;
  }
  command += " -c";
  std::vector<std::thread> workers;
  const std::size_t thread_count =
      std::min(building_data.get_build().jobs, sources.size());
  for (std::size_t thread_index = 0; thread_index < thread_count;
       ++thread_index) {
    workers.emplace_back([&]() {
      while (true) {
        std::size_t source_index;
        {
          std::lock_guard<std::mutex> lock(mutex);
          if (next_source >= sources.size())
            return;
          source_index = next_source++;
        }
        std::filesystem::path source(sources.at(source_index));
        std::filesystem::path object = object_directory / source.stem();
        object += ".o";
        std::filesystem::path dependency = dependency_directory / source.stem();
        dependency += ".d";
        const auto location = std::find(
            to_build_sources.begin(), to_build_sources.end(), source.string());
        if (location != to_build_sources.end()) {
          std::string final_command = command + " " + source.string() + " -o " +
                                      object.string() + " -MMD -MF " +
                                      dependency.string();
          {
            std::lock_guard<std::mutex> lock(log_mutex);
            Print_Message message("[COMPILE] " + source.string(),
                                  MessageType::INFO, false, Color::cyan);
            message.print();
          }
          if (std::system(final_command.c_str()) != 0) {
            Print_Message message("Compilation Failed.\n Source file : " +
                                      source.string(),
                                  MessageType::ERROR, true, Color::white);
            message.print();
          } else {
            std::lock_guard<std::mutex> lock(log_mutex);
            Print_Message message("[OK] " + source.string(),
                                  MessageType::SUCCESS, false,
                                  Color::bright_green);
            message.print();
          }
        }
        {
          std::lock_guard<std::mutex> lock(mutex);
          object_files += " " + object.string();
        }
      }
    });
  }
  for (auto &worker : workers) {
    worker.join();
  }
  return true;
}

void Builder::link() {
  const Project &project = building_data.get_project();
  const Compiler &compiler = building_data.get_compiler();
  const Libraries &libraries = building_data.get_libraries();
  const Libraries_Dirs &libraries_dirs = building_data.get_libraries_dirs();
  const Output &output = building_data.get_output();
  std::filesystem::path output_directory = output.directory;
  switch (build_mode) {
  case Build_Mode::DEBUG:
    output_directory /= "debug";
    break;
  case Build_Mode::RELEASE:
    output_directory /= "release";
    break;
  case Build_Mode::RELWITHDEBINFO:
    output_directory /= "relwithdebinfo";
    break;
  case Build_Mode::EMPTY:
    break;
  }
  std::unordered_map<std::string, std::function<void()>> linkers;
  std::string command;
  linkers["executable"] = [&]() {
    command = compiler.program;
    command += !compiler.standard.empty() ? " -std=" + compiler.standard : "";
    for (const auto &flag : compiler.flags)
      command += " " + flag;
    command += object_files;
    for (const auto &libraries_dir : libraries_dirs)
      command += " -L" + libraries_dir;
    for (const auto &library : libraries)
      command += " -l" + library;
    command += " -o " + (output_directory / output.name).string();
  };
  linkers["static"] = [&]() {
    command = "ar rcs";
    command += " " + (output_directory / output.name).string() + ".a";
    command += object_files;
  };
  linkers["shared"] = [&]() {
    command = compiler.program;
    command += " -shared";
    command += !compiler.standard.empty() ? " -std=" + compiler.standard : "";
    for (const auto &flag : compiler.flags)
      command += " " + flag;
#ifndef _WIN32
    command += " -fPIC";
#endif
    command += object_files;
    for (const auto &libraries_dir : libraries_dirs)
      command += " -L" + libraries_dir;
    for (const auto &library : libraries)
      command += " -l" + library;
    command += " -o " + (output_directory / output.name).string();
#ifdef _WIN32
    command += ".dll";
#else
    command += ".so";
#endif
  };
  linkers.at(project.type)();
  std::filesystem::create_directories(output_directory);
  {
    Print_Message message("[LINK] " + output.name, MessageType::INFO, false,
                          Color::cyan);
    message.print();
  }
  if (std::system(command.c_str()) != 0) {
    Print_Message message("Linking failed.", MessageType::ERROR, true,
                          Color::white);
    message.print();
  }
  {
    Print_Message message("[OK] Linking completed", MessageType::SUCCESS, false,
                          Color::bright_green);
    message.print();
  }
}

void Builder::build() {
  if (this->compile()) {
    this->link();
  }
}