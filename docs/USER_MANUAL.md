# User Manual - Embedded System Simulator

## Table of Contents
1. [Introduction](#introduction)
2. [Installation](#installation)
3. [Getting Started](#getting-started)
4. [Core Concepts](#core-concepts)
5. [Tutorials](#tutorials)
6. [Advanced Usage](#advanced-usage)
7. [Troubleshooting](#troubleshooting)
8. [FAQ](#faq)

---

## 1. Introduction

### What is This?
The Embedded System Simulator is a professional-grade software framework for simulating embedded systems without requiring physical hardware. It's designed for:

- **Students**: Learning embedded systems concepts
- **Researchers**: Testing algorithms and theories
- **Engineers**: Rapid prototyping and testing
- **Educators**: Teaching control systems

### Key Benefits
✅ **No Hardware Needed**: Pure software simulation  
✅ **Fast Iteration**: Test ideas quickly  
✅ **Safe Testing**: Test failure scenarios safely  
✅ **Data Export**: Analyze results in Excel/Python/MATLAB  
✅ **Production Quality**: Industrial-grade algorithms  

---

## 2. Installation

### System Requirements

**Minimum:**
- Windows 10, Linux (Ubuntu 18.04+), or macOS 10.14+
- 4 GB RAM
- 100 MB disk space
- C++17 compatible compiler

**Recommended:**
- Windows 11 or latest Linux/macOS
- 8 GB RAM
- Visual Studio 2022 or GCC 9+

### Installation Steps

#### Windows
1. Download the project
2. Open PowerShell in project directory
3. Run: `.\build.ps1`
4. Executables will be in `build\Release\`

#### Linux/macOS
```bash
mkdir build && cd build
cmake ..
make -j4
```

---

## 3. Getting Started

### Your First Simulation

Create a file `hello_sim.cpp`:

```cpp
#include <iostream>
#include "SimulationCore.h"
#include "Sensor.h"

using namespace EmbeddedSim;

int main() {
    // Create simulation
    SimulationCore sim;
    
    // Add temperature sensor
    auto tempSensor = std::make_shared<Sensor>("MyTemp", 
                                               SensorType::TEMPERATURE);
    tempSensor->setRange(20.0, 30.0);
    tempSensor->setNoise(0.5);
    
    sim.addComponent(tempSensor);
    
    // Run 100 steps
    std::cout << "Time(ms) | Temperature(°C)\n";
    std::cout << "---------|---------------\n";
    
    for (int i = 0; i < 100; i++) {
        sim.step();
        if (i % 10 == 0) {
            std::cout << sim.getCurrentTime() << " | " 
                     << tempSensor->getReading() << "\n";
        }
    }
    
    return 0;
}
```

Compile and run:
```bash
# Add to CMakeLists.txt:
add_executable(hello_sim hello_sim.cpp)
target_link_libraries(hello_sim embedded_sim_lib)

# Build
cmake --build . --config Release

# Run
.\build\Release\hello_sim.exe
```

---

## 4. Core Concepts

### 4.1 Simulation Core

The `SimulationCore` is the heart of the system. It manages:
- Component lifecycle
- Time management
- Event processing

**Key Methods:**
- `addComponent()`: Register components
- `step()`: Advance one time step
- `run(duration, timeStep)`: Run for duration
- `getCurrentTime()`: Get simulation time

### 4.2 Components

Components are building blocks:

**Sensors:**
- Read environmental values
- Add noise
- Simulate faults

**Actuators:**
- Control physical outputs
- Smooth state transitions
- Respond to commands

**Example:**
```cpp
// Create sensor
auto sensor = std::make_shared<Sensor>("Distance", 
                                      SensorType::DISTANCE);
sensor->setRange(0.0, 200.0);
sensor->setNoise(2.0);  // ±2cm noise

// Create actuator
auto motor = std::make_shared<Actuator>("Motor", 
                                        ActuatorType::MOTOR);
motor->setState(0.75);  // 75% speed
```

### 4.3 Controllers

**PID Controller:**
Proportional-Integral-Derivative control for precise regulation.

```cpp
PIDController pid("Speed", 0.5, 0.1, 0.05);
pid.setOutputLimits(0.0, 1.0);

double output = pid.compute(setpoint, measurement, timeStep);
```

**Tuning Tips:**
- Start with P-only control (Ki=0, Kd=0)
- Increase Kp until oscillation
- Add Ki to eliminate steady-state error
- Add Kd to reduce overshoot

### 4.4 Data Logging

Log data for later analysis:

```cpp
DataLogger logger("experiment");
logger.registerVariable("Temperature");
logger.registerVariable("Control");

// In loop:
logger.log(time, "Temperature", temp);
logger.log(time, "Control", control);

// Export to CSV
logger.exportToCSV();
```

Open `experiment.csv` in Excel for visualization.

---

## 5. Tutorials

### Tutorial 1: Simple Thermostat

**Goal:** Control room temperature at 22°C

```cpp
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"

int main() {
    SimulationCore sim;
    
    auto tempSensor = std::make_shared<Sensor>("Temp", 
                                               SensorType::TEMPERATURE);
    tempSensor->setRange(15.0, 30.0);
    
    auto heater = std::make_shared<Actuator>("Heater", 
                                             ActuatorType::RELAY);
    
    sim.addComponent(tempSensor);
    sim.addComponent(heater);
    
    const double TARGET = 22.0;
    const double TOLERANCE = 1.0;
    
    for (int i = 0; i < 1000; i++) {
        sim.step();
        
        double temp = tempSensor->getReading();
        
        if (temp < TARGET - TOLERANCE) {
            heater->turnOn();
        } else if (temp > TARGET + TOLERANCE) {
            heater->turnOff();
        }
        
        if (i % 100 == 0) {
            std::cout << "T=" << temp << "°C, Heater=" 
                     << (heater->getState() > 0.5 ? "ON" : "OFF") << "\n";
        }
    }
    
    return 0;
}
```

### Tutorial 2: PID Motor Control

**Goal:** Control DC motor speed with PID

```cpp
#include "SimulationCore.h"
#include "Sensor.h"
#include "Actuator.h"
#include "PIDController.h"

int main() {
    SimulationCore sim;
    
    auto tachometer = std::make_shared<Sensor>("Tacho", 
                                               SensorType::CUSTOM);
    tachometer->setRange(0.0, 3000.0);  // RPM
    tachometer->setNoise(10.0);
    
    auto motor = std::make_shared<Actuator>("Motor", 
                                            ActuatorType::MOTOR);
    
    sim.addComponent(tachometer);
    sim.addComponent(motor);
    
    PIDController pid("SpeedControl", 0.5, 0.1, 0.02);
    pid.setOutputLimits(0.0, 1.0);
    
    double targetSpeed = 2000.0;  // RPM
    double currentSpeed = 0.0;
    
    // Simulate motor dynamics
    tachometer->setReadingFunction([&](double time) {
        double targetFromPWM = motor->getState() * 3000.0;
        currentSpeed += (targetFromPWM - currentSpeed) * 0.01;
        return currentSpeed;
    });
    
    for (int i = 0; i < 1000; i++) {
        sim.step();
        
        double speed = tachometer->getReading();
        double pwm = pid.compute(targetSpeed, speed, 1.0);
        motor->setState(pwm);
        
        if (i % 50 == 0) {
            std::cout << "Speed: " << speed << " RPM, PWM: " 
                     << (pwm * 100) << "%\n";
        }
    }
    
    return 0;
}
```

### Tutorial 3: Kalman Filter Sensor Fusion

**Goal:** Combine 3 noisy sensors for accurate reading

```cpp
#include "KalmanFilter.h"
#include "Sensor.h"
#include "SimulationCore.h"

int main() {
    SimulationCore sim;
    
    // 3 sensors measuring same value
    auto s1 = std::make_shared<Sensor>("S1", SensorType::TEMPERATURE);
    auto s2 = std::make_shared<Sensor>("S2", SensorType::TEMPERATURE);
    auto s3 = std::make_shared<Sensor>("S3", SensorType::TEMPERATURE);
    
    s1->setNoise(2.0);
    s2->setNoise(1.5);
    s3->setNoise(1.8);
    
    sim.addComponent(s1);
    sim.addComponent(s2);
    sim.addComponent(s3);
    
    // Sensor fusion
    SensorFusion fusion;
    fusion.addSensor("S1", 1.0);
    fusion.addSensor("S2", 1.2);  // More trusted
    fusion.addSensor("S3", 1.0);
    
    for (int i = 0; i < 500; i++) {
        sim.step();
        
        std::vector<double> readings = {
            s1->getReading(),
            s2->getReading(),
            s3->getReading()
        };
        
        double fused = fusion.update(readings);
        
        if (i % 50 == 0) {
            std::cout << "Raw: " << readings[0] 
                     << ", Fused: " << fused << "\n";
        }
    }
    
    return 0;
}
```

---

## 6. Advanced Usage

### 6.1 Configuration Files

Create `config/myproject.cfg`:
```ini
[General]
simulation_time_step = 1.0
simulation_duration = 10000.0

[PID]
default_kp = 0.8
default_ki = 0.15
default_kd = 0.03

[Sensors]
default_noise_stddev = 0.3
```

Load in code:
```cpp
ConfigManager& config = ConfigManager::getInstance();
config.loadFromFile("config/myproject.cfg");

double kp = config.getDouble("default_kp");
```

### 6.2 State Machines

For complex behavior:
```cpp
StateMachine robot("RobotControl");

// Define states
robot.addState("IDLE");
robot.addState("SEARCHING");
robot.addState("APPROACHING");
robot.addState("GRASPING");

// Define transitions
robot.addTransition("IDLE", "SEARCHING", "start");
robot.addGuardedTransition("SEARCHING", "APPROACHING", "found",
    []() { return objectDetected; });

robot.setInitialState("IDLE");
robot.start();

// In main loop:
robot.update();
robot.processEvent("start");
```

### 6.3 Task Scheduling

RTOS-style multitasking:
```cpp
TaskScheduler scheduler;

auto highPriorityTask = std::make_shared<Task>("FastSensor",
    [](double time) { /* Read critical sensor */ },
    TaskPriority::HIGH,
    10.0);  // 10ms period

auto normalTask = std::make_shared<Task>("Control",
    [](double time) { /* Update control */ },
    TaskPriority::NORMAL,
    100.0);  // 100ms period

scheduler.addTask(highPriorityTask);
scheduler.addTask(normalTask);

// In main loop:
scheduler.execute(sim.getCurrentTime());
```

---

## 7. Troubleshooting

### Common Issues

**Problem: Simulation runs too fast/slow**
```cpp
// Slow down
sim.run(1000.0, 10.0);  // Larger time step

// Speed up
sim.run(1000.0, 0.1);  // Smaller time step
```

**Problem: PID controller oscillates**
```cpp
// Reduce gains
pid.setKp(pid.getKp() * 0.5);
pid.setKd(pid.getKd() * 1.5);
```

**Problem: Sensor readings are wrong**
```cpp
// Check range
sensor->setRange(minValue, maxValue);

// Check noise
sensor->setNoise(0.0);  // Disable temporarily

// Check custom function
sensor->setReadingFunction([](double time) {
    return someCalculation(time);
});
```

**Problem: CSV file is empty**
```cpp
// Make sure to export
logger.exportToCSV();

// Check if variables registered
logger.registerVariable("VarName");
logger.log(time, "VarName", value);
```

---

## 8. FAQ

**Q: Can I use this for commercial projects?**  
A: Yes, MIT license allows commercial use.

**Q: Does it run in real-time?**  
A: Near real-time, depending on complexity and hardware.

**Q: Can I add custom sensors?**  
A: Yes! Use `SensorType::CUSTOM` and `setReadingFunction()`.

**Q: How accurate is the simulation?**  
A: Simplified physics models. Good for algorithm testing, not exact hardware prediction.

**Q: Can I visualize data in real-time?**  
A: Currently CSV export only. Real-time plotting planned for future.

**Q: What about hardware-in-the-loop?**  
A: Not yet supported. Planned for future versions.

**Q: Can I use Python instead of C++?**  
A: Python bindings planned for future release.

---

## Next Steps

1. **Try Examples**: Run all example programs
2. **Modify Examples**: Change parameters and observe
3. **Create Project**: Build your own simulation
4. **Read API Docs**: See API_REFERENCE.md
5. **Study Architecture**: Read ARCHITECTURE.md

---

**Need Help?**
- Check examples in `examples/` directory
- Read API reference
- Open GitHub issue
- Contact authors

**Happy Simulating!** 🚀
