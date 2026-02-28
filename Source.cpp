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

bool RadioactiveSource::valid_type(const std::string& source_type) const
{
  return (source_type=="Na-22"||source_type=="Cs-136"||source_type=="Co-92"||source_type=="Am-241");
}

bool RadioactiveSource::valid_activity(double source_activity) const
{
  return (source_activity>=0.0);
}

bool RadioactiveSource::set_type(const std::string& source_type)
{
  if (!valid_type(source_type))
  {
    std::cerr<<"[Source] Invalid source type: "<<source_type<<
    " (allowed: Na-22, Cs-136, Co-92, Am-241). Keeping previous value.\n";
    return false;
  }
  type=source_type;
  return true;
}

bool RadioactiveSource::set_date(int recorded_year, int recorded_month, int recorded_day)
{
  if (!valid_date(recorded_year, recorded_month, recorded_day))
  {
    std::cerr<<"[Source] Invalid date: "<<recorded_year<<"-"<<recorded_month<<"-"<<recorded_day
    <<". Keeping previous value.\n";
    return false;
  }
  year=recorded_year;
  month=recorded_month;
  day=recorded_day;
  return true;
}

bool RadioactiveSource::set_activity(double activity)
{
  if (!valid_activity(activity))
  {
    std::cerr<<"[Source] Invalid activity: "<<activity<<" (must be >= 0). Keeping previous value.\n";
    return false;
  }
  activity_bq_per_kg=activity;
  return true;
}

bool RadioactiveSource::set_identifier(int new_identifier)
{
  if (new_identifier < 0)
  {
    std::cerr<<"[Source] Invalid identifier: "<<new_identifier<<" (must be >= 0). Keeping previous value.\n";
    return false;
  }
  source_identifier=new_identifier;
  return true;
}

void RadioactiveSource::print_data() const
{
  std::cout<<"RadioactiveSource: [type,date,activity,id] = ["<< type<< ",";
  std::cout<<std::setw(4)<<std::setfill('0')<<year<<"-"<<std::setw(2)<<std::setfill('0')<<month<<"-"
  <<std::setw(2) << std::setfill('0')<<day<<std::setfill(' ') << ",";
  std::cout<<activity_bq_per_kg<<" Bq/kg,"<<source_identifier<<"]\n";
}