// Detector.h
#ifndef DETECTOR_H
#define DETECTOR_H

#include <string>
#include <random>
#include "Source.h"

class RadiationDetector
{
private:
  std::string type {"Geiger"};
  bool status {false}; // Default to be off
  unsigned long long total_counts {0};
  std::mt19937 random_number;
  bool valid_type(const std::string& detector_type) const;
  double efficiency_for_type() const;
public:
  // Default constructor
  RadiationDetector();
  // Parameterised constructor
  RadiationDetector(std::string detector_type, bool on);
  // Destructor (in-line)
  ~RadiationDetector()=default;
  // Getters (const)
  std::string get_type() const { return type; }
  bool get_status() const { return status; }
  unsigned long long get_total_counts() const { return total_counts; }
  // Setters (true if successful)
  bool set_type(const std::string& detector_type);
  void set_status(bool on) { status = on; }
  // If ON: return random counts (and add to total). If OFF: return 0.
  unsigned long long measure(const RadioactiveSource& source);
  void print_data() const;
};

#endif