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

unsigned long long RadiationDetector::measure(const RadioactiveSource& source)
{
  if(!status) return 0; // status is off
    // mean counts = activity * time_window * efficiency
  const double time_window=1.0; // seconds per measurement call
  double efficiency=1.0; 
  double mean = source.get_activity()*time_window*efficiency;
  if (mean<0.0) mean=0.0; // avoid negative counts

  std::poisson_distribution<unsigned long long>dist(mean);
  unsigned long long new_counts=dist(random_number);
  total_counts+=new_counts;
  return new_counts;

}

void RadiationDetector::print_data() const
{
  std::string status_text;
  if (status) { status_text = "ON"; }
  else { status_text = "OFF"; }
  std::cout<<"RadiationDetector: [type, status, total_counts]=["
  <<type<<","<<status_text<<","<<total_counts<<"]\n";
}