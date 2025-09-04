#include "../sensor.h"
#include "../risk_detector.h"
#include <iostream>
#include <cassert>

void testSensorThreshold()
{
    Sensor s("TestSensor", 10.0, 20.0);
    assert(s.isWithinThreshold(15.0) == true);
    assert(s.isWithinThreshold(25.0) == false);
    std::cout << "testSensorThreshold passed." << std::endl;
}

void testRiskDetectionStable()
{
    RiskDetector d(3);
    std::vector<double> readings = {15.0, 25.0, 5.0};
    bool risk = d.evaluate(readings);
    assert(risk == false);
    std::cout << "testRiskDetectionStable passed." << std::endl;
}

void testRiskDetectionUnstable()
{
    RiskDetector d(2);
    std::vector<double> readings = {200.0, 300.0};
    bool risk1 = d.evaluate(readings);
    bool risk2 = d.evaluate(readings);
    assert(risk2 == true);
    std::cout << "testRiskDetectionUnstable passed." << std::endl;
}

int main()
{
    testSensorThreshold();
    testRiskDetectionStable();
    testRiskDetectionUnstable();

    std::cout << "All tests passed successfully." << std::endl;
    return 0;
}
