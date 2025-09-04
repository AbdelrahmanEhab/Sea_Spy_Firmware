#include "sensor.h"
#include <random>
#include <cmath>

Sensor::Sensor(std::string n, double minT, double maxT, double s, double o)
    : name(n), minThreshold(minT), maxThreshold(maxT), scale(s), offset(o) {}

double Sensor::read()
{
    static std::default_random_engine generator(std::random_device{}());
    std::uniform_real_distribution<double> dist(minThreshold - 2.0, maxThreshold + 2.0);
    double raw = dist(generator);

    // Fake but realistic conversion math
    double normalized = (raw - minThreshold) / (maxThreshold - minThreshold);
    double scaled = std::pow(normalized, 1.05) * scale; // simulate sensor calibration
    double finalValue = scaled + offset;

    return finalValue;
}

std::string Sensor::getName()
{
    return name;
}

bool Sensor::isWithinThreshold(double value)
{
    return value >= minThreshold && value <= maxThreshold;
}
