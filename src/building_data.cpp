#include "cono/building_data.hpp"
#include <iostream>
#include <utility>

Building_Data::Building_Data(const Building_Data &building_data) {
  this->project = building_data.project;
  this->compiler = building_data.compiler;
  this->sources = building_data.sources;
  this->include_dirs = building_data.include_dirs;
  this->libraries = building_data.libraries;
  this->libraries_dirs = building_data.libraries_dirs;
  this->output = building_data.output;
  this->build = building_data.build;
  this->exclude = building_data.exclude;
}

void Building_Data::set_project(const Project &project) {
  this->project.name = project.name;
  this->project.type = project.type;
}

void Building_Data::set_compiler(const Compiler &compiler) {
  this->compiler.program = compiler.program;
  this->compiler.standard = compiler.standard;
  this->compiler.flags = compiler.flags;
}

void Building_Data::set_sources(const Sources &sources) {
  this->sources = sources;
}

void Building_Data::set_include_dirs(const Include_Dires &include_dirs) {
  this->include_dirs = include_dirs;
}

void Building_Data::set_libraries(const Libraries &libraries) {
  this->libraries = libraries;
}

void Building_Data::set_libraries_dirs(const Libraries_Dirs &libraries_dirs) {
  this->libraries_dirs = libraries_dirs;
}

void Building_Data::set_output(const Output &output) { this->output = output; }

void Building_Data::set_build(const Build &build) { this->build = build; }

void Building_Data::set_exclude(const Exclude &exclude) {
  this->exclude = exclude;
}

void Building_Data::debug() {
  std::cout << "Project:\n";
  std::cout << "  Name: " << this->project.name << "\n";
  std::cout << "  Type: " << this->project.type << "\n\n";
  std::cout << "Compiler:\n";
  std::cout << "  Program: " << this->compiler.program << "\n";
  std::cout << "  Standard: " << this->compiler.standard << "\n";
  std::cout << "  Flags:\n";
  for (const auto &flag : this->compiler.flags) {
    std::cout << "    " << flag << "\n";
  }
  std::cout << "\n";
  std::cout << "Sources:\n";
  for (const auto &source : this->sources) {
    std::cout << "  " << source << "\n";
  }
  std::cout << "\n";
  std::cout << "Include Dirs:\n";
  for (const auto &include_dir : this->include_dirs) {
    std::cout << "  " << include_dir << "\n";
  }
  std::cout << "\n";
  std::cout << "Libraries:\n";
  for (const auto &library : this->libraries) {
    std::cout << "  " << library << "\n";
  }
  std::cout << "\n";
  std::cout << "Libraries Dirs:\n";
  for (const auto &library_dir : this->libraries_dirs) {
    std::cout << "  " << library_dir << "\n";
  }
  std::cout << "\n";
  std::cout << "Output:\n";
  std::cout << "  Directory: " << this->output.directory << "\n";
  std::cout << "  Name: " << this->output.name << "\n";
  std::cout << "  Type: " << this->output.type << "\n\n";
  std::cout << "Build:\n";
  std::cout << "  Jobs: " << this->build.jobs << "\n";
  std::cout << "  Hash: " << std::boolalpha << this->build.hash << "\n";
  std::cout << "Exclude:\n";
  for (const std::string &exclude_dir : this->exclude) {
    std::cout << "  " << exclude_dir << "\n";
  }
}

const Project &Building_Data::get_project() const { return this->project; }

const Compiler &Building_Data::get_compiler() const { return this->compiler; }

const Sources &Building_Data::get_sources() const { return this->sources; }

const Include_Dires &Building_Data::get_include_dirs() const {
  return this->include_dirs;
}

const Libraries &Building_Data::get_libraries() const {
  return this->libraries;
}

const Libraries_Dirs &Building_Data::get_libraries_dirs() const {
  return this->libraries_dirs;
}

const Output &Building_Data::get_output() const { return this->output; }

const Build &Building_Data::get_build() const { return this->build; }

const Exclude &Building_Data::get_exclude() const { return this->exclude; }

Building_Data &Building_Data::operator=(const Building_Data &other) noexcept {
  this->project = other.project;
  this->compiler = other.compiler;
  this->sources = other.sources;
  this->include_dirs = other.include_dirs;
  this->libraries = other.libraries;
  this->libraries_dirs = other.libraries_dirs;
  this->output = other.output;
  this->build = other.build;
  this->exclude = other.exclude;
  return *this;
}

Building_Data &Building_Data::operator=(Building_Data &&other) noexcept {
  this->project = std::move(other.project);
  this->compiler = std::move(other.compiler);
  this->sources = std::move(other.sources);
  this->include_dirs = std::move(other.include_dirs);
  this->libraries = std::move(other.libraries);
  this->libraries_dirs = std::move(other.libraries_dirs);
  this->output = std::move(other.output);
  this->build = std::move(other.build);
  this->exclude = std::move(other.exclude);
  return *this;
}