#pragma once

#include <string>
#include <vector>

enum class TaskStatus {
    Unfinished,
    InProgress,
    Finished
};

class Task {
private:
    std::string name;
    TaskStatus status;
    std::vector<std::string> allowedTabs;

public:
    Task(const std::string& taskName, const TaskStatus& taskStatus, const std::vector<std::string>& tabs): name(taskName), status(taskStatus), 
allowedTabs(tabs) {
    }

    void addBrowser(const std::string& tab) {
        allowedTabs.push_back(tab);
    }

    void deleteBrowser(const std::string& tab) {
        int index;
        bool found = false;
        for (int i = 0; i < allowedTabs.size(); i++) {
            if (allowedTabs[i] == tab) {
                index = i;
                found = true;
                break;
            }
        }

        if (found) {
            allowedTabs.erase(allowedTabs.begin() + index);
        }
    }

    void updateStatus(TaskStatus newStatus) {
        status = newStatus;
    }

    const std::string& showTaskName() const{
        return name;
    }

    std::string showStatus() const{
        switch (status) {
            case TaskStatus::Finished:
                return "finished";

            case TaskStatus::InProgress:
                return "in progress";
            
            case TaskStatus::Unfinished:
                return "unfinished";
        }

        return "unknown";
    }


};

class Timer {
private:
    int workDuration = 45;
    int breakDuration = 15;

public:
    void updateWorkTime(const int& newWorkTime) {
        workDuration = newWorkTime;
    }

    void updateBreakTime(const int& newBreakTime) {
        breakDuration = newBreakTime;
    }

    const int& workDurationTime() const{
        return workDuration;
    }

    const int& breakDurationTime() const{
        return breakDuration;
    }
};


class TaskList {
private:
    std::vector<Task> taskList;

public:
    void addTaskToList(const Task& newTask) {
        taskList.push_back(newTask);
    }

    const std::vector<Task>& showAllTasks() const{
        return taskList;
    }
};

