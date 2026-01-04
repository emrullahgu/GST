#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <functional>
#include <vector>
#include <string>
#include <memory>

namespace EmbeddedSim {

enum class TaskPriority {
    IDLE = 0,
    LOW = 1,
    NORMAL = 2,
    HIGH = 3,
    CRITICAL = 4
};

enum class TaskState {
    READY,
    RUNNING,
    BLOCKED,
    SUSPENDED
};

struct Task {
    std::string name;
    std::function<void(double)> callback;
    TaskPriority priority;
    TaskState state;
    
    double period;           // Task period in ms (0 = one-shot)
    double lastExecutionTime;
    double executionCount;
    double totalExecutionTime;
    double maxExecutionTime;
    double deadline;         // Relative deadline in ms (0 = no deadline)
    
    bool periodic;
    bool enabled;
    
    Task(const std::string& name, std::function<void(double)> callback,
         TaskPriority priority = TaskPriority::NORMAL, double period = 0.0);
};

class TaskScheduler {
public:
    TaskScheduler();
    
    // Add task to scheduler
    void addTask(std::shared_ptr<Task> task);
    
    // Remove task
    void removeTask(const std::string& taskName);
    
    // Suspend/resume task
    void suspendTask(const std::string& taskName);
    void resumeTask(const std::string& taskName);
    
    // Execute scheduler (called every simulation step)
    void execute(double currentTime);
    
    // Get task by name
    std::shared_ptr<Task> getTask(const std::string& taskName);
    
    // Statistics
    size_t getTaskCount() const { return tasks.size(); }
    double getCpuUtilization() const;
    void printTaskStatistics() const;
    
    // Reset scheduler
    void reset();

private:
    std::vector<std::shared_ptr<Task>> tasks;
    double totalSimulationTime;
    double totalBusyTime;
    
    void sortTasksByPriority();
    bool isTaskReady(const std::shared_ptr<Task>& task, double currentTime) const;
};

} // namespace EmbeddedSim

#endif // TASK_SCHEDULER_H
