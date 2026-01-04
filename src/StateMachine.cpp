#include "StateMachine.h"
#include "Logger.h"
#include <iostream>
#include <algorithm>

namespace EmbeddedSim {

StateMachine::StateMachine(const std::string& name)
    : name(name), currentState(""), initialState(""), isRunning(false) {
}

void StateMachine::addState(const std::string& stateName) {
    states.emplace(stateName, State(stateName));
}

void StateMachine::addState(const std::string& stateName,
                           std::function<void()> onEntry,
                           std::function<void()> onExit,
                           std::function<void()> onUpdate) {
    State state(stateName);
    state.onEntry = onEntry;
    state.onExit = onExit;
    state.onUpdate = onUpdate;
    states.emplace(stateName, state);
}

void StateMachine::addTransition(const std::string& from, const std::string& to,
                                const std::string& event) {
    Transition trans(from, to, event);
    transitions.push_back(trans);
}

void StateMachine::addGuardedTransition(const std::string& from, const std::string& to,
                                       const std::string& event,
                                       std::function<bool()> guard,
                                       std::function<void()> action) {
    Transition trans(from, to, event);
    trans.guard = guard;
    trans.action = action;
    transitions.push_back(trans);
}

void StateMachine::setInitialState(const std::string& stateName) {
    if (states.find(stateName) == states.end()) {
        Logger::getInstance().error("State not found: " + stateName);
        return;
    }
    initialState = stateName;
}

void StateMachine::start() {
    if (initialState.empty()) {
        Logger::getInstance().error("No initial state set for FSM: " + name);
        return;
    }
    
    isRunning = true;
    transitionTo(initialState);
    Logger::getInstance().info("State machine started: " + name);
}

bool StateMachine::processEvent(const std::string& event) {
    if (!isRunning) return false;
    
    // Find matching transition
    for (const auto& trans : transitions) {
        if (trans.fromState == currentState && trans.event == event) {
            // Check guard condition
            if (trans.guard()) {
                // Execute transition action
                trans.action();
                
                // Transition to new state
                return transitionTo(trans.toState);
            }
        }
    }
    
    return false;  // No transition occurred
}

void StateMachine::update() {
    if (!isRunning) return;
    
    auto* state = getState(currentState);
    if (state && state->onUpdate) {
        state->onUpdate();
    }
}

void StateMachine::reset() {
    if (!initialState.empty()) {
        transitionTo(initialState);
    }
    stateHistory.clear();
    isRunning = false;
}

void StateMachine::printDiagram() const {
    std::cout << "\n=== State Machine: " << name << " ===\n";
    std::cout << "Current State: " << currentState << "\n";
    std::cout << "States: ";
    for (const auto& [name, state] : states) {
        std::cout << name << " ";
    }
    std::cout << "\n\nTransitions:\n";
    for (const auto& trans : transitions) {
        std::cout << "  " << trans.fromState << " --[" << trans.event 
                  << "]--> " << trans.toState << "\n";
    }
    std::cout << "========================\n\n";
}

bool StateMachine::transitionTo(const std::string& newState) {
    if (states.find(newState) == states.end()) {
        Logger::getInstance().error("Invalid state: " + newState);
        return false;
    }
    
    // Exit current state
    if (!currentState.empty()) {
        auto* state = getState(currentState);
        if (state && state->onExit) {
            state->onExit();
        }
    }
    
    std::string oldState = currentState;
    currentState = newState;
    stateHistory.push_back(newState);
    
    // Enter new state
    auto* state = getState(currentState);
    if (state && state->onEntry) {
        state->onEntry();
    }
    
    if (!oldState.empty()) {
        Logger::getInstance().debug("FSM " + name + ": " + oldState + " -> " + newState);
    }
    
    return true;
}

State* StateMachine::getState(const std::string& stateName) {
    auto it = states.find(stateName);
    return (it != states.end()) ? &it->second : nullptr;
}

} // namespace EmbeddedSim
