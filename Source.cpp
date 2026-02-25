#include "Source.h"
#include <iostream>
#include <iomanip>
RadioactiveSource::RadioactiveSource(std::string source_type, int recorded_year, int recorded_month, int recorded_day,
                                     double source_activity, int identifier)
{
  set_type(source_type);
  set_date(recorded_year, recorded_month, recorded_day);
  set_activity(source_activity);
  set_identifier(identifier);
}

bool RadioactiveSource::valid_date(int recorded_year, int recorded_month, int recorded_day) const
{
  if (recorded_year<=0) return false;
  if (recorded_month<1||recorded_month>12) return false;
  if (recorded_day<1||recorded_day>31) return false;
  return true;
}