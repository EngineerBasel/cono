#pragma once

#include <cstddef>
#include <string>
#include <vector>

typedef struct Project {
  std::string name;
  std::string type;
} Project;

typedef struct Compiler {
  std::string program;
  std::string standard;
  std::vector<std::string> flags;
} Compiler;

using Sources = std::vector<std::string>;

using Include_Dires = std::vector<std::string>;

using Libraries = std::vector<std::string>;

using Libraries_Dirs = std::vector<std::string>;

using Exclude = std::vector<std::string>;

typedef struct Output {
  std::string directory;
  std::string name;
  std::string type;
} Output;

typedef struct Build {
  std::size_t jobs;
  bool hash;
} Build;

class Building_Data {
public:
  Building_Data() = default;
  Building_Data(const Building_Data &building_data);
  ~Building_Data() = default;
  void set_project(const Project &project);
  void set_compiler(const Compiler &compiler);
  void set_sources(const Sources &sources);
  void set_include_dirs(const Include_Dires &include_dirs);
  void set_libraries(const Libraries &libraries);
  void set_libraries_dirs(const Libraries_Dirs &libraries_dirs);
  void set_output(const Output &output);
  void set_build(const Build &build);
  void set_exclude(const Exclude &exclude);
  void debug();
  const Project &get_project() const;
  const Compiler &get_compiler() const;
  const Sources &get_sources() const;
  const Include_Dires &get_include_dirs() const;
  const Libraries &get_libraries() const;
  const Libraries_Dirs &get_libraries_dirs() const;
  const Output &get_output() const;
  const Build &get_build() const;
  const Exclude &get_exclude() const;
  Building_Data &operator=(const Building_Data &other) noexcept;
  Building_Data &operator=(Building_Data &&other) noexcept;

private:
  Project project;
  Compiler compiler;
  Sources sources;
  Include_Dires include_dirs;
  Libraries libraries;
  Libraries_Dirs libraries_dirs;
  Output output;
  Build build;
  Exclude exclude;
};