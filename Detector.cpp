#include "Detector.h"
#include <iostream>
#include <ctime>

RadiationDetector::RadiationDetector() // Default constructor
{
  random_number.seed(static_cast<unsigned>(std::time(0))); // making a seed for number generator
}

RadiationDetector::RadiationDetector(std::string detector_type, bool on) : RadiationDetector() // Parametrised
{
  set_type(detector_type);
  set_status(on);
}

bool RadiationDetector::valid_type(const std::string& detector_type) const
{
  return (detector_type=="Scintillator"||detector_type =="Geiger"||detector_type=="Germanium");
}

bool RadiationDetector::set_type(const std::string& detector_type)
{
  if (!valid_type(detector_type))
  {
    std::cerr<<"[Source] Invalid detector type: "<<detector_type
    <<" (allowed: Scintillator, Geiger, Germanium). Keeping previous value.\n";
    return false;
  }
  type=detector_type;
  return true;
}