# unitconv

A small C++17 command-line converter for temperature, distance, mass, time, speed, and digital storage units.

## Features

- Validated source and destination units
- Celsius, Fahrenheit, and Kelvin conversions
- SI decimal and IEC binary byte units
- No external dependencies

## Requirements

A C++17 compiler and CMake 3.16 or newer.

## Installation

```bash
cmake -S . -B build
cmake --build build
```

## Usage

```bash
./build/unitconv --help
./build/unitconv temperature C F 100
./build/unitconv distance km mi 5
./build/unitconv mass lb kg 12
./build/unitconv digital GiB MB 1
```

## Author

Astafofo — [GitHub](https://github.com/astafofo) · [Website](https://astafofo-site.vercel.app)
