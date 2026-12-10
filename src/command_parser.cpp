#include "cono/command_parser.hpp"
#include "utils.hpp"
#include <algorithm>
#include <filesystem>
#include <vector>

Command_Parser::Command_Parser(int argc, char **argv) : argc(argc), argv(argv) {
  this->command_paramaters.build_mode = Build_Mode::EMPTY;
}

void Command_Parser::set_args(int argc, char **argv) {
  this->argc = argc;
  this->argv = argv;
}

void Command_Parser::parse() {
  const std::vector<std::string> commands = {"init",    "build",   "clean",
                                             "rebuild", "update",  "help",
                                             "--help",  "version", "--version"};
  const std::vector<std::string> build_modes = {
      "--debug", "--release", "--rwdf", "debug", "release", "rwdf"};
  for (int i = 1; i < argc; ++i) {
    std::string argument = argv[i];
    if (std::find(commands.begin(), commands.end(), argument) !=
        commands.end()) {
      if (!this->command_paramaters.command.empty()) {
        Print_Message message("Multiple commands specified.",
                              MessageType::ERROR, true, Color::white);
        message.print();
      }
      this->command_paramaters.command = argument;
    } else if (std::find(build_modes.begin(), build_modes.end(), argument) !=
               build_modes.end()) {
      if (this->command_paramaters.build_mode != Build_Mode::EMPTY) {
        Print_Message message("Multiple build modes specified.",
                              MessageType::ERROR, true, Color::white);
        message.print();
      }
      if (argument == "--debug" || argument == "debug") {
        this->command_paramaters.build_mode = Build_Mode::DEBUG;
      } else if (argument == "--release" || argument == "release") {
        this->command_paramaters.build_mode = Build_Mode::RELEASE;
      } else if (argument == "--rwdf" || argument == "rwdf") {
        this->command_paramaters.build_mode = Build_Mode::RELWITHDEBINFO;
      }
    } else if (std::filesystem::path(argument).extension() == ".json") {
      if (!this->command_paramaters.config_file.empty()) {
        Print_Message message("Multiple config files specified.",
                              MessageType::ERROR, true, Color::white);
        message.print();
      }
      this->command_paramaters.config_file = argument;
    } else {
      Print_Message message("Unknown argument: " + argument, MessageType::ERROR,
                            true, Color::white);
      message.print();
    }
  }
}

Command_Paramaters &Command_Parser::get_paramaters() {
  return command_paramaters;
}