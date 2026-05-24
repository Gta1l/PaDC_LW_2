#include "production_line.h"
#include <iostream>
#include <thread>
#include <chrono>

ProductionLine::ProductionLine(int machineCount)
    : running_(true), completedCount_(0)
{
    for (int i = 0; i < machineCount; ++i) {
        machines_.emplace_back(i + 1);
    }
}

void ProductionLine::submitOrder(Order order) {
    {
        std::lock_guard<std::mutex> lock(queueMutex_);
        orderQueue_.push(order);
    }

    {
        std::lock_guard<std::mutex> lock(outputMutex_);
        std::string urgentTag = order.urgent ? " [URGENT]" : "";
        std::cout << "[QUEUE] Order #" << order.id
                  << " submitted | priority=" << order.priority
                  << " | duration=" << order.duration << "s"
                  << urgentTag << "\n";
    }

    queueCv_.notify_one();
}

bool ProductionLine::processOnAnyMachine(const Order& order) {
    for (auto& machine : machines_) {
        if (!machine.isOperational()) continue;
        if (machine.tryAcquire()) {
            {
                std::lock_guard<std::mutex> lock(outputMutex_);
                std::string urgentTag = order.urgent ? " [URGENT]" : "";
                std::cout << "[START] Order #" << order.id
                          << urgentTag
                          << " -> Machine #" << machine.getId()
                          << " (priority=" << order.priority << ")\n";
            }

            std::this_thread::sleep_for(std::chrono::seconds(order.duration));

            machine.release();

            ++completedCount_;

            {
                std::lock_guard<std::mutex> lock(outputMutex_);
                std::cout << "[DONE ] Order #" << order.id
                          << " completed on Machine #" << machine.getId()
                          << " | Total completed: " << completedCount_.load() << "\n";
            }

            return true;
        }
    }
    return false;
}

void ProductionLine::redistributeFromFaulted(int machineId) {
    std::lock_guard<std::mutex> lock(outputMutex_);
    std::cout << "[FAULT] Machine #" << machineId
              << " is down. Orders will be redistributed to remaining machines.\n";

    int operational = 0;
    for (auto& m : machines_) {
        if (m.isOperational()) ++operational;
    }
    std::cout << "[INFO ] Operational machines: " << operational << "/"
              << machines_.size() << "\n";
}

void ProductionLine::workerLoop(int workerId) {
    while (running_.load()) {
        Order order{};
        bool hasOrder = false;

        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            queueCv_.wait_for(lock, std::chrono::milliseconds(150), [this] {
                return !orderQueue_.empty() || !running_.load();
            });

            if (!orderQueue_.empty()) {
                order = orderQueue_.top();
                orderQueue_.pop();
                hasOrder = true;
            }
        }

        if (hasOrder) {
            while (!processOnAnyMachine(order) && running_.load()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        }
    }
}

void ProductionLine::run() {
    std::vector<std::thread> workers;
    for (int i = 0; i < static_cast<int>(machines_.size()); ++i) {
        workers.emplace_back(&ProductionLine::workerLoop, this, i + 1);
    }
    for (auto& w : workers) {
        w.join();
    }
    printStats();
}

void ProductionLine::stop() {
    running_.store(false);
    queueCv_.notify_all();
}

void ProductionLine::simulateMachineFault(int machineId) {
    for (auto& m : machines_) {
        if (m.getId() == machineId) {
            m.setOperational(false);
            redistributeFromFaulted(machineId);
            return;
        }
    }
}

void ProductionLine::printStats() {
    std::cout << "\n=== Production Line Statistics ===\n";
    for (auto& m : machines_) {
        std::string status = m.isOperational() ? "OK" : "FAULTED";
        std::cout << "Machine #" << m.getId()
                  << " | Status: " << status
                  << " | Orders processed: " << m.getProcessedCount() << "\n";
    }
    std::cout << "Total orders completed: " << completedCount_.load() << "\n";
}
