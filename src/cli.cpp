#include "cono/cli.hpp"
#include "cono/command.hpp"
#include "cono/command_parser.hpp"
#include <functional>
#include <string>
#include <unordered_map>

using Command_Function = std::function<void(const Command_Paramaters &)>;

CLI::CLI(int argc, char **argv) : argc(argc), argv(argv) {}

void CLI::set_args(int argc, char **argv) {
  this->argc = argc;
  this->argv = argv;
}

void CLI::parse() {
  if (argc < 2) {
    Command_Paramaters paramaters;
    cono_help(paramaters);
    return;
  }
  std::unordered_map<std::string, Command_Function> commands = {
      {"init", cono_init},    {"build", cono_build},
      {"clean", cono_clean},  {"rebuild", cono_rebuild},
      {"help", cono_help},    {"version", cono_version},
      {"--help", cono_help},  {"--version", cono_version},
      {"update", cono_update}};
  Command_Parser parser(argc, argv);
  parser.parse();
  Command_Paramaters command_paramaters = parser.get_paramaters();
  if (command_paramaters.config_file.empty()) {
    command_paramaters.config_file = "cono.json";
  }
  auto command = commands.find(command_paramaters.command);
  if (command != commands.end()) {
    command->second(command_paramaters);
  } else {
    cono_help(command_paramaters);
  }
}