#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include <string>
#include <map>
#include <functional>
#include <memory>
#include <vector>

namespace EmbeddedSim {

/**
 * @brief Transition between states
 */
struct Transition {
    std::string fromState;
    std::string toState;
    std::string event;
    std::function<bool()> guard;  // Condition to allow transition
    std::function<void()> action; // Action to execute during transition
    
    Transition(const std::string& from, const std::string& to, 
               const std::string& evt)
        : fromState(from), toState(to), event(evt), 
          guard([]() { return true; }), 
          action([]() {}) {}
};

/**
 * @brief State in the state machine
 */
struct State {
    std::string name;
    std::function<void()> onEntry;  // Called when entering state
    std::function<void()> onExit;   // Called when exiting state
    std::function<void()> onUpdate; // Called every update cycle
    
    explicit State(const std::string& n) 
        : name(n), onEntry([]() {}), onExit([]() {}), onUpdate([]() {}) {}
};

/**
 * @brief Finite State Machine implementation
 * 
 * Generic FSM for implementing complex control logic.
 * Useful for mode-based control, behavior trees, etc.
 */
class StateMachine {
public:
    StateMachine(const std::string& name);
    
    /**
     * @brief Add state to machine
     */
    void addState(const std::string& stateName);
    
    /**
     * @brief Add state with callbacks
     */
    void addState(const std::string& stateName,
                  std::function<void()> onEntry,
                  std::function<void()> onExit = []() {},
                  std::function<void()> onUpdate = []() {});
    
    /**
     * @brief Add transition between states
     */
    void addTransition(const std::string& from, const std::string& to,
                      const std::string& event);
    
    /**
     * @brief Add guarded transition (with condition)
     */
    void addGuardedTransition(const std::string& from, const std::string& to,
                             const std::string& event,
                             std::function<bool()> guard,
                             std::function<void()> action = []() {});
    
    /**
     * @brief Set initial state
     */
    void setInitialState(const std::string& stateName);
    
    /**
     * @brief Start state machine
     */
    void start();
    
    /**
     * @brief Process event
     * @return true if transition occurred
     */
    bool processEvent(const std::string& event);
    
    /**
     * @brief Update current state (calls onUpdate)
     */
    void update();
    
    /**
     * @brief Reset to initial state
     */
    void reset();
    
    /**
     * @brief Get current state name
     */
    std::string getCurrentState() const { return currentState; }
    
    /**
     * @brief Check if in specific state
     */
    bool isInState(const std::string& stateName) const {
        return currentState == stateName;
    }
    
    /**
     * @brief Get state history
     */
    std::vector<std::string> getStateHistory() const { return stateHistory; }
    
    /**
     * @brief Print state machine diagram (debug)
     */
    void printDiagram() const;

private:
    std::string name;
    std::string currentState;
    std::string initialState;
    bool isRunning;
    
    std::map<std::string, State> states;
    std::vector<Transition> transitions;
    std::vector<std::string> stateHistory;
    
    bool transitionTo(const std::string& newState);
    State* getState(const std::string& stateName);
};

} // namespace EmbeddedSim

#endif // STATE_MACHINE_H
