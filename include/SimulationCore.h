#ifndef SIMULATION_CORE_H
#define SIMULATION_CORE_H

#include <memory>
#include <vector>
#include "EventQueue.h"
#include "Component.h"

namespace EmbeddedSim {

class SimulationCore {
public:
    SimulationCore();
    ~SimulationCore();

    // Add component to simulation
    void addComponent(std::shared_ptr<Component> component);
    
    // Run simulation for specified duration (milliseconds)
    void run(double durationMs, double timeStepMs = 1.0);
    
    // Step simulation by one time step
    void step();
    
    // Get current simulation time
    double getCurrentTime() const { return currentTime; }
    
    // Reset simulation
    void reset();
    
    // Inject fault into system
    void injectFault(const std::string& componentName, const std::string& faultType);

private:
    double currentTime;
    double timeStep;
    std::vector<std::shared_ptr<Component>> components;
    EventQueue eventQueue;
    
    void processEvents();
    void updateComponents();
};

} // namespace EmbeddedSim

#endif // SIMULATION_CORE_H
