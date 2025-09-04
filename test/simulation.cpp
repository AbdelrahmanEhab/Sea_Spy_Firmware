#include "../sensor.h"
#include "../risk_detector.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <random>

struct Node
{
    int id;
    Sensor ph;
    Sensor temp;
    Sensor uv;
    RiskDetector detector;
    int sampleIntervalMs; // adaptive sampling interval
    int baseIntervalMs;

    Node(int nodeId)
        : id(nodeId),
          ph("pH", 6.0, 9.0, 1.2, 0.1),
          temp("Temperature", 20.0, 30.0, 1.0, -0.2),
          uv("UV", 0.0, 3.0, 1.1, 0.0),
          detector(3),
          baseIntervalMs(500),
          sampleIntervalMs(500) {}

    std::vector<double> readSensors()
    {
        return {ph.read(), temp.read(), uv.read()};
    }

    void adjustSampling(bool riskDetected)
    {
        // increase frequency if risk is detected
        if (riskDetected)
            sampleIntervalMs = 250;
        else
            sampleIntervalMs = baseIntervalMs;
    }
};

int main()
{
    const int nodeCount = 3;
    std::vector<Node> nodes;
    for (int i = 0; i < nodeCount; ++i)
        nodes.emplace_back(i + 1);

    std::cout << "=== Adaptive Distributed Reef Monitoring Simulation ===" << std::endl;

    for (int t = 0; t < 20; ++t)
    { // simulate 20 cycles
        std::cout << "\nTime step: " << t + 1 << std::endl;

        std::vector<double> aggregatedReadings(3, 0.0);

        for (auto &node : nodes)
        {
            std::vector<double> readings = node.readSensors();

            std::cout << "Node " << node.id << ": ";
            for (size_t i = 0; i < readings.size(); ++i)
            {
                std::cout << readings[i] << "\t";
                aggregatedReadings[i] += readings[i];
            }

            bool risk = node.detector.evaluate(readings);
            node.adjustSampling(risk);

            if (risk)
                std::cout << "!! Local Risk !! ";
            else
                std::cout << "Stable ";

            std::cout << "(Next sample in " << node.sampleIntervalMs << "ms)";
            std::cout << std::endl;

            // simulate network latency for sending to coordinator
            std::this_thread::sleep_for(std::chrono::milliseconds(50 + node.id * 20));
        }

        // coordinator aggregation
        for (auto &val : aggregatedReadings)
            val /= nodeCount;

        std::cout << "Coordinator Aggregate: ";
        for (auto val : aggregatedReadings)
            std::cout << val << "\t";

        bool globalRisk = false;
        for (auto &node : nodes)
        {
            if (node.detector.evaluate(aggregatedReadings))
                globalRisk = true;
        }

        if (globalRisk)
            std::cout << "!! Global Risk !!";
        else
            std::cout << "Global System Stable";

        std::cout << std::endl;

        // adaptive wait: shortest sample interval among nodes
        int waitTime = 1000;
        for (auto &node : nodes)
            if (node.sampleIntervalMs < waitTime)
                waitTime = node.sampleIntervalMs;
        std::this_thread::sleep_for(std::chrono::milliseconds(waitTime));
    }

    std::cout << "=== Simulation Complete ===" << std::endl;
    return 0;
}
