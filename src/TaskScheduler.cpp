#include "TaskScheduler.h"
#include "Logger.h"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <chrono>

namespace EmbeddedSim {

Task::Task(const std::string& name, std::function<void(double)> callback,
           TaskPriority priority, double period)
    : name(name), callback(callback), priority(priority),
      state(TaskState::READY), period(period), lastExecutionTime(-1e9),
      executionCount(0), totalExecutionTime(0.0), maxExecutionTime(0.0),
      deadline(0.0), periodic(period > 0.0), enabled(true) {
}

TaskScheduler::TaskScheduler()
    : totalSimulationTime(0.0), totalBusyTime(0.0) {
}

void TaskScheduler::addTask(std::shared_ptr<Task> task) {
    tasks.push_back(task);
    sortTasksByPriority();
    Logger::getInstance().info("Task added: " + task->name + 
                              " (Priority: " + std::to_string(static_cast<int>(task->priority)) + ")");
}

void TaskScheduler::removeTask(const std::string& taskName) {
    auto it = std::remove_if(tasks.begin(), tasks.end(),
        [&taskName](const std::shared_ptr<Task>& task) {
            return task->name == taskName;
        });
    
    if (it != tasks.end()) {
        tasks.erase(it, tasks.end());
        Logger::getInstance().info("Task removed: " + taskName);
    }
}

void TaskScheduler::suspendTask(const std::string& taskName) {
    auto task = getTask(taskName);
    if (task) {
        task->state = TaskState::SUSPENDED;
        Logger::getInstance().info("Task suspended: " + taskName);
    }
}

void TaskScheduler::resumeTask(const std::string& taskName) {
    auto task = getTask(taskName);
    if (task && task->state == TaskState::SUSPENDED) {
        task->state = TaskState::READY;
        Logger::getInstance().info("Task resumed: " + taskName);
    }
}

void TaskScheduler::execute(double currentTime) {
    totalSimulationTime = currentTime;
    
    // Execute tasks based on priority and readiness
    for (auto& task : tasks) {
        if (!task->enabled || task->state == TaskState::SUSPENDED) {
            continue;
        }
        
        if (isTaskReady(task, currentTime)) {
            // Measure execution time
            auto startTime = std::chrono::high_resolution_clock::now();
            
            task->state = TaskState::RUNNING;
            task->callback(currentTime);
            task->state = TaskState::READY;
            
            auto endTime = std::chrono::high_resolution_clock::now();
            double execTime = std::chrono::duration<double, std::milli>(endTime - startTime).count();
            
            // Update statistics
            task->executionCount++;
            task->totalExecutionTime += execTime;
            task->maxExecutionTime = std::max(task->maxExecutionTime, execTime);
            task->lastExecutionTime = currentTime;
            totalBusyTime += execTime;
            
            // Check deadline miss
            if (task->deadline > 0.0 && execTime > task->deadline) {
                Logger::getInstance().warning("Deadline missed for task: " + task->name +
                                             " (Exec: " + std::to_string(execTime) + 
                                             "ms, Deadline: " + std::to_string(task->deadline) + "ms)");
            }
        }
    }
}

std::shared_ptr<Task> TaskScheduler::getTask(const std::string& taskName) {
    auto it = std::find_if(tasks.begin(), tasks.end(),
        [&taskName](const std::shared_ptr<Task>& task) {
            return task->name == taskName;
        });
    
    return (it != tasks.end()) ? *it : nullptr;
}

double TaskScheduler::getCpuUtilization() const {
    if (totalSimulationTime <= 0.0) return 0.0;
    return (totalBusyTime / totalSimulationTime) * 100.0;
}

void TaskScheduler::printTaskStatistics() const {
    std::cout << "\n========== Task Scheduler Statistics ==========\n";
    std::cout << "Total Simulation Time: " << totalSimulationTime << " ms\n";
    std::cout << "CPU Utilization: " << std::fixed << std::setprecision(2) 
              << getCpuUtilization() << "%\n\n";
    
    std::cout << std::left << std::setw(20) << "Task Name"
              << std::setw(12) << "Priority"
              << std::setw(12) << "Exec Count"
              << std::setw(15) << "Avg Time (ms)"
              << std::setw(15) << "Max Time (ms)"
              << "\n";
    std::cout << std::string(74, '-') << "\n";
    
    for (const auto& task : tasks) {
        double avgTime = (task->executionCount > 0) ? 
                        (task->totalExecutionTime / task->executionCount) : 0.0;
        
        std::cout << std::left << std::setw(20) << task->name
                  << std::setw(12) << static_cast<int>(task->priority)
                  << std::setw(12) << task->executionCount
                  << std::setw(15) << std::fixed << std::setprecision(4) << avgTime
                  << std::setw(15) << std::fixed << std::setprecision(4) << task->maxExecutionTime
                  << "\n";
    }
    std::cout << "===============================================\n\n";
}

void TaskScheduler::reset() {
    totalSimulationTime = 0.0;
    totalBusyTime = 0.0;
    
    for (auto& task : tasks) {
        task->lastExecutionTime = -1e9;
        task->executionCount = 0;
        task->totalExecutionTime = 0.0;
        task->maxExecutionTime = 0.0;
        task->state = TaskState::READY;
    }
}

void TaskScheduler::sortTasksByPriority() {
    std::sort(tasks.begin(), tasks.end(),
        [](const std::shared_ptr<Task>& a, const std::shared_ptr<Task>& b) {
            return a->priority > b->priority;  // Higher priority first
        });
}

bool TaskScheduler::isTaskReady(const std::shared_ptr<Task>& task, double currentTime) const {
    if (!task->periodic) {
        // One-shot task: execute only once
        return task->executionCount == 0;
    } else {
        // Periodic task: check if period has elapsed
        return (currentTime - task->lastExecutionTime) >= task->period;
    }
}

} // namespace EmbeddedSim
