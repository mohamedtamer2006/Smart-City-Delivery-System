#include "mst.hpp"

#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

namespace {

struct Link {
    int u;
    int v;
    long long cost;
};

class DisjointSet {
public:
    explicit DisjointSet(int n) : parent_(n), rank_(n, 0) {
        iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]); // Path compression
        }
        return parent_[x];
    }

    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) {
            return false;
        }
        if (rank_[ra] < rank_[rb]) {
            swap(ra, rb);
        }
        parent_[rb] = ra;
        if (rank_[ra] == rank_[rb]) {
            ++rank_[ra];
        }
        return true;
    }

private:
    vector<int> parent_;
    vector<int> rank_;
};

}

void runMstModule(istream& in, ostream& out) {
    int numLocations = 0;
    int numLinks = 0;
    out << "\n--- Module 02: Minimum-Cost Infrastructure ---\n";
    out << "Enter number of locations and candidate links, location names, and links (from to cost):\n";

    if (!(in >> numLocations >> numLinks) || numLocations <= 0 || numLinks < 0) {
        out << "Invalid input for number of locations or links.\n";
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

    vector<Link> links;
    links.reserve(numLinks);
    for (int i = 0; i < numLinks; ++i) {
        string uName, vName;
        long long cost = 0;
        if (!(in >> uName >> vName >> cost)) {
            out << "Invalid link entry.\n";
            return;
        }
        auto itU = nameToId.find(uName);
        auto itV = nameToId.find(vName);
        if (itU == nameToId.end() || itV == nameToId.end()) {
            out << "Error: Unknown location in link (" << uName << ", " << vName << ").\n";
            return;
        }
        links.push_back({itU->second, itV->second, cost});
    }

    // Sort candidate links in non-decreasing order
    sort(links.begin(), links.end(), [](const Link& a, const Link& b) {
        return a.cost < b.cost;
    });

    DisjointSet dsu(numLocations);
    vector<Link> selected;
    long long totalCost = 0;

    for (const Link& link : links) {
        if (dsu.unite(link.u, link.v)) {
            selected.push_back(link);
            totalCost += link.cost;
            if (static_cast<int>(selected.size()) == numLocations - 1) {
                break;
            }
        }
    }

    out << "\n";
    if (static_cast<int>(selected.size()) != numLocations - 1) {
        out << "No spanning tree exists.\n";
        out << "The network is disconnected.\n";
        return;
    }

    out << "Selected MST edges:\n";
    for (const Link& link : selected) {
        out << names[link.u] << " - " << names[link.v] << " : " << link.cost << "\n";
    }
    out << "Total installation cost: " << totalCost << "\n";
}
