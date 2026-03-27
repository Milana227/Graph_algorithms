//
// Created by Milana on 04.03.2026.
//

#include "GraphWeighted.h"
#include <limits>
#include <queue>

using namespace std;

GraphWeighted::GraphWeighted(int vertices) : numVertices(vertices) {
    adj.resize(numVertices);
}

void GraphWeighted::addEdge(int u, int v, double w, bool directed) {
    adj[u].push_back({v, w});
    if (!directed) {
        adj[v].push_back({u, w});
    }
}

void GraphWeighted::dijkstra(int src, vector<double>& dist, vector<int>& prev) const {
    dist.assign(numVertices, numeric_limits<double>::max());
    prev.assign(numVertices, -1);
    dist[src] = 0.0;

    using Pair = pair<double, int>;
    priority_queue<Pair, vector<Pair>, greater<Pair>> pq;
    pq.push({0.0, src});

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (const Edge& e : adj[u]) {
            int v = e.to;
            double w = e.weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
}

