#include "cono/build_filer.hpp"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <utility>

static std::vector<std::filesystem::path>
read_dependencies(const std::filesystem::path &dependency_file_path) {
  std::ifstream dependency_file(dependency_file_path);
  if (!dependency_file.is_open()) {
    return {};
  }
  std::string line;
  std::string temp;
  while (std::getline(dependency_file, line)) {
    temp += line;
    if (!line.empty() && line.back() == '\\') {
      temp.pop_back();
      temp += " ";
      continue;
    }
    break;
  }
  std::size_t start_position = temp.find(":");
  if (start_position == std::string::npos) {
    return {};
  }
  std::string dependencies = temp.substr(start_position + 1);
  std::istringstream dependency_stream(dependencies);
  std::vector<std::filesystem::path> dependancy_pathes;
  std::string dependency;
  while (dependency_stream >> dependency) {
    dependancy_pathes.push_back(dependency);
  }
  return dependancy_pathes;
}

void Build_Filter::time_filter() {
  const Sources &sources = temp_data.get_sources();
  filtered_data = temp_data;
  Sources filtered_sources;
  std::vector<std::thread> work_threads;
  std::size_t threads_number =
      std::min(temp_data.get_build().jobs, sources.size());
  std::mutex index_mutex;
  std::mutex add_file_mutex;
  std::size_t next_source = 0;
  std::filesystem::path output_dir =
      std::filesystem::path(temp_data.get_output().directory) /
      temp_data.get_output().type;
  for (std::size_t index = 0; index < threads_number; ++index) {
    work_threads.emplace_back([&]() {
      while (true) {
        std::size_t source_index;
        {
          std::lock_guard<std::mutex> lock(index_mutex);
          if (next_source >= sources.size()) {
            return;
          }
          source_index = next_source++;
        }
        bool add_file = true;
        std::filesystem::path source(sources.at(source_index));
        std::filesystem::path object = output_dir / "obj" / source.stem();
        object += ".o";
        if (std::filesystem::exists(object)) {
          const auto &source_last_edit =
              std::filesystem::last_write_time(source);
          const auto &object_last_edit =
              std::filesystem::last_write_time(object);
          if (object_last_edit > source_last_edit) {
            add_file = false;
          }
        }
        if (add_file) {
          std::lock_guard<std::mutex> lock(add_file_mutex);
          filtered_sources.push_back(source.string());
        }
      }
    });
  }
  for (auto &work_thread : work_threads) {
    work_thread.join();
  }
  temp_data.set_sources(std::move(filtered_sources));
}

Build_Filter::Build_Filter(const Building_Data &building_data)
    : temp_data(building_data) {}

Build_Filter::Build_Filter(Building_Data &&building_data) {
  this->temp_data = std::move(building_data);
}

void Build_Filter::operator=(const Building_Data &building_data) {
  this->temp_data = building_data;
}

void Build_Filter::operator=(Building_Data &&building_data) {
  this->temp_data = std::move(building_data);
}

const Building_Data &Build_Filter::parse() {
  this->time_filter();
  filtered_data = std::move(temp_data);
  return std::move(this->filtered_data);
}

const Building_Data &Build_Filter::parse(const Building_Data &building_data) {
  this->temp_data = building_data;
  return this->parse();
}

const Building_Data &Build_Filter::parse(Building_Data &&building_data) {
  this->temp_data = std::move(building_data);
  return this->parse();
}