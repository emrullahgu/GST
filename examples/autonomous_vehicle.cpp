#include <iostream>
#include <memory>
#include <vector>
#include <cmath>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "PIDController.h"
#include "DataLogger.h"
#include "Statistics.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== Gelişmiş Otonom Araç Kontrol Simülasyonu ===\n\n";
    
    SimulationCore sim;
    
    // Multiple distance sensors (front, left, right)
    auto frontSensor = std::make_shared<Sensor>("FrontDistance", SensorType::DISTANCE);
    frontSensor->setRange(5.0, 300.0);
    frontSensor->setNoise(2.0);
    
    auto leftSensor = std::make_shared<Sensor>("LeftDistance", SensorType::DISTANCE);
    leftSensor->setRange(5.0, 200.0);
    leftSensor->setNoise(1.5);
    
    auto rightSensor = std::make_shared<Sensor>("RightDistance", SensorType::DISTANCE);
    rightSensor->setRange(5.0, 200.0);
    rightSensor->setNoise(1.5);
    
    // Light sensor for obstacle detection
    auto lightSensor = std::make_shared<Sensor>("LightSensor", SensorType::LIGHT);
    lightSensor->setRange(0.0, 1000.0);
    
    // Motors for movement
    auto leftMotor = std::make_shared<Actuator>("LeftMotor", ActuatorType::MOTOR);
    auto rightMotor = std::make_shared<Actuator>("RightMotor", ActuatorType::MOTOR);
    
    // Servo for steering
    auto steeringServo = std::make_shared<Actuator>("Steering", ActuatorType::SERVO);
    
    // LED indicators
    auto statusLED = std::make_shared<Actuator>("StatusLED", ActuatorType::LED);
    
    sim.addComponent(frontSensor);
    sim.addComponent(leftSensor);
    sim.addComponent(rightSensor);
    sim.addComponent(lightSensor);
    sim.addComponent(leftMotor);
    sim.addComponent(rightMotor);
    sim.addComponent(steeringServo);
    sim.addComponent(statusLED);
    
    // PID for speed control
    PIDController speedPID("SpeedControl", 0.3, 0.05, 0.02);
    speedPID.setOutputLimits(0.0, 1.0);
    
    // PID for steering
    PIDController steeringPID("SteeringControl", 0.5, 0.01, 0.1);
    steeringPID.setOutputLimits(-1.0, 1.0);
    
    // Data logger
    DataLogger logger("autonomous_vehicle");
    logger.registerVariable("FrontDist");
    logger.registerVariable("LeftDist");
    logger.registerVariable("RightDist");
    logger.registerVariable("Speed");
    logger.registerVariable("Steering");
    
    // Simulate environment (obstacles appearing)
    double obstacleDistance = 200.0;
    double lateralOffset = 0.0;  // Vehicle position relative to center
    
    frontSensor->setReadingFunction([&](double time) {
        // Simulate approaching obstacle
        obstacleDistance -= 0.5;  // Obstacle approaching at 0.5cm per step
        if (obstacleDistance < 10.0) obstacleDistance = 200.0;  // Reset
        return obstacleDistance + (rand() % 10 - 5);
    });
    
    leftSensor->setReadingFunction([&lateralOffset](double time) {
        return 100.0 - lateralOffset * 50.0 + (rand() % 10 - 5);
    });
    
    rightSensor->setReadingFunction([&lateralOffset](double time) {
        return 100.0 + lateralOffset * 50.0 + (rand() % 10 - 5);
    });
    
    std::cout << "Simülasyon Başlatılıyor...\n";
    std::cout << "Araç engelleri tespit edip kaçınacak\n\n";
    
    std::cout << "Zaman(s) | Ön(cm) | Sol(cm) | Sağ(cm) | Hız(%) | Direksiyon | Durum\n";
    std::cout << "---------|--------|---------|---------|--------|------------|------------\n";
    
    double targetSpeed = 0.7;  // 70% speed
    double currentSpeed = 0.0;
    
    for (int step = 0; step < 500; step++) {
        sim.step();
        double time = sim.getCurrentTime();
        
        // Read all sensors
        double frontDist = frontSensor->getReading();
        double leftDist = leftSensor->getReading();
        double rightDist = rightSensor->getReading();
        
        // Decision logic
        std::string status = "İleri";
        
        // Obstacle avoidance
        if (frontDist < 50.0) {
            targetSpeed = 0.3;  // Slow down
            status = "YAVAS";
            
            // Decide which way to turn
            if (leftDist > rightDist) {
                lateralOffset = 0.5;  // Turn left
                status = "YAVAS-SOL";
            } else {
                lateralOffset = -0.5;  // Turn right
                status = "YAVAS-SAG";
            }
            
            statusLED->turnOn();  // Warning LED
        } else if (frontDist < 100.0) {
            targetSpeed = 0.5;  // Moderate speed
            status = "Dikkat";
            statusLED->setState(0.5);
        } else {
            targetSpeed = 0.7;  // Normal speed
            lateralOffset *= 0.9;  // Return to center
            status = "Normal";
            statusLED->turnOff();
        }
        
        // Speed control
        double speedControl = speedPID.compute(targetSpeed, currentSpeed, 10.0);
        currentSpeed += (speedControl - currentSpeed) * 0.1;
        
        leftMotor->setState(currentSpeed);
        rightMotor->setState(currentSpeed);
        
        // Steering control
        double steeringAngle = steeringPID.compute(0.0, lateralOffset, 10.0);
        steeringServo->setState((steeringAngle + 1.0) / 2.0);  // Map -1..1 to 0..1
        
        // Log data
        logger.log(time, "FrontDist", frontDist);
        logger.log(time, "LeftDist", leftDist);
        logger.log(time, "RightDist", rightDist);
        logger.log(time, "Speed", currentSpeed * 100.0);
        logger.log(time, "Steering", steeringAngle);
        
        // Statistics
        Statistics::addSample("FrontDist", frontDist);
        Statistics::addSample("Speed", currentSpeed * 100.0);
        
        // Print status every 100ms
        if (step % 10 == 0) {
            printf("%7.2f | %6.0f | %7.0f | %7.0f | %6.0f | %10.2f | %s\n",
                   time / 1000.0,
                   frontDist,
                   leftDist,
                   rightDist,
                   currentSpeed * 100.0,
                   steeringAngle,
                   status.c_str());
        }
    }
    
    std::cout << "\n=== Simülasyon Tamamlandı ===\n";
    
    // Export and statistics
    logger.exportToCSV();
    Statistics::printAllSummaries();
    
    std::cout << "\nOtonom araç simülasyonu başarıyla tamamlandı!\n";
    std::cout << "Veriler: autonomous_vehicle.csv\n";
    
    return 0;
}
