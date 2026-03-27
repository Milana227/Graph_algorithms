//
// Created by Milana on 04.03.2026.
//

#ifndef GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H
#define GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H
#include <vector>

using namespace std;

class GraphUnweighted {
private:
    int numVertices;
    vector<vector<int>> adj;

public:
    GraphUnweighted(int vertices);
    void addEdge(int u, int v);
    void BFS(int start) const;
    void DFS(int start) const;
};


#endif //GRAPH_ALGORITHMS_UNWEIGHTED_GRAPH_H