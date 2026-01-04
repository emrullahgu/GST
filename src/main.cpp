#include <iostream>
#include <memory>
#include <string>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "Logger.h"

using namespace EmbeddedSim;

void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  Gömülü Sistem Simülasyon Yazılımı\n";
    std::cout << "========================================\n";
    std::cout << "1. Sıcaklık Kontrol Senaryosu\n";
    std::cout << "2. LED Yanıp Sönme Senaryosu\n";
    std::cout << "3. Özel Sensör-Aktüatör Sistemi\n";
    std::cout << "4. Hata Enjeksiyon Testi\n";
    std::cout << "5. Çıkış\n";
    std::cout << "========================================\n";
    std::cout << "Seçim: ";
}

void temperatureControlScenario() {
    std::cout << "\n=== Sıcaklık Kontrol Simülasyonu ===\n";
    
    SimulationCore sim;
    Logger::getInstance().setLogLevel(LogLevel::INFO);
    
    // Create temperature sensor
    auto tempSensor = std::make_shared<Sensor>("TempSensor", SensorType::TEMPERATURE);
    tempSensor->setRange(15.0, 30.0);
    tempSensor->setNoise(0.5);
    
    // Create heater actuator
    auto heater = std::make_shared<Actuator>("Heater", ActuatorType::PWM_OUTPUT);
    
    // Create fan actuator
    auto fan = std::make_shared<Actuator>("CoolingFan", ActuatorType::MOTOR);
    
    sim.addComponent(tempSensor);
    sim.addComponent(heater);
    sim.addComponent(fan);
    
    double targetTemp = 22.0;
    
    // Simple control logic simulation
    for (int i = 0; i < 100; i++) {
        sim.step();
        
        double currentTemp = tempSensor->getReading();
        
        if (currentTemp < targetTemp - 1.0) {
            heater->setState(0.8);  // 80% heating
            fan->setState(0.0);
        } else if (currentTemp > targetTemp + 1.0) {
            heater->setState(0.0);
            fan->setState(0.6);  // 60% fan speed
        } else {
            heater->setState(0.3);  // Maintain
            fan->setState(0.2);
        }
        
        if (i % 10 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "Temp: " << currentTemp << "°C | "
                     << "Heater: " << (int)(heater->getState() * 100) << "% | "
                     << "Fan: " << (int)(fan->getState() * 100) << "%\n";
        }
    }
}

void ledBlinkScenario() {
    std::cout << "\n=== LED Yanıp Sönme Simülasyonu ===\n";
    
    SimulationCore sim;
    
    auto led1 = std::make_shared<Actuator>("LED1", ActuatorType::LED);
    auto led2 = std::make_shared<Actuator>("LED2", ActuatorType::LED);
    
    sim.addComponent(led1);
    sim.addComponent(led2);
    
    for (int i = 0; i < 50; i++) {
        sim.step();
        
        // LED1: 500ms period
        if ((int)sim.getCurrentTime() % 500 < 250) {
            led1->turnOn();
        } else {
            led1->turnOff();
        }
        
        // LED2: 1000ms period (opposite phase)
        if ((int)sim.getCurrentTime() % 1000 < 500) {
            led2->turnOff();
        } else {
            led2->turnOn();
        }
        
        if (i % 5 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "LED1: " << (led1->getState() > 0.5 ? "ON " : "OFF") << " | "
                     << "LED2: " << (led2->getState() > 0.5 ? "ON " : "OFF") << "\n";
        }
    }
}

void customScenario() {
    std::cout << "\n=== Özel Sensör-Aktüatör Sistemi ===\n";
    
    SimulationCore sim;
    
    auto distSensor = std::make_shared<Sensor>("DistanceSensor", SensorType::DISTANCE);
    distSensor->setRange(10.0, 200.0);
    
    auto servo = std::make_shared<Actuator>("Servo", ActuatorType::SERVO);
    
    sim.addComponent(distSensor);
    sim.addComponent(servo);
    
    std::cout << "Mesafe sensörü ve servo motor simülasyonu\n";
    
    for (int i = 0; i < 50; i++) {
        sim.step();
        
        double distance = distSensor->getReading();
        
        // Map distance (10-200) to servo angle (0-1)
        double servoPos = (distance - 10.0) / 190.0;
        servo->setState(servoPos);
        
        if (i % 5 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "Mesafe: " << distance << "cm | "
                     << "Servo: " << (int)(servo->getState() * 180) << "°\n";
        }
    }
}

void faultInjectionTest() {
    std::cout << "\n=== Hata Enjeksiyon Testi ===\n";
    
    SimulationCore sim;
    
    auto sensor = std::make_shared<Sensor>("TestSensor", SensorType::TEMPERATURE);
    sensor->setRange(0.0, 50.0);
    
    sim.addComponent(sensor);
    
    std::cout << "Normal çalışma (ilk 20ms):\n";
    for (int i = 0; i < 20; i++) {
        sim.step();
        if (i % 5 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "Değer: " << sensor->getReading() << "\n";
        }
    }
    
    std::cout << "\nHata enjeksiyonu: stuck_at_zero\n";
    sim.injectFault("TestSensor", "stuck_at_zero");
    
    for (int i = 0; i < 20; i++) {
        sim.step();
        if (i % 5 == 0) {
            std::cout << "t=" << sim.getCurrentTime() << "ms | "
                     << "Değer: " << sensor->getReading() << " (HATA AKTİF)\n";
        }
    }
}

int main() {
    Logger::getInstance().enableConsole(false);  // Disable default logging for cleaner output
    
    while (true) {
        printMenu();
        
        int choice;
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                temperatureControlScenario();
                break;
            case 2:
                ledBlinkScenario();
                break;
            case 3:
                customScenario();
                break;
            case 4:
                faultInjectionTest();
                break;
            case 5:
                std::cout << "Programdan çıkılıyor...\n";
                return 0;
            default:
                std::cout << "Geçersiz seçim!\n";
        }
        
        std::cout << "\nDevam etmek için Enter'a basın...";
        std::cin.ignore();
        std::cin.get();
    }
    
    return 0;
}
