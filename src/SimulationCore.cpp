#include "SimulationCore.h"
#include "Logger.h"
#include <algorithm>

namespace EmbeddedSim {

SimulationCore::SimulationCore() 
    : currentTime(0.0), timeStep(1.0) {
    Logger::getInstance().info("Simulation core initialized");
}

SimulationCore::~SimulationCore() {
    Logger::getInstance().info("Simulation core destroyed");
}

void SimulationCore::addComponent(std::shared_ptr<Component> component) {
    components.push_back(component);
    Logger::getInstance().info("Component added: " + component->getName());
}

void SimulationCore::run(double durationMs, double timeStepMs) {
    timeStep = timeStepMs;
    double endTime = currentTime + durationMs;
    
    Logger::getInstance().info("Starting simulation for " + std::to_string(durationMs) + "ms");
    
    while (currentTime < endTime) {
        step();
    }
    
    Logger::getInstance().info("Simulation completed at t=" + std::to_string(currentTime) + "ms");
}

void SimulationCore::step() {
    // Process any scheduled events
    processEvents();
    
    // Update all components
    updateComponents();
    
    // Advance time
    currentTime += timeStep;
}

void SimulationCore::reset() {
    currentTime = 0.0;
    eventQueue.clear();
    Logger::getInstance().info("Simulation reset");
}

void SimulationCore::injectFault(const std::string& componentName, const std::string& faultType) {
    auto it = std::find_if(components.begin(), components.end(),
        [&componentName](const std::shared_ptr<Component>& comp) {
            return comp->getName() == componentName;
        });
    
    if (it != components.end()) {
        (*it)->injectFault(faultType);
        Logger::getInstance().warning("Fault injected in " + componentName + ": " + faultType);
    } else {
        Logger::getInstance().error("Component not found: " + componentName);
    }
}

void SimulationCore::processEvents() {
    eventQueue.processEvents(currentTime);
}

void SimulationCore::updateComponents() {
    for (auto& component : components) {
        if (component->isEnabled()) {
            component->update(currentTime);
        }
    }
}

} // namespace EmbeddedSim
