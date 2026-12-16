#include "knapsack.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

namespace {

struct Order {
    string id;
    int weight;
    long long profit;
};

}

void runKnapsackModule(istream& in, ostream& out) {
    int numOrders = 0;
    int capacity = 0;
    out << "\n--- Module 04: Delivery Truck Optimization (0/1 Knapsack) ---\n";
    out << "Enter number of orders and truck capacity, followed by each order (ID weight profit):\n";

    if (!(in >> numOrders >> capacity) || numOrders < 0 || capacity < 0) {
        out << "Invalid input for number of orders or truck capacity.\n";
        return;
    }

    vector<Order> orders(numOrders);
    for (int i = 0; i < numOrders; ++i) {
        if (!(in >> orders[i].id >> orders[i].weight >> orders[i].profit)) {
            out << "Invalid order entry.\n";
            return;
        }
        if (orders[i].weight <= 0 || orders[i].profit < 0) {
            out << "Error: Order weight must be positive and profit must be non-negative.\n";
            return;
        }
    }

    // dp[i][w] = maximum profit using a subset of the first i orders within weight limit w.
    vector<vector<long long>> dp(
        numOrders + 1, vector<long long>(capacity + 1, 0));

    for (int i = 1; i <= numOrders; ++i) {
        int wt = orders[i - 1].weight;
        long long val = orders[i - 1].profit;
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (wt <= w) {
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt] + val);
            }
        }
    }

    // Backtrack to find which orders were selected.
    vector<int> selectedIndices;
    int w = capacity;
    int totalWeight = 0;
    for (int i = numOrders; i >= 1; --i) {
        if (dp[i][w] != dp[i - 1][w]) {
            selectedIndices.push_back(i - 1);
            w -= orders[i - 1].weight;
            totalWeight += orders[i - 1].weight;
        }
    }
    reverse(selectedIndices.begin(), selectedIndices.end());

    out << "\nSelected orders: ";
    if (selectedIndices.empty()) {
        out << "None\n";
    } else {
        for (size_t i = 0; i < selectedIndices.size(); ++i) {
            out << orders[selectedIndices[i]].id;
            if (i + 1 < selectedIndices.size()) {
                out << " ";
            }
        }
        out << "\n";
    }
    out << "Total weight: " << totalWeight << "\n";
    out << "Maximum profit: " << dp[numOrders][capacity] << "\n";

}
