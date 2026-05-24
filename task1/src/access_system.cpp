#include "access_system.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <random>

bool EmployeeCompare::operator()(const Employee& a, const Employee& b) const {
    return static_cast<int>(a.priority) > static_cast<int>(b.priority);
}

AccessSystem::AccessSystem(int initialTurnstiles, int maxTurnstiles)
    : maxTurnstiles_(maxTurnstiles), running_(true), waitingCount_(0)
{
    for (int i = 0; i < initialTurnstiles; ++i) {
        turnstiles_.emplace_back(i + 1);
    }
}

void AccessSystem::employeeArrives(Employee emp) {
    {
        std::lock_guard<std::mutex> lock(queueMutex_);
        waitQueue_.push(emp);
        ++waitingCount_;
    }

    {
        std::lock_guard<std::mutex> lock(outputMutex_);
        std::string prio = (emp.priority == EmployeePriority::HIGH) ? "HIGH" : "NORMAL";
        std::cout << "[ARRIVAL] Employee #" << emp.id
                  << " (" << prio << " priority) joined the queue. "
                  << "Queue size: " << waitingCount_.load() << "\n";
    }

    if (waitingCount_.load() > 5) {
        expandTurnstiles();
    }

    queueCv_.notify_one();
}

void AccessSystem::expandTurnstiles() {
    std::lock_guard<std::mutex> lock(queueMutex_);
    int current = static_cast<int>(turnstiles_.size());
    if (current < maxTurnstiles_) {
        turnstiles_.emplace_back(current + 1);
        std::lock_guard<std::mutex> outLock(outputMutex_);
        std::cout << "[SYSTEM] Queue overloaded. Opening additional turnstile #"
                  << current + 1 << ". Total active turnstiles: " << turnstiles_.size() << "\n";
    }
}

bool AccessSystem::tryPassThroughAny(const Employee& emp) {
    for (auto& t : turnstiles_) {
        if (!t.isWorking()) continue;
        if (t.tryEnter()) {
            {
                std::lock_guard<std::mutex> lock(outputMutex_);
                std::string prio = (emp.priority == EmployeePriority::HIGH) ? "HIGH" : "NORMAL";
                std::cout << "[ENTER] Employee #" << emp.id
                          << " (" << prio << ") passing through turnstile #"
                          << t.getId() << "\n";
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(300));

            t.release();

            static thread_local std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<> faultDist(1, 10);
            if (faultDist(rng) == 1) {
                handleFaultedTurnstile(t.getId());
            }

            return true;
        }
    }
    return false;
}

void AccessSystem::handleFaultedTurnstile(int turnstileId) {
    for (auto& t : turnstiles_) {
        if (t.getId() == turnstileId) {
            t.setWorking(false);
            std::lock_guard<std::mutex> lock(outputMutex_);
            std::cout << "[FAULT] Turnstile #" << turnstileId
                      << " has malfunctioned. Rerouting employees to other turnstiles.\n";
            return;
        }
    }
}

void AccessSystem::processQueue() {
    while (running_.load()) {
        Employee emp{};
        bool hasEmployee = false;

        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            queueCv_.wait_for(lock, std::chrono::milliseconds(100), [this] {
                return !waitQueue_.empty() || !running_.load();
            });

            if (!waitQueue_.empty()) {
                emp = waitQueue_.top();
                waitQueue_.pop();
                --waitingCount_;
                hasEmployee = true;
            }
        }

        if (hasEmployee) {
            while (!tryPassThroughAny(emp)) {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
        }
    }
}

void AccessSystem::run() {
    std::vector<std::thread> workers;
    int workerCount = static_cast<int>(turnstiles_.size());
    for (int i = 0; i < workerCount; ++i) {
        workers.emplace_back(&AccessSystem::processQueue, this);
    }
    for (auto& w : workers) {
        w.join();
    }
}

void AccessSystem::stop() {
    running_.store(false);
    queueCv_.notify_all();
}
