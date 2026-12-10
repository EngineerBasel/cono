#include "cono/source_scaner.hpp"
#include <algorithm>
#include <iostream>
#include <string>

bool Source_Scanner::is_excluded(const std::filesystem::path &path) const {
  for (const std::string &exclude_path : this->exclude) {
    if (path == std::filesystem::path(exclude_path)) {
      return true;
    }
  }
  return false;
}

Source_Scanner::Source_Scanner(const Exclude &exclude) : exclude(exclude) {}

void Source_Scanner::set_exclude(const Exclude &exclude) {
  this->exclude = exclude;
}

// void Source_Scanner::get_include_dirs(
//     Include_Dires &include_dirs, const std::filesystem::path &include_path) {
//   std::string include_dir = include_path.parent_path().string();
//   if (std::find(include_dirs.begin(), include_dirs.end(), include_dir) ==
//       include_dirs.end()) {
//     include_dirs.push_back(include_dir);
//   }
// }

void Source_Scanner::get_include_dirs(
    Include_Dires &include_dirs, const std::filesystem::path &include_path) {
  if (!include_path.has_parent_path()) {
    return;
  }
  std::filesystem::path parent_path = include_path.parent_path();
  int max_number = 2;
  do {
    std::string include_dir = parent_path.string();
    if (std::find(include_dirs.begin(), include_dirs.end(), include_dir) ==
        include_dirs.end()) {
      include_dirs.push_back(include_dir);
    }
    parent_path = parent_path.parent_path();
    --max_number;
  } while (parent_path != std::filesystem::path("."));
}

void Source_Scanner::scan(const std::filesystem::path &directory,
                          Building_Data &data) {
  Sources sources;
  Include_Dires include_dirs;
  std::filesystem::path include_parent = directory / "include";
  if (std::filesystem::exists(include_parent) &&
      std::filesystem::is_directory(include_parent) &&
      !std::filesystem::is_empty(include_parent)) {
    if (!is_excluded(include_parent)) {
      include_dirs.push_back(include_parent.string());
    }
  }
  auto iterator = std::filesystem::recursive_directory_iterator(directory);
  for (const auto &entry : iterator) {
    const auto &path = entry.path();
    if (entry.is_directory()) {
      if (is_excluded(path)) {
        iterator.disable_recursion_pending();
        continue;
      }
    } else {
      if (path.extension() == ".cpp" || path.extension() == ".c") {
        sources.push_back(path.string());
      }
      if (path.extension() == ".h" || path.extension() == ".hpp") {
        get_include_dirs(include_dirs, path);
      }
    }
  }
  data.set_sources(sources);
  data.set_include_dirs(include_dirs);
}