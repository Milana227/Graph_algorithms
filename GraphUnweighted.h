//
// Created by Milana on 04.03.2026.
//

#ifndef GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H
#define GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H
#include <utility>
#include <vector>

using namespace std;

class GraphUnweighted {
private:
    int numVertices;
    bool directed;
    vector<vector<int>> adj;
    void validateVertex(int v) const;
    void dfsOrderImpl(int v, vector<bool>& visited, vector<int>& order) const;
    void dfsTopo(int v, vector<int>& state, vector<int>& order, bool& hasCycle) const;
    bool hasCycleUndirectedDfs(int v, int parent, vector<bool>& visited) const;
    void bridgeDfs(int v, int parent, int& timer, vector<int>& tin, vector<int>& low, vector<pair<int, int>>& out) const;
    void componentDfsSkipBridges(int v, int color, const vector<pair<int, int>>& bridges, vector<int>& componentColor, vector<bool>& visited) const;

public:
    explicit GraphUnweighted(int vertices, bool isDirected = true);
    int vertices() const;
    bool isDirected() const;
    void addEdge(int u, int v);
    const vector<vector<int>>& adjacency() const;

    vector<int> bfsOrder(int start) const;
    vector<int> dfsOrder(int start) const;
    vector<int> shortestPathLengths(int start) const;

    bool hasPath(int start, int finish) const;
    int connectedComponentsCount() const;
    bool hasUndirectedCycle() const;

    pair<bool, vector<int>> topologicalSort() const;
    vector<pair<int, int>> bridges() const;
    vector<int> twoEdgeConnectedComponents() const;
    pair<bool, vector<int>> eulerianCycle(int start = 0) const;
};


#endif //GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H
