#include "cono/building_data.hpp"

class Project_Struct {
public:
  Project_Struct() = default;
  Project_Struct(const Building_Data &data);
  ~Project_Struct() = default;
  void set_building_data(const Building_Data &data);
  void generate();

private:
  Building_Data data;
};