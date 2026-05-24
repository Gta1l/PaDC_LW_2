#pragma once
#include <atomic>

class Turnstile {
public:
    explicit Turnstile(int id);
    Turnstile(Turnstile&&) noexcept;

    bool tryEnter();
    void release();
    bool isWorking() const;
    void setWorking(bool state);
    int getId() const;

private:
    int id_;
    std::atomic<bool> working_;
    std::atomic<bool> occupied_;
};
