#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <functional>
#include <queue>
#include <string>

namespace EmbeddedSim {

struct Event {
    double triggerTime;
    std::string name;
    std::function<void()> callback;
    
    bool operator>(const Event& other) const {
        return triggerTime > other.triggerTime;
    }
};

class EventQueue {
public:
    EventQueue();
    
    // Schedule an event
    void scheduleEvent(double triggerTime, const std::string& name, std::function<void()> callback);
    
    // Process all events up to current time
    void processEvents(double currentTime);
    
    // Clear all pending events
    void clear();
    
    // Get number of pending events
    size_t size() const { return events.size(); }

private:
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> events;
};

} // namespace EmbeddedSim

#endif // EVENT_QUEUE_H
