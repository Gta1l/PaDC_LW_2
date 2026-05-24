#pragma once
#include <atomic>

class Machine {
public:
    explicit Machine(int id);
    Machine(Machine&&) noexcept;

    bool tryAcquire();
    void release();
    bool isOperational() const;
    void setOperational(bool state);
    int getId() const;
    int getProcessedCount() const;

private:
    int id_;
    std::atomic<bool> operational_;
    std::atomic<bool> busy_;
    std::atomic<int> processedCount_;
};
