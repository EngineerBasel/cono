#pragma once

#include <string>
#include <vector>

class CLI {
public:
  CLI() = default;
  CLI(int argc, char **argv);
  ~CLI() = default;
  void set_args(int argc, char **argv);
  void parse();

private:
  int argc;
  char **argv;
  std::string command;
};