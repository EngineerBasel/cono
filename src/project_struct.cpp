#include "cono/project_struct.hpp"
#include <filesystem>

Project_Struct::Project_Struct(const Building_Data &data) : data(data) {}

void Project_Struct::set_building_data(const Building_Data &data) {
  this->data = data;
}

void Project_Struct::generate() {
  std::filesystem::path project_path;
  project_path = std::filesystem::current_path();
  std::filesystem::create_directories(project_path /
                                      data.get_output().directory);
  if (!data.get_include_dirs().empty()) {
    for (const std::string &include_dir : data.get_include_dirs()) {
      std::filesystem::create_directories(project_path / include_dir);
    }
  }
  if (!data.get_libraries_dirs().empty()) {
    for (const std::string &libraries_dirs : data.get_libraries_dirs()) {
      std::filesystem::create_directories(project_path / libraries_dirs);
    }
  }
  if (!data.get_sources().empty()) {
    for (const std::string &source : data.get_sources()) {
      std::filesystem::path source_path(source);
      if (source_path.has_parent_path()) {
        std::filesystem::create_directories(project_path /
                                            source_path.parent_path());
      }
    }
  }
}