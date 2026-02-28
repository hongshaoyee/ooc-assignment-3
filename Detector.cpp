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
  return (detector_type=="Scintillator"||detector_type =="Geiger"||detector_type=="Germanium"||detector_type=="Ionisation");
}

bool RadiationDetector::set_type(const std::string& detector_type)
{
  if (!valid_type(detector_type))
  {
    std::cerr<<"[Detector] Invalid detector type: "<<detector_type
    <<" (allowed: Scintillator, Geiger, Germanium, Ionisation). Keeping previous value.\n";
    return false;
  }
  type=detector_type;
  return true;
}

double RadiationDetector::efficiency_for_type() const
{
  if (type=="Geiger") return 0.15;
  else if (type=="Proportional") return 0.35;
  else if (type=="Germanium") return 0.50;
  else if (type=="Scintillator") return 0.80;
  return -1.0;
}

unsigned long long RadiationDetector::measure(const RadioactiveSource& source)
{
  if(!status) return 0ULL; // status is off
    // mean counts = activity * time_window * efficiency
  const double time_window=1.0; // seconds per measurement call
  double efficiency=efficiency_for_type(); 
  if (efficiency<0.0)
  {
    std::cerr<<"[Detector] Invalid detector type stored: " << type << "\n";
    return 0ULL;
  }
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
  if (status) { status_text="on"; }
  else { status_text="off"; }
  std::cout<<"RadiationDetector: [type,status]=["
  <<type<<","<<status_text<<"]\n";
}