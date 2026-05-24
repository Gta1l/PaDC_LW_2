#include "access_system.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

int main() {
    std::cout << "Intelligent Access Control System\n";
    std::cout << "Building: 5 entrances (turnstiles), expandable up to 8\n\n";

    AccessSystem system(5, 8);

    std::thread producer([&system]() {
        std::vector<Employee> employees;
        for (int i = 1; i <= 20; ++i) {
            EmployeePriority prio = (i % 5 == 0) ? EmployeePriority::HIGH : EmployeePriority::NORMAL;
            employees.push_back({i, prio, "Employee_" + std::to_string(i)});
        }

        for (auto& emp : employees) {
            system.employeeArrives(emp);
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }

        std::this_thread::sleep_for(std::chrono::seconds(5));
        system.stop();
    });

    system.run();
    producer.join();

    std::cout << "\nAll employees have entered the building\n";
    return 0;
}
