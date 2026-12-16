#include "task_scheduling.hpp"

#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

void runTaskSchedulingModule(istream& in, ostream& out) {
    int numTasks = 0;
    int numDeps = 0;
    out << "\n--- Module 03: Task Scheduling ---\n";
    out << "Enter number of tasks and dependencies, task names, and dependencies (U V):\n";

    if (!(in >> numTasks >> numDeps) || numTasks <= 0 || numDeps < 0) {
        out << "Invalid input for number of tasks or dependencies.\n";
        return;
    }

    vector<string> names(numTasks);
    unordered_map<string, int> nameToId;
    for (int i = 0; i < numTasks; ++i) {
        if (!(in >> names[i])) {
            out << "Invalid task name.\n";
            return;
        }
        nameToId[names[i]] = i;
    }

    vector<vector<int>> adj(numTasks);
    vector<int> inDegree(numTasks, 0);

    for (int i = 0; i < numDeps; ++i) {
        string uName, vName;
        if (!(in >> uName >> vName)) {
            out << "Invalid dependency entry.\n";
            return;
        }
        auto itU = nameToId.find(uName);
        auto itV = nameToId.find(vName);
        if (itU == nameToId.end() || itV == nameToId.end()) {
            out << "Error: Unknown task in dependency (" << uName << " -> " << vName << ").\n";
            return;
        }
        int u = itU->second;
        int v = itV->second;
        adj[u].push_back(v);
        ++inDegree[v];
    }

// start with all tasks that have zero prerequisites
    queue<int> q;
    for (int i = 0; i < numTasks; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> order;
    order.reserve(numTasks);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            --inDegree[v];
            if (inDegree[v] == 0) {
                q.push(v);
            }
        }
    }

    out << "\n";
    if (static_cast<int>(order.size()) != numTasks) {
        out << "Cycle detected.\n";
        out << "No valid execution order exists.\n";
        return;
    }

    out << "Valid execution order:\n";
    for (size_t i = 0; i < order.size(); ++i) {
        out << names[order[i]];
        if (i + 1 < order.size()) {
            out << " -> ";
        }
    }
    out << "\n";
}
