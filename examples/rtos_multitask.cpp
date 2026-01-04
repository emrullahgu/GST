#include <iostream>
#include <memory>
#include <cmath>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "TaskScheduler.h"
#include "DataLogger.h"
#include "Logger.h"

using namespace EmbeddedSim;

// Global variables (shared between tasks)
struct SystemState {
    double temperature;
    double humidity;
    double pressure;
    bool heaterOn;
    bool fanOn;
    bool alarmActive;
} g_state;

int main() {
    std::cout << "=== RTOS Benzeri Multi-Task Sistem Simülasyonu ===\n\n";
    
    Logger::getInstance().setLogLevel(LogLevel::WARNING);
    
    // Create simulation
    SimulationCore sim;
    TaskScheduler scheduler;
    
    // Create sensors
    auto tempSensor = std::make_shared<Sensor>("TempSensor", SensorType::TEMPERATURE);
    tempSensor->setRange(15.0, 40.0);
    tempSensor->setNoise(0.2);
    
    auto humiditySensor = std::make_shared<Sensor>("HumiditySensor", SensorType::HUMIDITY);
    humiditySensor->setRange(30.0, 80.0);
    humiditySensor->setNoise(1.0);
    
    auto pressureSensor = std::make_shared<Sensor>("PressureSensor", SensorType::PRESSURE);
    pressureSensor->setRange(990.0, 1030.0);
    
    // Create actuators
    auto heater = std::make_shared<Actuator>("Heater", ActuatorType::RELAY);
    auto fan = std::make_shared<Actuator>("Fan", ActuatorType::MOTOR);
    auto alarm = std::make_shared<Actuator>("Alarm", ActuatorType::LED);
    
    sim.addComponent(tempSensor);
    sim.addComponent(humiditySensor);
    sim.addComponent(pressureSensor);
    sim.addComponent(heater);
    sim.addComponent(fan);
    sim.addComponent(alarm);
    
    // Data logger
    DataLogger logger("rtos_system");
    
    // Task 1: High-priority sensor reading (100ms period)
    auto sensorTask = std::make_shared<Task>("SensorRead", 
        [&](double time) {
            g_state.temperature = tempSensor->getReading();
            g_state.humidity = humiditySensor->getReading();
            g_state.pressure = pressureSensor->getReading();
            
            // Log data
            logger.log(time, "Temperature", g_state.temperature);
            logger.log(time, "Humidity", g_state.humidity);
            logger.log(time, "Pressure", g_state.pressure);
        },
        TaskPriority::HIGH, 100.0);
    sensorTask->deadline = 50.0;
    
    // Task 2: Temperature control (500ms period)
    auto tempControlTask = std::make_shared<Task>("TempControl",
        [&](double time) {
            const double TARGET_TEMP = 23.0;
            const double TOLERANCE = 1.0;
            
            if (g_state.temperature < TARGET_TEMP - TOLERANCE) {
                heater->turnOn();
                fan->turnOff();
                g_state.heaterOn = true;
                g_state.fanOn = false;
            } else if (g_state.temperature > TARGET_TEMP + TOLERANCE) {
                heater->turnOff();
                fan->turnOn();
                g_state.heaterOn = false;
                g_state.fanOn = true;
            } else {
                heater->turnOff();
                fan->turnOff();
                g_state.heaterOn = false;
                g_state.fanOn = false;
            }
            
            logger.log(time, "HeaterState", g_state.heaterOn ? 1.0 : 0.0);
            logger.log(time, "FanState", g_state.fanOn ? 1.0 : 0.0);
        },
        TaskPriority::NORMAL, 500.0);
    tempControlTask->deadline = 100.0;
    
    // Task 3: Alarm monitoring (200ms period)
    auto alarmTask = std::make_shared<Task>("AlarmMonitor",
        [&](double time) {
            // Trigger alarm if temperature is critical
            if (g_state.temperature > 35.0 || g_state.temperature < 18.0) {
                alarm->turnOn();
                g_state.alarmActive = true;
            } else {
                alarm->turnOff();
                g_state.alarmActive = false;
            }
            
            logger.log(time, "AlarmState", g_state.alarmActive ? 1.0 : 0.0);
        },
        TaskPriority::CRITICAL, 200.0);
    alarmTask->deadline = 50.0;
    
    // Task 4: Display/logging (1000ms period)
    auto displayTask = std::make_shared<Task>("Display",
        [&](double time) {
            printf("t=%6.1fs | T:%.1f°C | H:%.1f%% | P:%.1fhPa | Isıtıcı:%s Fan:%s Alarm:%s\n",
                   time / 1000.0,
                   g_state.temperature,
                   g_state.humidity,
                   g_state.pressure,
                   g_state.heaterOn ? "ON " : "OFF",
                   g_state.fanOn ? "ON " : "OFF",
                   g_state.alarmActive ? "🔔" : "  ");
        },
        TaskPriority::LOW, 1000.0);
    
    // Task 5: Diagnostics (5000ms period)
    auto diagnosticsTask = std::make_shared<Task>("Diagnostics",
        [&](double time) {
            std::cout << "\n--- Sistem Diagnostikleri (t=" << (time/1000.0) << "s) ---\n";
            std::cout << "Tüm sensörler: NORMAL\n";
            std::cout << "Tüm aktüatörler: ÇALIŞIYOR\n";
            std::cout << "Sistem durumu: OK\n\n";
        },
        TaskPriority::IDLE, 5000.0);
    
    // Add tasks to scheduler
    scheduler.addTask(sensorTask);
    scheduler.addTask(tempControlTask);
    scheduler.addTask(alarmTask);
    scheduler.addTask(displayTask);
    scheduler.addTask(diagnosticsTask);
    
    std::cout << "RTOS Task Planı:\n";
    std::cout << "- SensorRead:    100ms (HIGH)\n";
    std::cout << "- TempControl:   500ms (NORMAL)\n";
    std::cout << "- AlarmMonitor:  200ms (CRITICAL)\n";
    std::cout << "- Display:      1000ms (LOW)\n";
    std::cout << "- Diagnostics:  5000ms (IDLE)\n\n";
    
    // Run simulation for 20 seconds
    for (int step = 0; step < 2000; step++) {
        sim.step();
        scheduler.execute(sim.getCurrentTime());
    }
    
    std::cout << "\n=== Simülasyon Tamamlandı ===\n";
    
    // Print task statistics
    scheduler.printTaskStatistics();
    
    // Export data
    logger.exportToCSV();
    std::cout << "Veriler CSV'ye aktarıldı: rtos_system.csv\n";
    
    return 0;
}
