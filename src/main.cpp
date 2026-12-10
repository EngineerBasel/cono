#include "cono/cli.hpp"
#include "cono/version.hpp"
#include "utils.hpp"

int main(int argc, char *argv[]) {
  CLI cli(argc, argv);
  cli.parse();
  return 0;
}
