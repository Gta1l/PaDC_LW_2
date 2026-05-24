#pragma once
#include "employee.h"
#include "turnstile.h"

#include <vector>
#include <queue>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <condition_variable>

struct EmployeeCompare {
    bool operator()(const Employee& a, const Employee& b) const;
};

class AccessSystem {
public:
    AccessSystem(int initialTurnstiles, int maxTurnstiles);

    void employeeArrives(Employee emp);
    void run();
    void stop();

private:
    void processQueue();
    void expandTurnstiles();
    bool tryPassThroughAny(const Employee& emp);
    void handleFaultedTurnstile(int turnstileId);

    int maxTurnstiles_;
    std::vector<Turnstile> turnstiles_;

    std::priority_queue<Employee, std::vector<Employee>, EmployeeCompare> waitQueue_;
    std::mutex queueMutex_;
    std::condition_variable queueCv_;

    std::mutex outputMutex_;
    std::atomic<bool> running_;
    std::atomic<int> waitingCount_;
};
