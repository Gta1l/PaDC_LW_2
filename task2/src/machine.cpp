#include "machine.h"

Machine::Machine(int id)
    : id_(id), operational_(true), busy_(false), processedCount_(0) {}

Machine::Machine(Machine&& other) noexcept
    : id_(other.id_),
      operational_(other.operational_.load()),
      busy_(other.busy_.load()),
      processedCount_(other.processedCount_.load()) {}

bool Machine::tryAcquire() {
    if (!operational_.load()) return false;
    bool expected = false;
    return busy_.compare_exchange_strong(expected, true);
}

void Machine::release() {
    ++processedCount_;
    busy_.store(false);
}

bool Machine::isOperational() const {
    return operational_.load();
}

void Machine::setOperational(bool state) {
    operational_.store(state);
}

int Machine::getId() const {
    return id_;
}

int Machine::getProcessedCount() const {
    return processedCount_.load();
}
