[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/3gZ4A3AO)
# Radioactive Source & Detector Simulator (PHYS30762 Assignment)

This program simulates measurements of radioactive sources using a selectable radiation detector. The program reads a simple configuration file that defines:
- one detector (type + ON/OFF)
- one or more radioactive sources (type + date + activity + identifier)

It then prints the loaded sources and detector, performs one measurement per source, and reports the total counts recorded.

## Files

- `main.cpp` – reads config, constructs objects, runs the measurement loop
- `Source.h / Source.cpp` – `RadioactiveSource` class (validation + printing)
- `Detector.h / Detector.cpp` – `RadiationDetector` class (validation + random number generator + measurement)
- `configuration.txt` – example input file


## Build / Compile

Compile with `g++` (C++11 or later works fine):
```cpp
g++ main.cpp Source.cpp Detector.cpp -o main.o
```
Run:
```cpp
./main.o
```
## How to use
The program expects a text file called configuration.txt in the same folder as the executable.
### Detector line (required)

Format:

`DETECTOR <type> <ON/OFF>`

Allowed detector types (as implemented in Detector.cpp):

`Geiger`

`Ionisation`

`Germanium`

`Scintillator`

Status must be exactly `ON` or `OFF`.

### Source lines (at least one required)

Format:

`SOURCE <type> <year> <month> <day> <activity> <identifier>`

Allowed source types (as implemented in Source.cpp):

`Na-22`

`Cs-136`

`Co-92`

`Am-241`

Notes:

-`activity` must be `>= 0`

-`identifier` must be unique across all sources in the config file

-dates are validated as: year > 0, month 1–12, day 1–31

-Lines starting with `#` and blank lines are treated as comments and ignored.

## What the program does

1. Reads configuration.txt

- Finds the DETECTOR ... line and configures a RadiationDetector

- Finds each SOURCE ... line and constructs a RadioactiveSource

- Validates all inputs; if any line is invalid, the program prints an error and exits

2. Prints a summary of loaded objects

- prints all sources using RadioactiveSource::print_data()

- prints detector using RadiationDetector::print_data()

3. Performs measurements

- for each source: calls detector.measure(source)

- if detector is OFF, it returns 0 counts

- if detector is ON, counts are randomly generated using a Poisson model:

- mean ≈ activity × (1 s) × efficiency(detector type)

- adds each measurement to total_counts

4. Prints total counts
## How to modify main() (for a user who wants to change sources/detector)
A. change the configuration file only

-Change detector type / status

Edit the DETECTOR line in configuration.txt, e.g.

`DETECTOR Germanium OFF`

-Change source types / activities / dates / IDs

Edit or add SOURCE lines, e.g.

`SOURCE Na-22 2026 02 26 50000 101`

`SOURCE Am-241 2025 11 29 5000 104`

Important: keep IDs unique (the program rejects duplicates).

B. change which config file is used

In main.cpp:

`std::string config_file="configuration.txt";`

change it to another file name, e.g.:

std::string config_file="my_config.txt";

C. bypass config and create objects directly in `main()`

You can skip `read_config(...)` and construct objects manually. e.g.:

```cpp
RadiationDetector detector{"Scintillator", true};

std::vector<RadioactiveSource> sources;
sources.emplace_back("Na-22", 2026, 2, 26, 50000.0, 101);
sources.emplace_back("Am-241", 2025, 11, 29, 5000.0, 104);
```
If you do this, you can remove the config-reading block and keep the measurement loop.
## Extending the program (adding a new detector/source type)

### Add a new detector type

1. In Detector.cpp, update `valid_type(...)` to include the new name.

2. In `efficiency_for_type()`, assign an efficiency for the new type.

3. Now it can be used in the config file as `DETECTOR <NewType>` ON.

### Add a new source type

1. In `Source.cpp`, update `valid_type(...)` to include the new name.

2. Now it can be used in the config file as `SOURCE <NewType> ...`.

## Validation
In this coursework the classes are designed as a library for another programmer to use in their own `main()`. Type mistakes such as providing an int where a `std::string` is expected are prevented at compile time by C++’s strong typing, so the code will not build and the user is forced to fix the call. For inputs that have the correct type but an invalid value (e.g. an unsupported source type, an impossible date, or negative activity/ID), the class provides runtime validation via setters: each setter checks the value, prints an explanatory message to `std::cerr`, returns `false`, and leaves the object unchanged. This prevents the object from entering an invalid state while still allowing the program to continue.

## Development log
1. Designed two classes:

- `RadioactiveSource` to store source properties (type/date/activity/id)

- `RadiationDetector` to store detector properties (type/status) and perform measurements

2. Implemented input validation in setters to prevent invalid object states.

3. Implemented printing methods so the program output is readable for debugging

4. Implemented `read_config(...)` to load a detector + multiple sources from a text file and to fail fast on invalid input.

5. Implemented a simple measurement model in `measure(...)`:

- OFF → 0 counts

- ON → Poisson random counts with mean = activity × time_window × efficiency

6. Tested the program by editing configuration.txt to try valid/invalid detector types, duplicate IDs, and invalid values.

# Disclosure of Delegation to Generative AI

The authors declare the use of generative AI in the research and writing process. According to the GAIDeT taxonomy (2025), the following tasks were delegated to GAI tools under full human supervision:

- Code generation

The GAI tool used was: ChatGPT 5.2.
Responsibility for the final manuscript lies entirely with the authors.
GAI tools are not listed as authors and do not bear responsibility for the final outcomes.
Declaration submitted by: Hansheng Ye
Additional note: Used Chatgpt 5.2 for debugging, tutoring classes and designing the README file.
   
