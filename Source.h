#ifndef SOURCE_H
#define SOURCE_H

#include<iostream>
#include<string>
class RadioactiveSource
{
private:
  std::string type {"Na-22"};
  int year {2026};
  int month {1};
  int day {1};
  double activity_bq_per_kg {0.0};
  int source_identifier {0};
  bool valid_date(int recorded_year, int recorded_month, int recorded_day) const;
  bool valid_source_type(const std::string& source_type) const;
  bool valid_activity(double source_activity) const;
public:
  // Default constructor
  RadioactiveSource() = default;
  // Parameterised constructor
  RadioactiveSource(std::string source_type, int recorded_year, int recorded_month,
    int recorded_day, double source_activity, int identifier);

  // Destructor (in-line)
  ~RadioactiveSource() = default;
  // Getters (const)
  std::string get_type() const { return type; }
  int get_year() const { return year; }
  int get_month() const { return month; }
  int get_day() const { return day; }
  double get_activity() const { return activity_bq_per_kg; }
  int get_identifier() const { return source_identifier; }
  // Setters (return true if successful)
  bool set_type(const std::string& source_type);
  bool set_date(int recorded_year, int recorded_month, int recorded_day);
  bool set_activity(double activity);
  bool set_identifier(int new_identifier);
  void print_data() const;
};
#endif