#include <prometheus/counter.h>
#include <prometheus/exposer.h>
#include <prometheus/gauge.h>
#include <prometheus/registry.h>

#include <chrono>
#include <random>
#include <thread>
#include <vector>
#include <string>
#include <map>

int main() {
    using namespace prometheus;

    Exposer exposer{"0.0.0.0:8080"};
    auto registry = std::make_shared<Registry>();
    exposer.RegisterCollectable(registry);

    // Create the Gauge family
    auto& sensor_family = BuildGauge()
        .Name("sensor_value")
        .Help("Simulated sensor readings")
        .Register(*registry);

    std::vector<std::string> sensor_names;
    std::vector<std::string> units = {"C", "bar", "V", "%", "rpm", "lux", "Pa", "m/s", "kg", "A", "Hz", "dB"};

    for (int i = 1; i <= 12; ++i) {
        sensor_names.push_back("sensor_" + std::to_string(i));
    }

    // Store pointers to the gauges
    std::vector<Gauge*> sensors(12, nullptr);

    for (int i = 0; i < 12; ++i) {
        std::map<std::string, std::string> labels;
        labels["sensor_id"] = sensor_names[i];
        labels["unit"] = units[i];

        sensors[i] = &sensor_family.Add(labels);
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(10.0, 90.0);   // Nice range for gauges

    while (true) {
        for (auto* s : sensors) {
            s->Set(dis(gen));
        }
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    return 0;
}