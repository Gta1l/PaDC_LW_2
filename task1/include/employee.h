#pragma once
#include <string>

enum class EmployeePriority {
    HIGH,
    NORMAL
};

struct Employee {
    int id;
    EmployeePriority priority;
    std::string name;
};
