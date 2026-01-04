#include "EventQueue.h"

namespace EmbeddedSim {

EventQueue::EventQueue() {
}

void EventQueue::scheduleEvent(double triggerTime, const std::string& name, 
                               std::function<void()> callback) {
    Event event;
    event.triggerTime = triggerTime;
    event.name = name;
    event.callback = callback;
    events.push(event);
}

void EventQueue::processEvents(double currentTime) {
    while (!events.empty() && events.top().triggerTime <= currentTime) {
        Event event = events.top();
        events.pop();
        
        if (event.callback) {
            event.callback();
        }
    }
}

void EventQueue::clear() {
    while (!events.empty()) {
        events.pop();
    }
}

} // namespace EmbeddedSim
