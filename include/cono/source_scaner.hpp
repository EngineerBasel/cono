#pragma once

#include "cono/building_data.hpp"

#include <filesystem>

class Source_Scanner {
public:
  Source_Scanner() = default;
  Source_Scanner(const Exclude &exclude);
  void set_exclude(const Exclude &exclude);
  void scan(const std::filesystem::path &directory, Building_Data &data);
  void get_include_dirs(Include_Dires& include_dirs, const std::filesystem::path &include_path);

private:
  Exclude exclude;
  bool is_excluded(const std::filesystem::path &path) const;
};