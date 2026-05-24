#include "turnstile.h"

Turnstile::Turnstile(int id)
    : id_(id), working_(true), occupied_(false) {}

Turnstile::Turnstile(Turnstile&& other) noexcept
    : id_(other.id_),
      working_(other.working_.load()),
      occupied_(other.occupied_.load()) {}

bool Turnstile::tryEnter() {
    if (!working_.load()) return false;
    bool expected = false;
    return occupied_.compare_exchange_strong(expected, true);
}

void Turnstile::release() {
    occupied_.store(false);
}

bool Turnstile::isWorking() const {
    return working_.load();
}

void Turnstile::setWorking(bool state) {
    working_.store(state);
}

int Turnstile::getId() const {
    return id_;
}
