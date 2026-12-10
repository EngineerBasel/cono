#pragma once
#include "cono/building_data.hpp"
#include "cono/command_parser.hpp"
#include <string>

class Builder {
public:
  Builder() = default;
  Builder(const Building_Data &building_data,
          Build_Mode build_mode = Build_Mode::EMPTY);
  ~Builder() = default;
  void set_building_data(const Building_Data &building_data);
  void set_build_mode(Build_Mode build_mode);
  void compile();
  void link();
  void build();

private:
  Building_Data building_data;
  std::string object_files;
  Build_Mode build_mode;
};