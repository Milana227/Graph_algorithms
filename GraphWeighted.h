//
// Created by Milana on 04.03.2026.
//

#ifndef GRAPH_ALGORITHMS_WEIGHTED_GRAPH_H
#define GRAPH_ALGORITHMS_WEIGHTED_GRAPH_H
#include <optional>
#include <tuple>
#include <vector>

struct Edge {
    int to;
    double weight;
};

using namespace std;

class GraphWeighted {
private:
    struct RawEdge {
        int from;
        int to;
        double weight;
        bool directed;
    };

    int numVertices;
    bool directed;
    vector<vector<Edge>> adj;
    vector<RawEdge> edges;
    void validateVertex(int v) const;
    static vector<int> buildPath(int src, int dst, const vector<int>& parent);

public:
    explicit GraphWeighted(int vertices, bool isDirected = true);
    int vertices() const;
    bool isDirected() const;
    void addEdge(int u, int v, double w);
    void addEdge(int u, int v, double w, bool directed);
    const vector<vector<Edge>>& adjacency() const;

    void dijkstra(int src, vector<double>& dist, vector<int>& prev) const;
    bool bellmanFord(int src, vector<double>& dist, vector<int>& prev) const;
    vector<vector<double>> floydWarshall() const;

    pair<double, vector<pair<int, int>>> primMST(int start = 0) const;
    pair<double, vector<pair<int, int>>> kruskalMST(optional<int> bannedEdgeIndex = nullopt) const;
    pair<double, double> mstAndSecondBestWeight() const;

    vector<int> shortestPath(int src, int dst) const;
};


#endif
