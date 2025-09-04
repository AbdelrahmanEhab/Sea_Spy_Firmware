#include "sensor.h"
#include "risk_detector.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

int main()
{
    Sensor phSensor("pH", 6.0, 9.0);
    Sensor tempSensor("Temperature", 20.0, 30.0);
    Sensor uvSensor("UV", 0.0, 3.0);

    std::vector<Sensor> sensors = {phSensor, tempSensor, uvSensor};
    RiskDetector detector(3);

    while (true)
    {
        std::vector<double> readings;
        for (auto &s : sensors)
        {
            double value = s.read();
            readings.push_back(value);
            std::cout << s.getName() << ": " << value << std::endl;
        }

        bool risk = detector.evaluate(readings);
        if (risk)
        {
            std::cout << "!! Environmental Risk Detected !!" << std::endl;
        }
        else
        {
            std::cout << "System stable." << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::seconds(2));
        std::cout << "-----------------------------" << std::endl;
    }

    return 0;
}
