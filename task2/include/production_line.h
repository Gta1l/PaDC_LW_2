#pragma once
#include "order.h"
#include "machine.h"

#include <vector>
#include <queue>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <condition_variable>
#include <functional>

struct OrderCompare {
    bool operator()(const Order& a, const Order& b) const {
        return a.priority > b.priority;
    }
};

class ProductionLine {
public:
    explicit ProductionLine(int machineCount);

    void submitOrder(Order order);
    void run();
    void stop();
    void simulateMachineFault(int machineId);

private:
    void workerLoop(int workerId);
    bool processOnAnyMachine(const Order& order);
    void redistributeFromFaulted(int machineId);
    void printStats();

    std::vector<Machine> machines_;

    std::priority_queue<Order, std::vector<Order>, OrderCompare> orderQueue_;
    std::mutex queueMutex_;
    std::condition_variable queueCv_;

    std::mutex outputMutex_;
    std::atomic<bool> running_;
    std::atomic<int> completedCount_;
};
