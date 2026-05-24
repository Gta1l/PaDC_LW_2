#pragma once
#include <string>

struct Order {
    int id;
    int priority;
    int duration;
    bool urgent;

    bool operator>(const Order& other) const {
        return priority > other.priority;
    }
};
