#pragma once
#include <string>

class Sensor
{
private:
    std::string name;
    double minThreshold;
    double maxThreshold;
    double scale;
    double offset;

public:
    Sensor(std::string n, double minT, double maxT, double s = 1.0, double o = 0.0);
    double read();
    std::string getName();
    bool isWithinThreshold(double value);
};
