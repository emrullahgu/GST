#include <iostream>
#include <memory>
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "StateMachine.h"
#include "Logger.h"

using namespace EmbeddedSim;

int main() {
    std::cout << "=== Otonom Drone - State Machine Control ===\n\n";
    
    SimulationCore sim;
    Logger::getInstance().setLogLevel(LogLevel::INFO);
    
    // Sensors
    auto altitudeSensor = std::make_shared<Sensor>("Altitude", SensorType::DISTANCE);
    altitudeSensor->setRange(0.0, 100.0);  // 0-100m
    
    auto batterySensor = std::make_shared<Sensor>("Battery", SensorType::CUSTOM);
    batterySensor->setRange(0.0, 100.0);  // 0-100%
    
    // Actuators
    auto motors = std::make_shared<Actuator>("Motors", ActuatorType::MOTOR);
    auto landingGear = std::make_shared<Actuator>("LandingGear", ActuatorType::SERVO);
    auto statusLED = std::make_shared<Actuator>("StatusLED", ActuatorType::LED);
    
    sim.addComponent(altitudeSensor);
    sim.addComponent(batterySensor);
    sim.addComponent(motors);
    sim.addComponent(landingGear);
    sim.addComponent(statusLED);
    
    // Flight state variables
    double currentAltitude = 0.0;
    double batteryLevel = 100.0;
    double targetAltitude = 50.0;
    
    // Battery drain simulation
    batterySensor->setReadingFunction([&](double time) {
        if (motors->getState() > 0.1) {
            batteryLevel -= 0.05;  // Drain when motors active
        }
        return std::max(0.0, batteryLevel);
    });
    
    // Altitude simulation
    altitudeSensor->setReadingFunction([&](double time) {
        double motorPower = motors->getState();
        if (motorPower > 0.5) {
            currentAltitude += 0.5;  // Ascending
        } else if (motorPower < 0.3) {
            currentAltitude -= 0.3;  // Descending
        }
        return std::max(0.0, std::min(100.0, currentAltitude));
    });
    
    // Create State Machine
    StateMachine flightControl("DroneFlightControl");
    
    // Define states
    flightControl.addState("IDLE",
        []() { std::cout << ">>> Drone IDLE - Ready for takeoff\n"; },
        []() {},
        []() {});
    
    flightControl.addState("TAKEOFF",
        [&]() { 
            std::cout << ">>> TAKEOFF initiated\n"; 
            motors->setState(0.8);
            landingGear->setState(0.0);  // Retract
            statusLED->setState(1.0);
        },
        [&]() { std::cout << ">>> TAKEOFF complete\n"; },
        []() {});
    
    flightControl.addState("HOVER",
        [&]() { 
            std::cout << ">>> HOVER mode\n"; 
            motors->setState(0.5);
            statusLED->setState(0.5);  // Blinking
        },
        []() {},
        []() {});
    
    flightControl.addState("MISSION",
        [&]() { 
            std::cout << ">>> MISSION mode - Executing waypoints\n"; 
            motors->setState(0.7);
        },
        []() {},
        []() {});
    
    flightControl.addState("RETURN_HOME",
        [&]() { 
            std::cout << ">>> RETURN HOME - Low battery!\n"; 
            motors->setState(0.6);
            statusLED->setState(1.0);  // Solid warning
        },
        []() {},
        []() {});
    
    flightControl.addState("LANDING",
        [&]() { 
            std::cout << ">>> LANDING sequence\n"; 
            motors->setState(0.3);
            landingGear->setState(1.0);  // Deploy
        },
        [&]() { 
            motors->setState(0.0);
            std::cout << ">>> LANDING complete\n"; 
        },
        []() {});
    
    flightControl.addState("EMERGENCY",
        [&]() { 
            std::cout << ">>> !!! EMERGENCY MODE !!!\n"; 
            motors->setState(0.2);  // Controlled descent
            landingGear->setState(1.0);
            statusLED->setState(1.0);
        },
        []() {},
        []() {});
    
    // Define transitions
    flightControl.addTransition("IDLE", "TAKEOFF", "start");
    
    flightControl.addGuardedTransition("TAKEOFF", "HOVER", "altitude_reached",
        [&]() { return currentAltitude > 10.0; },
        []() { std::cout << "  -> Altitude reached\n"; });
    
    flightControl.addTransition("HOVER", "MISSION", "start_mission");
    
    flightControl.addGuardedTransition("MISSION", "RETURN_HOME", "low_battery",
        [&]() { return batteryLevel < 30.0; },
        []() { std::cout << "  -> Battery low, returning home\n"; });
    
    flightControl.addGuardedTransition("RETURN_HOME", "LANDING", "home_reached",
        [&]() { return currentAltitude < 15.0; },
        []() { std::cout << "  -> Home position reached\n"; });
    
    flightControl.addGuardedTransition("LANDING", "IDLE", "landed",
        [&]() { return currentAltitude < 1.0; },
        []() { std::cout << "  -> Touchdown!\n"; });
    
    // Emergency transitions (from any state)
    for (const std::string& state : {"TAKEOFF", "HOVER", "MISSION", "RETURN_HOME"}) {
        flightControl.addGuardedTransition(state, "EMERGENCY", "critical_battery",
            [&]() { return batteryLevel < 10.0; },
            []() { std::cout << "  -> !!! CRITICAL BATTERY !!!\n"; });
    }
    
    flightControl.addGuardedTransition("EMERGENCY", "IDLE", "emergency_landed",
        [&]() { return currentAltitude < 0.5; },
        []() { std::cout << "  -> Emergency landing complete\n"; });
    
    // Set initial state and start
    flightControl.setInitialState("IDLE");
    flightControl.start();
    
    // Print state diagram
    flightControl.printDiagram();
    
    std::cout << "\n=== Flight Simulation Starting ===\n\n";
    std::cout << "Time(s) | State         | Alt(m) | Batt(%) | Motors\n";
    std::cout << "--------|---------------|--------|---------|--------\n";
    
    // Simulation loop
    bool missionStarted = false;
    int step = 0;
    
    while (step < 1000 && !flightControl.isInState("IDLE") || step < 10) {
        sim.step();
        double time = sim.getCurrentTime();
        
        // Update state machine
        flightControl.update();
        
        // Trigger events based on conditions
        if (step == 10) {
            flightControl.processEvent("start");
        }
        
        if (flightControl.isInState("TAKEOFF") && currentAltitude > 10.0) {
            flightControl.processEvent("altitude_reached");
        }
        
        if (flightControl.isInState("HOVER") && step > 200 && !missionStarted) {
            flightControl.processEvent("start_mission");
            missionStarted = true;
        }
        
        if (flightControl.isInState("MISSION") && batteryLevel < 30.0) {
            flightControl.processEvent("low_battery");
        }
        
        if (flightControl.isInState("RETURN_HOME") && currentAltitude < 15.0) {
            flightControl.processEvent("home_reached");
        }
        
        if (flightControl.isInState("LANDING") && currentAltitude < 1.0) {
            flightControl.processEvent("landed");
        }
        
        // Check for critical battery
        if (batteryLevel < 10.0 && !flightControl.isInState("EMERGENCY")) {
            flightControl.processEvent("critical_battery");
        }
        
        if (flightControl.isInState("EMERGENCY") && currentAltitude < 0.5) {
            flightControl.processEvent("emergency_landed");
        }
        
        // Read sensors
        currentAltitude = altitudeSensor->getReading();
        batteryLevel = batterySensor->getReading();
        
        // Print status every 100ms
        if (step % 100 == 0) {
            printf("%6.2f | %-13s | %6.1f | %7.1f | %6.0f%%\n",
                   time / 1000.0,
                   flightControl.getCurrentState().c_str(),
                   currentAltitude,
                   batteryLevel,
                   motors->getState() * 100.0);
        }
        
        step++;
    }
    
    std::cout << "\n=== Flight Complete ===\n";
    
    // Print state history
    auto history = flightControl.getStateHistory();
    std::cout << "\nState History: ";
    for (const auto& state : history) {
        std::cout << state << " -> ";
    }
    std::cout << "END\n";
    
    return 0;
}
