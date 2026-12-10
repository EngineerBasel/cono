#pragma once
#include <string>

enum class Build_Mode { EMPTY, DEBUG, RELEASE, RELWITHDEBINFO };

typedef struct Command_Paramaters {
  std::string command;
  std::string config_file;
  Build_Mode build_mode;
} Command_Paramaters;

class Command_Parser {
public:
  Command_Parser() = default;
  Command_Parser(int argc, char **argv);
  ~Command_Parser() = default;
  void set_args(int argc, char **argv);
  void parse();
  Command_Paramaters &get_paramaters();

private:
  Command_Paramaters command_paramaters;
  int argc;
  char **argv;
};