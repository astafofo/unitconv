#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

struct Unit {
    std::string category;
    double factor;
};

std::string normalize(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

const std::map<std::string, Unit>& units() {
    static const std::map<std::string, Unit> table{
        {"m", {"distance", 1}}, {"km", {"distance", 1000}},
        {"cm", {"distance", 0.01}}, {"mi", {"distance", 1609.344}},
        {"ft", {"distance", 0.3048}}, {"kg", {"mass", 1}},
        {"g", {"mass", 0.001}}, {"lb", {"mass", 0.45359237}},
        {"oz", {"mass", 0.028349523125}}, {"s", {"time", 1}},
        {"min", {"time", 60}}, {"h", {"time", 3600}},
        {"day", {"time", 86400}}, {"m/s", {"speed", 1}},
        {"km/h", {"speed", 1.0 / 3.6}}, {"mph", {"speed", 0.44704}},
        {"b", {"digital", 1}}, {"kb", {"digital", 1000}},
        {"mb", {"digital", 1e6}}, {"gb", {"digital", 1e9}},
        {"tb", {"digital", 1e12}}, {"kib", {"digital", 1024}},
        {"mib", {"digital", 1048576}}, {"gib", {"digital", 1073741824}},
        {"tib", {"digital", 1099511627776.0}}
    };
    return table;
}

double toCelsius(double value, const std::string& unit) {
    if (unit == "c") return value;
    if (unit == "f") return (value - 32.0) * 5.0 / 9.0;
    if (unit == "k") return value - 273.15;
    throw std::invalid_argument("temperature units must be C, F, or K");
}

double fromCelsius(double value, const std::string& unit) {
    if (unit == "c") return value;
    if (unit == "f") return value * 9.0 / 5.0 + 32.0;
    if (unit == "k") return value + 273.15;
    throw std::invalid_argument("temperature units must be C, F, or K");
}

int main(int argc, char* argv[]) {
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
        std::cout << "Usage: unitconv <category> <from-unit> <to-unit> <value>\n"
                     "Categories: temperature (C/F/K), distance (m/km/cm/mi/ft),\n"
                     "mass (kg/g/lb/oz), time (s/min/h/day), speed (m/s/km/h/mph),\n"
                     "digital (B/kB/MB/GB/TB or KiB/MiB/GiB/TiB; bytes).\n"
                     "Digital units use bytes, SI prefixes for kB and binary prefixes for KiB.\n";
        return 0;
    }
    if (argc != 5) {
        std::cerr << "unitconv: expected category, source unit, target unit, and value (try --help)\n";
        return 2;
    }
    try {
        const std::string category = normalize(argv[1]);
        const std::string from = normalize(argv[2]);
        const std::string to = normalize(argv[3]);
        std::size_t parsed = 0;
        const double value = std::stod(argv[4], &parsed);
        if (parsed != std::string(argv[4]).size()) throw std::invalid_argument("value is not a number");
        double result = 0;
        if (category == "temperature") {
            if (from != "c" && from != "f" && from != "k") throw std::invalid_argument("temperature units must be C, F, or K");
            if (to != "c" && to != "f" && to != "k") throw std::invalid_argument("temperature units must be C, F, or K");
            if (from == "k" && value < 0) throw std::invalid_argument("Kelvin cannot be below zero");
            const double celsius = toCelsius(value, from);
            if (celsius < -273.15) throw std::invalid_argument("temperature is below absolute zero");
            result = fromCelsius(celsius, to);
        } else {
            const auto& table = units();
            const auto source = table.find(from);
            const auto target = table.find(to);
            if (source == table.end() || target == table.end() ||
                source->second.category != category || target->second.category != category)
                throw std::invalid_argument("units do not belong to the requested category (try --help)");
            result = value * source->second.factor / target->second.factor;
        }
        if (!std::isfinite(result)) throw std::invalid_argument("converted value is outside the supported range");
        std::cout << std::setprecision(10) << value << ' ' << argv[2] << " = "
                  << result << ' ' << argv[3] << '\n';
    } catch (const std::exception& error) {
        std::cerr << "unitconv: " << error.what() << '\n';
        return 2;
    }
    return 0;
}
