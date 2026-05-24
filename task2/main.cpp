#include "production_line.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <random>

int main() {
    std::cout << "Flexible Production Line System\n";
    std::cout << "Machines: 4 | Dynamic priority queue | Fault recovery enabled\n\n";

    ProductionLine line(4);

    std::thread orderGenerator([&line]() {
        std::mt19937 rng(42);
        std::uniform_int_distribution<> durDist(1, 3);
        std::uniform_int_distribution<> prioNorm(2, 5);
        std::vector<Order> orders = {
            {1,  1, durDist(rng), true },
            {2,  3, durDist(rng), false},
            {3,  2, durDist(rng), false},
            {4,  1, durDist(rng), true },
            {5,  4, durDist(rng), false},
            {6,  2, durDist(rng), false},
            {7,  1, durDist(rng), true },
            {8,  5, durDist(rng), false},
            {9,  3, durDist(rng), false},
            {10, 1, durDist(rng), true },
            {11, 4, durDist(rng), false},
            {12, 2, durDist(rng), false},
        };

        for (auto& order : orders) {
            line.submitOrder(order);
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        line.simulateMachineFault(2);

        std::this_thread::sleep_for(std::chrono::seconds(8));
        line.stop();
    });

    line.run();
    orderGenerator.join();

    return 0;
}
