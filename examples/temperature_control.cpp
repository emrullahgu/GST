#include <iostream>
#include <memory>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "Logger.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== Sıcaklık Kontrol Sistemi Simülasyonu ===\n\n";
    
    // Configure logger
    Logger::getInstance().setLogLevel(LogLevel::INFO);
    Logger::getInstance().setLogFile("temperature_control.log");
    
    // Create simulation
    SimulationCore sim;
    
    // Create temperature sensor with realistic behavior
    auto tempSensor = std::make_shared<Sensor>("RoomTempSensor", SensorType::TEMPERATURE);
    tempSensor->setRange(15.0, 35.0);
    tempSensor->setNoise(0.3);  // ±0.3°C measurement noise
    
    // Custom temperature profile (simulating room heating/cooling)
    tempSensor->setReadingFunction([](double time) {
        // Start at 18°C, gradually warm up
        return 18.0 + 0.01 * time + 2.0 * std::sin(time * 0.001);
    });
    
    // Create heating element
    auto heater = std::make_shared<Actuator>("ElectricHeater", ActuatorType::PWM_OUTPUT);
    
    // Create cooling fan
    auto coolingFan = std::make_shared<Actuator>("CoolingFan", ActuatorType::MOTOR);
    
    // Add components to simulation
    sim.addComponent(tempSensor);
    sim.addComponent(heater);
    sim.addComponent(coolingFan);
    
    // Control parameters
    const double TARGET_TEMP = 22.0;
    const double TEMP_TOLERANCE = 0.5;
    const double KP = 0.1;  // Proportional gain
    
    std::cout << "Hedef Sıcaklık: " << TARGET_TEMP << "°C\n";
    std::cout << "Tolerans: ±" << TEMP_TOLERANCE << "°C\n\n";
    std::cout << "Zaman(ms) | Sıcaklık(°C) | Isıtıcı(%) | Fan(%) | Durum\n";
    std::cout << "----------|--------------|-----------|--------|-------------\n";
    
    // Run simulation for 10 seconds
    for (int step = 0; step < 1000; step++) {
        sim.step();
        
        double currentTemp = tempSensor->getReading();
        double error = TARGET_TEMP - currentTemp;
        
        // Simple PID-like control
        if (error > TEMP_TOLERANCE) {
            // Need heating
            double heatingPower = std::min(1.0, KP * error);
            heater->setState(heatingPower);
            coolingFan->setState(0.0);
        } else if (error < -TEMP_TOLERANCE) {
            // Need cooling
            double coolingPower = std::min(1.0, KP * std::abs(error));
            heater->setState(0.0);
            coolingFan->setState(coolingPower);
        } else {
            // Within tolerance
            heater->setState(0.1);  // Minimal heating to maintain
            coolingFan->setState(0.0);
        }
        
        // Print status every 100ms
        if (step % 100 == 0) {
            std::string status;
            if (std::abs(error) <= TEMP_TOLERANCE) {
                status = "Hedefte";
            } else if (error > 0) {
                status = "Isıtıyor";
            } else {
                status = "Soğutuyor";
            }
            
            printf("%8.0f | %11.2f | %8.0f%% | %5.0f%% | %s\n",
                   sim.getCurrentTime(),
                   currentTemp,
                   heater->getState() * 100,
                   coolingFan->getState() * 100,
                   status.c_str());
        }
    }
    
    std::cout << "\nSimülasyon tamamlandı.\n";
    std::cout << "Log dosyası: temperature_control.log\n";
    
    return 0;
}
