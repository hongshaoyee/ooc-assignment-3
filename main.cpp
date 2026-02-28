#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Source.h"
#include "Detector.h"

bool switch_on_off(const std::string& s, bool& out)
{
  if (s=="on")
  {
    out=true;
    return true;
  }
  if (s=="off")
  {
    out=false;
    return true;
  }
  return false;
}

bool used_identifier(const std::vector<RadioactiveSource>& sources, int identifier)
{
  for (std::size_t i=0; i<sources.size(); ++i)
  {
    if (sources[i].get_identifier()==identifier) return true;
  }
  return false;
}

bool read_config(const std::string& filename, RadiationDetector& detector, 
    std::vector<RadioactiveSource>& sources)
{
  std::ifstream fin(filename);
  if (!fin)
  {
    std::cerr<<"Error: cannot open config file: "<<filename<<"\n";
    return false;
  }
  std::string line;
  int num_of_line=0;
  bool detector_set = false;

  while (std::getline(fin, line))
  {
    ++num_of_line;
    // Skip empty lines and comments
    if (line.empty()) continue;
    if (line[0]=='#') continue;

    std::istringstream iss(line);
    std::string tag;
    iss>>tag;
    if (!iss) continue;
    if (tag=="DETECTOR")
    {
      std::string det_type, onoff;
      if (!(iss>>det_type>>onoff))
      {
        std::cerr<<"Config error (line "<<num_of_line<<
        "): DETECTOR line must be: DETECTOR <type> <ON/OFF>\n";
        return false;
      }
      bool on=false;
      if (!switch_on_off(onoff, on))
      {
        std::cerr<<"Config error (line "<<num_of_line<<"): detector status must be on/off\n";
        return false;
      }
      if (!detector.set_type(det_type))
      {
        std::cerr<<"Config error (line "<<num_of_line<<"): detector type invalid\n";
        return false;
      }
      detector.set_status(on);
      detector_set=true;
    }
    else if (tag=="SOURCE")
    {
      std::string source_type;
      int year, month, day;
      double activity;
      int identifier;
      if (!(iss>>source_type>>year>>month>>day>>activity>>identifier))
      {
        std::cerr<<"Config error (line"<<num_of_line<<
        "): SOURCE line must be SOURCE <type> <year> <month> <day> <activity> <identifier>\n";
        return false;
      }
      if (used_identifier(sources, identifier))
      {
        std::cerr<<"Config error (line"<<num_of_line<<"): identifier:"<<identifier
        <<"is used\n";
        return false;
      }
      RadioactiveSource s(source_type, year, month, day, activity, identifier);
      bool alert = false;
      if(s.get_type()!=source_type) alert=true;
      if(s.get_year()!=year||s.get_month()!=month||s.get_day()!=day) alert=true;
      if(s.get_activity()!=activity) alert=true;
      if(s.get_identifier()!=identifier) alert=true;
      if(alert)
      {
        std::cerr<<"Config error (line"<<num_of_line<<
        "): invalid SOURCE values (object kept defaults).\n";
        std::cerr<<"Error line:"<<line<<"\n";
        return false;
      }
      sources.push_back(s);
    }
    else
    {
      std::cerr<<"Config error (line"<<num_of_line<<"): unknown tag:"
      <<tag<<". Use DETECTOR or SOURCE as tag.\n";
      return false;
    }
  }
  if(!detector_set)
  {
    std::cerr<<"Config error: no detector in"<<filename<<"\n";
    return false;
  }
  if(sources.empty())
  {
    std::cerr<<"Config error: no source in"<<filename<<"\n";
    return false;
  }
  return true;
}

int main()
{
  std::string config_file="configuration.txt";
  RadiationDetector detector;
  std::vector<RadioactiveSource> sources;
  if(!read_config(config_file, detector, sources))
  {
    std::cerr<<"Configuration failed.\n";
    return 1;
  }
  std::cout<<"Sources\n";
  for (std::size_t i=0; i<sources.size(); ++i)
  {
    sources[i].print_data();
  }

  std::cout<<"\nDetector\n";
  detector.print_data();
  std::cout<<"\nMeasurements\n";
  for (std::size_t i=0; i<sources.size(); ++i)
  {
    unsigned long long count=detector.measure(sources[i]);
    std::cout<<"Source ID"<<sources[i].get_identifier()
    <<"("<<sources[i].get_type()<<"):"<<count<<"counts\n";
  }
  std::cout<<"\nTotal counts recorded:"<<detector.get_total_counts()<<"\n";
  return 0;
}