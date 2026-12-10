#include "cono/builder.hpp"
#include "cono/building_data.hpp"
#include "cono/command.hpp"
#include "cono/config_parser.hpp"
#include "cono/project_struct.hpp"
#include "cono/version.hpp"
#include "utils.hpp"
#include <filesystem>

void cono_init(const Command_Paramaters &paramaters) {
  Config_Parser parser;
  parser.set_config_file_name(paramaters.config_file);
  parser.generate();
  Building_Data data = parser.parse();
  Project_Struct project_struct(data);
  project_struct.generate();
}

void cono_build(const Command_Paramaters &paramaters) {
  Config_Parser parser(paramaters.config_file);
  Building_Data &data = parser.parse();
  Builder builder(data, paramaters.build_mode);
  builder.build();
}

void cono_clean(const Command_Paramaters &paramaters) {
  Config_Parser parser(paramaters.config_file);
  Building_Data &data = parser.parse();
  std::filesystem::remove_all(
      std::filesystem::path(data.get_output().directory));
}

void cono_rebuild(const Command_Paramaters &paramaters) {
  cono_clean(paramaters);
  cono_build(paramaters);
}

void cono_help(const Command_Paramaters &paramaters) {
  (void)paramaters.config_file;
  Print_Message message(
      "Cono - C/C++ Build System\n\n"
      "Usage:\n"
      "    cono <command> [config] [build-mode]\n\n"
      "Commands:\n"
      "    init       Create a new configuration file\n"
      "    build      Build the project\n"
      "    clean      Remove build files\n"
      "    rebuild    Clean and build the project\n"
      "    update     Update the configuration file\n"
      "    help       Show this help message\n"
      "    version    Show Cono version\n\n"
      "Build Modes:\n"
      "    --debug    Build with debug information\n"
      "    debug      Build with debug information\n"
      "    --release  Build an optimized release build\n"
      "    release    Build an optimized release build\n"
      "    --rwdf     Build optimized with debug information\n"
      "    rwdf       Build optimized with debug information\n\n"
      "Options:\n"
      "    --help     Show this help message\n"
      "    --version  Show Cono version\n\n"
      "Config:\n"
      "    Default:   cono.json\n\n"
      "Examples:\n"
      "    cono init\n"
      "    cono init project.json\n"
      "    cono build\n"
      "    cono build --debug\n"
      "    cono build --release\n"
      "    cono build --rwdf\n"
      "    cono build project.json --debug\n"
      "    cono build --release project.json\n"
      "    cono clean\n"
      "    cono clean project.json\n"
      "    cono rebuild\n"
      "    cono rebuild project.json\n"
      "    cono update\n"
      "    cono update project.json\n"
      "    cono --help\n"
      "    cono --version\n",
      MessageType::DEFAULT, false, Color::cyan);
  message.print();
}

void cono_version(const Command_Paramaters &paramaters) {
  (void)paramaters.config_file;
  Print_Message message;
  std::string version = std::to_string(CONO_VERSION_MAJOR) + "." +
                        std::to_string(CONO_VERSION_MINOR) + "." +
                        std::to_string(CONO_VERSION_PATCH);
  message.set_message("cono version " + version);
  message.set_type(MessageType::INFO);
  message.set_exit(false);
  message.set_color(Color::bright_green);
  message.print();
  message.force_exit(EXITSUCCESS);
}

void cono_update(const Command_Paramaters &paramaters) {
  Config_Parser parser;
  parser.set_config_file_name(paramaters.config_file);
  parser.parse();
  parser.update();
}