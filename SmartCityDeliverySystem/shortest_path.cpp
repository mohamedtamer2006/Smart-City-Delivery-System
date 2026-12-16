#include "shortest_path.hpp"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

namespace {

const long long INF = numeric_limits<long long>::max() / 4;

struct Edge {
    int to;
    long long cost;
};

// Runs Dijkstra's algorithm
void dijkstra(int source,
              const vector<vector<Edge>>& adj,
              vector<long long>& dist,
              vector<int>& parent) {
    int n = static_cast<int>(adj.size());
    dist.assign(n, INF);
    parent.assign(n, -1);

    using State = pair<long long, int>; // (distance, vertex)
    priority_queue<State, vector<State>, greater<State>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        State top = pq.top();
        pq.pop();
        long long d = top.first;
        int u = top.second;

        // Skip stale entries
        if (d > dist[u]) {
            continue;
        }

        for (const Edge& e : adj[u]) {
            if (dist[u] + e.cost < dist[e.to]) {
                dist[e.to] = dist[u] + e.cost;
                parent[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }
}

// Runs Floyd-Warshall
void floydWarshall(vector<vector<long long>>& matrix) {
    int n = static_cast<int>(matrix.size());
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (matrix[i][k] == INF) {
                continue;
            }
            for (int j = 0; j < n; ++j) {
                if (matrix[k][j] == INF) {
                    continue;
                }
                if (matrix[i][k] + matrix[k][j] < matrix[i][j]) {
                    matrix[i][j] = matrix[i][k] + matrix[k][j];
                }
            }
        }
    }
}

}

void runShortestPathModule(istream& in, ostream& out) {
    int numLocations = 0;
    int numRoads = 0;
    out << "\n--- Module 01: Shortest Path Optimization ---\n";
    out << "Enter number of locations and roads, location names, roads (from to cost), and warehouse destination:\n";

    if (!(in >> numLocations >> numRoads) || numLocations <= 0 || numRoads < 0) {
        out << "Invalid input for number of locations or roads.\n";
        return;
    }

    vector<string> names(numLocations);
    unordered_map<string, int> nameToId;
    for (int i = 0; i < numLocations; ++i) {
        if (!(in >> names[i])) {
            out << "Invalid location name.\n";
            return;
        }
        nameToId[names[i]] = i;
    }

    vector<vector<Edge>> adj(numLocations);
    vector<vector<long long>> matrix(
        numLocations, vector<long long>(numLocations, INF));
    for (int i = 0; i < numLocations; ++i) {
        matrix[i][i] = 0;
    }

    for (int i = 0; i < numRoads; ++i) {
        string uName, vName;
        long long cost = 0;
        if (!(in >> uName >> vName >> cost)) {
            out << "Invalid road entry.\n";
            return;
        }
        if (cost < 0) {
            out << "Error: Road cost must be non-negative for Dijkstra's algorithm.\n";
            return;
        }
        auto itU = nameToId.find(uName);
        auto itV = nameToId.find(vName);
        if (itU == nameToId.end() || itV == nameToId.end()) {
            out << "Error: Unknown location in road (" << uName << ", " << vName << ").\n";
            return;
        }
        int u = itU->second;
        int v = itV->second;

        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});

        // Keep minimum cost
        if (cost < matrix[u][v]) {
            matrix[u][v] = cost;
            matrix[v][u] = cost;
        }
    }

    string warehouseName, destName;
    if (!(in >> warehouseName >> destName)) {
        out << "Invalid warehouse or destination.\n";
        return;
    }

    auto itW = nameToId.find(warehouseName);
    auto itD = nameToId.find(destName);
    if (itW == nameToId.end() || itD == nameToId.end()) {
        out << "Error: Unknown warehouse or destination location.\n";
        return;
    }

    int src = itW->second;
    int dst = itD->second;

    // 1. Dijkstra from selected warehouse
    vector<long long> dist;
    vector<int> parent;
    dijkstra(src, adj, dist, parent);

    out << "\nDijkstra from " << warehouseName << ":\n";
    for (int i = 0; i < numLocations; ++i) {
        out << names[i] << ": ";
        if (dist[i] == INF) {
            out << "INF";
        } else {
            out << dist[i];
        }
        if (i + 1 < numLocations) {
            out << "  ";
        }
    }
    out << "\n";

    if (dist[dst] == INF) {
        out << "Path to " << destName << ": No path\n";
    } else {
        vector<int> path;
        for (int cur = dst; cur != -1; cur = parent[cur]) {
            path.push_back(cur);
        }
        reverse(path.begin(), path.end());

        out << "Path to " << destName << ": ";
        for (size_t i = 0; i < path.size(); ++i) {
            out << names[path[i]];
            if (i + 1 < path.size()) {
                out << " -> ";
            }
        }
        out << "\n";
        out << "Total cost: " << dist[dst] << "\n";
    }

    // 2. Floyd-Warshall for all pairs
    floydWarshall(matrix);

    int colWidth = 5;
    for (const string& name : names) {
        colWidth = max(colWidth, static_cast<int>(name.size()) + 2);
    }

    out << "\nFloyd-Warshall matrix:\n";
    out << setw(colWidth) << " ";
    for (int j = 0; j < numLocations; ++j) {
        out << setw(colWidth) << names[j];
    }
    out << "\n";

    for (int i = 0; i < numLocations; ++i) {
        out << left << setw(colWidth) << names[i] << right;
        for (int j = 0; j < numLocations; ++j) {
            if (matrix[i][j] == INF) {
                out << setw(colWidth) << "INF";
            } else {
                out << setw(colWidth) << matrix[i][j];
            }
        }
        out << "\n";
    }
}
