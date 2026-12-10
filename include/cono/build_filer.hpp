#pragma once

#include "cono/building_data.hpp"

class Build_Filter {
public:
  Build_Filter() = default;
  Build_Filter(const Building_Data &building_data);
  Build_Filter(Building_Data &&building_data);
  void operator=(const Building_Data &building_data);
  void operator=(Building_Data &&building_data);
  const Building_Data &parse();
  const Building_Data &parse(const Building_Data &building_data);
  const Building_Data &parse(Building_Data &&building_data);
  ~Build_Filter() = default;

protected:
  void time_filter();

private:
  Building_Data temp_data;
  Building_Data filtered_data;
};