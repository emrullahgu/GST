#include <iostream>
#include <memory>
#include "SimulationCore.h"
#include "Sensor.h"
#include "KalmanFilter.h"
#include "DataLogger.h"
#include "Statistics.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== Kalman Filter - Sensor Fusion Demo ===\n\n";
    
    SimulationCore sim;
    
    // Create 3 noisy temperature sensors
    auto sensor1 = std::make_shared<Sensor>("TempSensor1", SensorType::TEMPERATURE);
    sensor1->setRange(15.0, 30.0);
    sensor1->setNoise(2.0);  // High noise
    
    auto sensor2 = std::make_shared<Sensor>("TempSensor2", SensorType::TEMPERATURE);
    sensor2->setRange(15.0, 30.0);
    sensor2->setNoise(1.5);
    
    auto sensor3 = std::make_shared<Sensor>("TempSensor3", SensorType::TEMPERATURE);
    sensor3->setRange(15.0, 30.0);
    sensor3->setNoise(1.8);
    
    sim.addComponent(sensor1);
    sim.addComponent(sensor2);
    sim.addComponent(sensor3);
    
    // Create sensor fusion system
    SensorFusion fusion;
    fusion.addSensor("Sensor1", 1.0);
    fusion.addSensor("Sensor2", 1.2);  // Slightly more trusted
    fusion.addSensor("Sensor3", 1.0);
    
    // Individual Kalman filters for comparison
    KalmanFilter kf1(0.01, 2.0, 1.0, 20.0);
    KalmanFilter kf2(0.01, 1.5, 1.0, 20.0);
    KalmanFilter kf3(0.01, 1.8, 1.0, 20.0);
    
    // Data logger
    DataLogger logger("kalman_filter_demo");
    logger.registerVariable("Sensor1_Raw");
    logger.registerVariable("Sensor1_Filtered");
    logger.registerVariable("Sensor2_Raw");
    logger.registerVariable("Sensor3_Raw");
    logger.registerVariable("FusedValue");
    logger.registerVariable("TrueValue");
    
    // True temperature (simulated)
    double trueTemp = 22.0;
    
    std::cout << "Simulating 3 noisy sensors with Kalman filtering\n";
    std::cout << "True temperature: " << trueTemp << "°C\n\n";
    
    std::cout << "Time(s) | S1(Raw) | S1(KF) | S2(Raw) | S3(Raw) | Fused | Error\n";
    std::cout << "--------|---------|--------|---------|---------|-------|-------\n";
    
    for (int step = 0; step < 500; step++) {
        sim.step();
        double time = sim.getCurrentTime();
        
        // Read sensors (all measuring same true value + noise)
        double s1_raw = sensor1->getReading();
        double s2_raw = sensor2->getReading();
        double s3_raw = sensor3->getReading();
        
        // Apply individual Kalman filters
        double s1_filtered = kf1.update(s1_raw);
        
        // Apply sensor fusion
        std::vector<double> measurements = {s1_raw, s2_raw, s3_raw};
        double fusedValue = fusion.update(measurements);
        
        // Calculate error
        double error = std::abs(fusedValue - trueTemp);
        
        // Log data
        logger.log(time, "Sensor1_Raw", s1_raw);
        logger.log(time, "Sensor1_Filtered", s1_filtered);
        logger.log(time, "Sensor2_Raw", s2_raw);
        logger.log(time, "Sensor3_Raw", s3_raw);
        logger.log(time, "FusedValue", fusedValue);
        logger.log(time, "TrueValue", trueTemp);
        
        // Statistics
        Statistics::addSample("RawError", std::abs(s1_raw - trueTemp));
        Statistics::addSample("FilteredError", std::abs(s1_filtered - trueTemp));
        Statistics::addSample("FusedError", error);
        
        // Print every 50ms
        if (step % 50 == 0) {
            printf("%6.2f | %7.2f | %6.2f | %7.2f | %7.2f | %5.2f | %5.2f\n",
                   time / 1000.0,
                   s1_raw, s1_filtered,
                   s2_raw, s3_raw,
                   fusedValue, error);
        }
    }
    
    std::cout << "\n=== Simulation Complete ===\n";
    
    // Export data
    logger.exportToCSV();
    
    // Performance comparison
    auto rawError = Statistics::calculate("RawError");
    auto filteredError = Statistics::calculate("FilteredError");
    auto fusedError = Statistics::calculate("FusedError");
    
    std::cout << "\n=== Performance Comparison ===\n";
    std::cout << "Raw Sensor Error:\n";
    std::cout << "  Mean: " << rawError.mean << "°C\n";
    std::cout << "  Std Dev: " << rawError.stdDev << "°C\n";
    
    std::cout << "\nSingle Kalman Filter Error:\n";
    std::cout << "  Mean: " << filteredError.mean << "°C\n";
    std::cout << "  Std Dev: " << filteredError.stdDev << "°C\n";
    std::cout << "  Improvement: " << ((rawError.mean - filteredError.mean) / rawError.mean * 100) << "%\n";
    
    std::cout << "\nSensor Fusion Error:\n";
    std::cout << "  Mean: " << fusedError.mean << "°C\n";
    std::cout << "  Std Dev: " << fusedError.stdDev << "°C\n";
    std::cout << "  Improvement: " << ((rawError.mean - fusedError.mean) / rawError.mean * 100) << "%\n";
    
    std::cout << "\nData exported to: kalman_filter_demo.csv\n";
    std::cout << "Use Excel/Python/MATLAB to visualize results\n";
    
    return 0;
}
