//
// Created by Milana on 04.03.2026.
//

#ifndef GRAPH_ALGORITHMS_WEIGHTED_GRAPH_H
#define GRAPH_ALGORITHMS_WEIGHTED_GRAPH_H
#include <vector>

struct Edge {
    int to;
    double weight;
};

using namespace std;

class GraphWeighted {
private:
    int numVertices;
    vector<vector<Edge>> adj;

public:
    GraphWeighted(int vertices);
    void addEdge(int u, int v, double w, bool directed = true);
    void dijkstra(int src, vector<double>& dist, vector<int>& prev) const;
};


#endif