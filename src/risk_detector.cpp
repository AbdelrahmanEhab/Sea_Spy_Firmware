#include "risk_detector.h"
#include <numeric>
#include <cmath>

RiskDetector::RiskDetector(int stages)
    : stageCount(stages), unstableCount(0) {}

bool RiskDetector::evaluate(const std::vector<double> &values)
{
    double avg = std::accumulate(values.begin(), values.end(), 0.0) / values.size();

    double variance = 0.0;
    for (auto v : values)
    {
        variance += (v - avg) * (v - avg);
    }
    variance /= values.size();

    double riskScore = std::sqrt(variance) + (avg / 10.0); // fake but realistic formula

    bool risk = riskScore > 1.0;

    if (risk)
    {
        unstableCount++;
    }
    else
    {
        unstableCount = 0;
    }

    if (unstableCount >= stageCount)
        return true;
    return false;
}
