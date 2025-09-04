#pragma once
#include <vector>

class RiskDetector
{
private:
    int stageCount;
    int unstableCount;

public:
    RiskDetector(int stages);
    bool evaluate(const std::vector<double> &values);
};
