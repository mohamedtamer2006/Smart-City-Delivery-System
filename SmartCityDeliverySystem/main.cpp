#include <iostream>
#include <limits>

#include "knapsack.hpp"
#include "mst.hpp"
#include "shortest_path.hpp"
#include "task_scheduling.hpp"

using namespace std;

namespace {

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void printMenu() {
    cout << "\n========================================\n"
              << "      Smart City Delivery System\n"
              << "========================================\n"
              << "1. Shortest Path Optimization (Dijkstra & Floyd-Warshall)\n"
              << "2. Minimum-Cost Infrastructure (Kruskal's MST)\n"
              << "3. Task Scheduling (Topological Sort & Cycle Detection)\n"
              << "4. Delivery Truck Optimization (0/1 Knapsack)\n"
              << "0. Exit\n"
              << "Choose a module: ";
}

}

int main() {
    int choice = -1;
    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid choice. Please enter a number from 0 to 4.\n";
            clearInputStream();
            continue;
        }

        switch (choice) {
            case 1:
                runShortestPathModule();
                break;
            case 2:
                runMstModule();
                break;
            case 3:
                runTaskSchedulingModule();
                break;
            case 4:
                runKnapsackModule();
                break;
            case 0:
                cout << "Exiting Smart City Delivery System. Goodbye!\n";
                return 0;
            default:
                cout << "Unknown option. Please choose between 0 and 4.\n";
                break;
        }

        // If a module encountered bad input mid-stream, reset cin before next menu prompt.
        if (!cin) {
            clearInputStream();
        }
    }
    return 0;
}
