#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Source.h"
#include "Detector.h"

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
      bool on=on; //for now take on
    }
    else if (tag=="SOURCE")
    {
      std::string source_type;
      int year, month, day;
      double activity;
      int identifier;
      RadioactiveSource s(source_type, year, month, day, activity, identifier);
      sources.push_back(s);
    }
  }
}