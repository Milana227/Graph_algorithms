#include <iostream>
#include <limits>
#include <vector>

#include "GraphUnweighted.h"
#include "GraphWeighted.h"

using namespace std;

int main() {
    GraphUnweighted unweighted(6, false);
    unweighted.addEdge(0, 1);
    unweighted.addEdge(1, 2);
    unweighted.addEdge(2, 0);
    unweighted.addEdge(2, 3);
    unweighted.addEdge(3, 4);
    unweighted.addEdge(4, 5);
    unweighted.addEdge(5, 3);

    auto bfs = unweighted.bfsOrder(0);
    cout << "BFS order: ";
    for (int v : bfs) {
        cout << v << ' ';
    }
    cout << '\n';

    cout << "Connected components: " << unweighted.connectedComponentsCount() << '\n';
    cout << "Has undirected cycle: " << (unweighted.hasUndirectedCycle() ? "YES" : "NO") << '\n';

    auto bridgeList = unweighted.bridges();
    cout << "Bridges: ";
    if (bridgeList.empty()) {
        cout << "none";
    } else {
        for (const auto& [u, v] : bridgeList) {
            cout << '(' << u << ',' << v << ") ";
        }
    }
    cout << '\n';

    GraphWeighted weighted(5, false);
    weighted.addEdge(0, 1, 2);
    weighted.addEdge(0, 2, 8);
    weighted.addEdge(1, 2, 3);
    weighted.addEdge(1, 3, 5);
    weighted.addEdge(2, 3, 1);
    weighted.addEdge(3, 4, 4);
    weighted.addEdge(2, 4, 10);

    vector<double> dist;
    vector<int> parent;
    weighted.dijkstra(0, dist, parent);
    cout << "Dijkstra distance 0->4: " << dist[4] << '\n';

    auto [mstWeight, secondMstWeight] = weighted.mstAndSecondBestWeight();
    cout << "MST weight: " << mstWeight << '\n';
    cout << "Second MST weight: ";
    if (secondMstWeight == numeric_limits<double>::infinity()) {
        cout << "not found";
    } else {
        cout << secondMstWeight;
    }
    cout << '\n';

    vector<int> path = weighted.shortestPath(0, 4);
    cout << "Shortest path 0->4: ";
    for (int v : path) {
        cout << v << ' ';
    }
    cout << '\n';

    GraphUnweighted dag(6, true);
    dag.addEdge(5, 2);
    dag.addEdge(5, 0);
    dag.addEdge(4, 0);
    dag.addEdge(4, 1);
    dag.addEdge(2, 3);
    dag.addEdge(3, 1);

    auto [isDag, topo] = dag.topologicalSort();
    cout << "Topological sort exists: " << (isDag ? "YES" : "NO") << '\n';
    if (isDag) {
        cout << "Topological order: ";
        for (int v : topo) {
            cout << v << ' ';
        }
        cout << '\n';
    }

    return 0;
}
