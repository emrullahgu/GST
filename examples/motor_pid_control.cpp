#include <iostream>
#include <memory>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "PIDController.h"
#include "DataLogger.h"
#include "Statistics.h"
#include "Logger.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== DC Motor Hız Kontrol Sistemi (PID) ===\n\n";
    
    Logger::getInstance().setLogLevel(LogLevel::INFO);
    
    // Create simulation
    SimulationCore sim;
    
    // Create tachometer (speed sensor)
    auto tachometer = std::make_shared<Sensor>("Tachometer", SensorType::CUSTOM);
    tachometer->setRange(0.0, 5000.0);  // 0-5000 RPM
    tachometer->setNoise(5.0);  // ±5 RPM noise
    
    // Create motor
    auto motor = std::make_shared<Actuator>("DCMotor", ActuatorType::MOTOR);
    
    // Create PID controller
    PIDController speedController("SpeedPID", 0.5, 0.1, 0.05);
    speedController.setOutputLimits(0.0, 1.0);  // 0-100% PWM
    speedController.setIntegralLimits(-10.0, 10.0);
    speedController.setDerivativeFilter(0.7);  // Smooth derivative
    
    // Add components
    sim.addComponent(tachometer);
    sim.addComponent(motor);
    
    // Data logger
    DataLogger logger("motor_control");
    logger.registerVariable("TargetSpeed");
    logger.registerVariable("ActualSpeed");
    logger.registerVariable("PWM");
    logger.registerVariable("Error");
    
    // Motor dynamics simulation (simplified first-order)
    double currentSpeed = 0.0;
    double motorTimeConstant = 100.0;  // Motor response time constant
    
    // Custom speed dynamics
    tachometer->setReadingFunction([&currentSpeed, &motor, motorTimeConstant](double time) {
        // Motor speed responds to PWM input
        double targetSpeed = motor->getState() * 5000.0;  // PWM to RPM
        double tau = motorTimeConstant;
        currentSpeed += (targetSpeed - currentSpeed) * (1.0 / tau);
        return currentSpeed;
    });
    
    // Test different setpoints
    std::vector<double> setpoints = {1000.0, 2500.0, 3500.0, 1500.0, 4000.0};
    int setpointIndex = 0;
    double setpointChangeTime = 2000.0;  // Change every 2 seconds
    double targetSpeed = setpoints[0];
    
    std::cout << "Motor başlatılıyor...\n";
    std::cout << "Setpoint değişimleri: ";
    for (auto sp : setpoints) std::cout << sp << " RPM -> ";
    std::cout << "\n\n";
    
    std::cout << "Zaman(s) | Hedef(RPM) | Gerçek(RPM) | PWM(%) | Hata(RPM)\n";
    std::cout << "---------|------------|-------------|--------|----------\n";
    
    // Run simulation for 10 seconds
    const double dt = 10.0;  // 10ms time step
    for (int step = 0; step < 1000; step++) {
        sim.step();
        double time = sim.getCurrentTime();
        
        // Change setpoint periodically
        if (time >= (setpointIndex + 1) * setpointChangeTime && setpointIndex < setpoints.size() - 1) {
            setpointIndex++;
            targetSpeed = setpoints[setpointIndex];
            std::cout << "\n>>> Yeni Hedef: " << targetSpeed << " RPM <<<\n\n";
        }
        
        // Read current speed
        double actualSpeed = tachometer->getReading();
        
        // Calculate PID control
        double pwm = speedController.compute(targetSpeed, actualSpeed, dt);
        
        // Apply to motor
        motor->setState(pwm);
        
        // Log data
        logger.log(time, "TargetSpeed", targetSpeed);
        logger.log(time, "ActualSpeed", actualSpeed);
        logger.log(time, "PWM", pwm * 100.0);
        logger.log(time, "Error", speedController.getError());
        
        // Collect statistics
        Statistics::addSample("SpeedError", std::abs(speedController.getError()));
        Statistics::addSample("PWM", pwm * 100.0);
        
        // Print status every 100ms
        if (step % 10 == 0) {
            printf("%7.2f | %10.0f | %11.0f | %6.1f | %9.0f\n",
                   time / 1000.0,
                   targetSpeed,
                   actualSpeed,
                   pwm * 100.0,
                   speedController.getError());
        }
    }
    
    std::cout << "\n=== Simülasyon Tamamlandı ===\n";
    
    // Export data
    logger.exportToCSV();
    std::cout << "Veriler CSV'ye aktarıldı: motor_control.csv\n";
    
    // Print statistics
    Statistics::printAllSummaries();
    
    // Performance metrics
    auto errorStats = Statistics::calculate("SpeedError");
    std::cout << "\n=== Kontrol Performansı ===\n";
    std::cout << "Ortalama Hata: " << errorStats.mean << " RPM\n";
    std::cout << "Maksimum Hata: " << errorStats.max << " RPM\n";
    std::cout << "Standart Sapma: " << errorStats.stdDev << " RPM\n";
    
    return 0;
}
