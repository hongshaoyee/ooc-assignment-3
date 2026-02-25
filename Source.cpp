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