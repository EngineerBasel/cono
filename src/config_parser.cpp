#include "cono/config_parser.hpp"
#include "cono/source_scaner.hpp"
#include "utils.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <json.hpp>
#include <thread>

typedef struct Init_Config {
  std::string project_name = "MyProject";
  std::string project_type = "executable";
  std::string compiler = "g++";
  std::string source_directory = "src";
  std::string build_directory = "build";
  std::string output_type = "debug";
  std::string output_name = "app";
} Init_Config;

std::string get_project_type() {
  std::string data = get_string_input("Project type:\n"
                                      "  1. executable     [exe]\n"
                                      "  2. shared Library [shared]\n"
                                      "  3. static Library [static]\n"
                                      "Select [default: \"executable\"]: ");
  data.erase(std::remove(data.begin(), data.end(), ' '), data.end());
  if (data.empty() || data == "1" || data == "executable" || data == "exe") {
    return "executable";
  }
  if (data == "2" || data == "shared") {
    return "shared";
  }
  if (data == "3" || data == "static") {
    return "static";
  }
  return get_project_type();
}

static std::string get_output_type() {
  std::string data = get_string_input("Output type:\n"
                                      "  1. debug         [debug]\n"
                                      "  2. release       [release]\n"
                                      "  3. relwithdebinfo [relwithdebinfo]\n"
                                      "Select [default: \"debug\"]: ");
  data.erase(std::remove(data.begin(), data.end(), ' '), data.end());
  if (data.empty() || data == "1" || data == "debug") {
    return "debug";
  }
  if (data == "2" || data == "release") {
    return "release";
  }
  if (data == "3" || data == "relwithdebinfo") {
    return "relwithdebinfo";
  }
  return get_output_type();
}

static void init_config_data(Init_Config &config_data) {
  config_data.project_name =
      get_string_input("Project name [default: \"MyProject\"]: ", "MyProject");
  config_data.project_type = get_project_type();
  config_data.compiler =
      get_string_input("Compiler [default: \"g++\"]: ", "g++");
  config_data.source_directory =
      get_string_input("Source directory [default: \"src\"]: ", "src");
  config_data.build_directory =
      get_string_input("Build directory [default: \"build\"]: ", "build");
  config_data.output_name =
      get_string_input("Output name [default: \"app\"]: ", "app");
  config_data.output_type = get_output_type();
}

Config_Parser::Config_Parser() : config_file_name("cono.json") {}

Config_Parser::Config_Parser(const std::string &config_file_name)
    : config_file_name(config_file_name) {}

void Config_Parser::set_config_file_name(const std::string &config_file_name) {
  this->config_file_name = config_file_name;
}

Building_Data &Config_Parser::parse() {
  std::ifstream config_file;
  config_file.open(config_file_name);
  if (!config_file.is_open()) {
    Print_Message message("Failed to open config file <" + config_file_name +
                              ">.",
                          MessageType::ERROR, true, Color::reset);
    message.print();
  }
  if (is_empty(config_file)) {
    Print_Message message("Config file <" + config_file_name + "> is empty.",
                          MessageType::ERROR, true, Color::reset);
    message.print();
    return data;
  }
  nlohmann::json config;
  config_file >> config;
  {
    Project project;
    project.name = config["project"]["name"];
    project.type = config["project"]["type"];
    data.set_project(project);
  }
  {
    Compiler compiler;
    compiler.program = config["compiler"]["program"];
    compiler.standard = config["compiler"]["standard"];
    compiler.flags =
        config["compiler"]["flags"].get<std::vector<std::string>>();
    data.set_compiler(compiler);
  }
  {
    Sources sources;
    sources = config["sources"].get<std::vector<std::string>>();
    data.set_sources(sources);
  }
  {
    Include_Dires include_dirs;
    if (config.contains("include_dirs"))
      include_dirs = config["include_dirs"].get<std::vector<std::string>>();
    else
      include_dirs = {};
    data.set_include_dirs(include_dirs);
  }
  {
    Libraries libraries;
    if (config.contains("libraries"))
      libraries = config["libraries"].get<std::vector<std::string>>();
    else
      libraries = {};
    data.set_libraries(libraries);
  }
  {
    Libraries_Dirs libraries_dirs;
    if (config.contains("libraries_dirs"))
      libraries_dirs = config["libraries_dirs"].get<std::vector<std::string>>();
    else
      libraries_dirs = {};
    data.set_libraries_dirs(libraries_dirs);
  }
  {
    Output output;
    output.name = config["output"]["name"];
    output.directory = config["output"]["directory"];
    output.type = config["output"]["type"];
    data.set_output(output);
  }
  {
    Build build;
    build.jobs = config["build"]["jobs"];
    build.hash = config["build"]["hash"];
    data.set_build(build);
  }
  {
    Exclude exclude;
    if (config.contains("exclude"))
      exclude = config["exclude"].get<Exclude>();
    else
      exclude = {};
    data.set_exclude(exclude);
  }
  config_file.close();
  return data;
}

void Config_Parser::generate() {
  std::ofstream config_file;
  config_file.open(config_file_name);
  if (!config_file.is_open()) {
    Print_Message message("Failed to create config file <" + config_file_name +
                              ">.",
                          MessageType::ERROR, true, Color::reset);
    message.print();
  }
  Init_Config config_data;
  init_config_data(config_data);
  nlohmann::ordered_json config;
  config["project"]["name"] = config_data.project_name;
  config["project"]["type"] = config_data.project_type;
  config["compiler"]["program"] = config_data.compiler;
  config["compiler"]["standard"] = "c++17";
  config["compiler"]["flags"] = nlohmann::json::array();
  config["compiler"]["flags"].push_back("-Wall");
  config["compiler"]["flags"].push_back("-Wextra");
  config["sources"] = nlohmann::json::array();
  config["sources"].push_back(config_data.source_directory + "/main.cpp");
  config["include_dirs"] = nlohmann::json::array();
  config["include_dirs"].push_back("include");
  config["libraries"] = nlohmann::json::array();
  config["libraries_dirs"] = nlohmann::json::array();
  config["output"]["directory"] = config_data.build_directory;
  config["output"]["name"] = config_data.output_name;
  config["output"]["type"] = config_data.output_type;
  config["build"]["jobs"] = std::thread::hardware_concurrency();
  config["build"]["hash"] = true;
  config["exclude"] = nlohmann::json::array();
  config_file << config.dump(4);
  config_file.close();
}

void Config_Parser::update() {
  Source_Scanner scanner;
  scanner.set_exclude(data.get_exclude());
  scanner.scan(".", data);
  std::ofstream config_file(this->config_file_name);
  if (!config_file.is_open()) {
    std::cerr << "Failed to open config file: " << this->config_file_name
              << '\n';
    return;
  }
  nlohmann::ordered_json config;
  config["project"]["name"] = data.get_project().name;
  config["project"]["type"] = data.get_project().type;
  config["compiler"]["program"] = data.get_compiler().program;
  config["compiler"]["standard"] = data.get_compiler().standard;
  config["compiler"]["flags"] = nlohmann::json::array();
  for (const auto &flag : data.get_compiler().flags) {
    config["compiler"]["flags"].push_back(flag);
  }
  config["sources"] = nlohmann::json::array();
  for (const auto &source : data.get_sources()) {
    config["sources"].push_back(source);
  }
  config["include_dirs"] = nlohmann::json::array();
  for (const auto &include_dir : data.get_include_dirs()) {
    config["include_dirs"].push_back(include_dir);
  }
  config["libraries"] = nlohmann::json::array();
  for (const auto &library : data.get_libraries()) {
    config["libraries"].push_back(library);
  }
  config["libraries_dirs"] = nlohmann::json::array();
  for (const auto &library_dir : data.get_libraries_dirs()) {
    config["libraries_dirs"].push_back(library_dir);
  }
  config["output"]["directory"] = data.get_output().directory;
  config["output"]["name"] = data.get_output().name;
  config["output"]["type"] = data.get_output().type;
  config["build"]["jobs"] = data.get_build().jobs;
  config["build"]["hash"] = data.get_build().hash;
  config["exclude"] = nlohmann::json::array();
  for (const auto &exclude : data.get_exclude()) {
    config["exclude"].push_back(exclude);
  }
  config_file << config.dump(4);
  config_file.close();
}

void Config_Parser::debug() {
  std::cout << "Config File: " << this->config_file_name << "\n";
  this->data.debug();
}