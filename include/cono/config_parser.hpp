#pragma once
#include "cono/building_data.hpp"
#include <string>

class Config_Parser {
public:
  Config_Parser();
  Config_Parser(const std::string &config_file_name);
  ~Config_Parser() = default;
  void set_config_file_name(const std::string &config_file_name);
  Building_Data &parse();
  void generate();
  void update();
  void debug();

private:
  Building_Data data;
  std::string config_file_name;
};