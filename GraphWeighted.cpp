#include "GraphWeighted.h"

#include <algorithm>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>

namespace {
class DSU {
public:
    explicit DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int v) {
        if (parent[v] == v) {
            return v;
        }
        return parent[v] = find(parent[v]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }
        if (rank[a] < rank[b]) {
            swap(a, b);
        }
        parent[b] = a;
        if (rank[a] == rank[b]) {
            ++rank[a];
        }
        return true;
    }

private:
    vector<int> parent;
    vector<int> rank;
};
} // namespace

GraphWeighted::GraphWeighted(int vertices, bool isDirected)
    : numVertices(vertices), directed(isDirected), adj(vertices) {
    if (vertices <= 0) {
        throw invalid_argument("Number of vertices must be positive");
    }
}

int GraphWeighted::vertices() const {
    return numVertices;
}

bool GraphWeighted::isDirected() const {
    return directed;
}

void GraphWeighted::validateVertex(int v) const {
    if (v < 0 || v >= numVertices) {
        throw out_of_range("Vertex index is out of range");
    }
}

void GraphWeighted::addEdge(int u, int v, double w) {
    addEdge(u, v, w, directed);
}

void GraphWeighted::addEdge(int u, int v, double w, bool edgeDirected) {
    validateVertex(u);
    validateVertex(v);

    const bool isDirectedEdge = edgeDirected;
    adj[u].push_back({v, w});
    if (!isDirectedEdge) {
        adj[v].push_back({u, w});
    }
    edges.push_back({u, v, w, isDirectedEdge});
}

const vector<vector<Edge>>& GraphWeighted::adjacency() const {
    return adj;
}

void GraphWeighted::dijkstra(int src, vector<double>& dist, vector<int>& prev) const {
    validateVertex(src);

    dist.assign(numVertices, numeric_limits<double>::infinity());
    prev.assign(numVertices, -1);
    dist[src] = 0.0;

    using Pair = pair<double, int>;
    priority_queue<Pair, vector<Pair>, greater<>> pq;
    pq.push({0.0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) {
            continue;
        }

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

bool GraphWeighted::bellmanFord(int src, vector<double>& dist, vector<int>& prev) const {
    validateVertex(src);

    dist.assign(numVertices, numeric_limits<double>::infinity());
    prev.assign(numVertices, -1);
    dist[src] = 0.0;

    for (int it = 0; it < numVertices - 1; ++it) {
        bool changed = false;
        for (const RawEdge& e : edges) {
            if (dist[e.from] == numeric_limits<double>::infinity()) {
                continue;
            }

            if (dist[e.from] + e.weight < dist[e.to]) {
                dist[e.to] = dist[e.from] + e.weight;
                prev[e.to] = e.from;
                changed = true;
            }

            if (!e.directed && dist[e.to] != numeric_limits<double>::infinity() && dist[e.to] + e.weight < dist[e.from]) {
                dist[e.from] = dist[e.to] + e.weight;
                prev[e.from] = e.to;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }

    for (const RawEdge& e : edges) {
        if (dist[e.from] == numeric_limits<double>::infinity()) {
            continue;
        }
        if (dist[e.from] + e.weight < dist[e.to]) {
            return false;
        }
        if (!e.directed && dist[e.to] != numeric_limits<double>::infinity() && dist[e.to] + e.weight < dist[e.from]) {
            return false;
        }
    }

    return true;
}

vector<vector<double>> GraphWeighted::floydWarshall() const {
    const double INF = numeric_limits<double>::infinity();
    vector<vector<double>> dist(numVertices, vector<double>(numVertices, INF));
    for (int i = 0; i < numVertices; ++i) {
        dist[i][i] = 0.0;
    }
    for (int u = 0; u < numVertices; ++u) {
        for (const Edge& e : adj[u]) {
            dist[u][e.to] = min(dist[u][e.to], e.weight);
        }
    }

    for (int k = 0; k < numVertices; ++k) {
        for (int i = 0; i < numVertices; ++i) {
            if (dist[i][k] == INF) {
                continue;
            }
            for (int j = 0; j < numVertices; ++j) {
                if (dist[k][j] == INF) {
                    continue;
                }
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    return dist;
}

pair<double, vector<pair<int, int>>> GraphWeighted::primMST(int start) const {
    if (directed) {
        throw logic_error("Prim MST is available only for undirected graphs");
    }
    validateVertex(start);

    vector<double> key(numVertices, numeric_limits<double>::infinity());
    vector<int> parent(numVertices, -1);
    vector<bool> inMST(numVertices, false);

    using Pair = pair<double, int>;
    priority_queue<Pair, vector<Pair>, greater<>> pq;
    key[start] = 0.0;
    pq.push({0.0, start});

    while (!pq.empty()) {
        auto [weight, u] = pq.top();
        pq.pop();
        if (inMST[u]) {
            continue;
        }
        inMST[u] = true;

        for (const Edge& e : adj[u]) {
            int v = e.to;
            if (!inMST[v] && e.weight < key[v]) {
                key[v] = e.weight;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }

    double totalWeight = 0.0;
    vector<pair<int, int>> mstEdges;
    for (int v = 0; v < numVertices; ++v) {
        if (v == start) {
            continue;
        }
        if (parent[v] == -1) {
            return {numeric_limits<double>::infinity(), {}};
        }
        totalWeight += key[v];
        mstEdges.push_back({parent[v], v});
    }
    return {totalWeight, mstEdges};
}

pair<double, vector<pair<int, int>>> GraphWeighted::kruskalMST(optional<int> bannedEdgeIndex) const {
    if (directed) {
        throw logic_error("Kruskal MST is available only for undirected graphs");
    }

    vector<int> idx(edges.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return edges[a].weight < edges[b].weight;
    });

    DSU dsu(numVertices);
    double totalWeight = 0.0;
    vector<pair<int, int>> mstEdges;

    for (int id : idx) {
        if (bannedEdgeIndex.has_value() && *bannedEdgeIndex == id) {
            continue;
        }
        const RawEdge& e = edges[id];
        if (e.directed) {
            continue;
        }
        if (dsu.unite(e.from, e.to)) {
            totalWeight += e.weight;
            mstEdges.push_back({e.from, e.to});
            if (static_cast<int>(mstEdges.size()) == numVertices - 1) {
                break;
            }
        }
    }

    if (static_cast<int>(mstEdges.size()) != numVertices - 1) {
        return {numeric_limits<double>::infinity(), {}};
    }
    return {totalWeight, mstEdges};
}

pair<double, double> GraphWeighted::mstAndSecondBestWeight() const {
    auto [bestWeight, mstEdges] = kruskalMST();
    if (mstEdges.empty()) {
        return {numeric_limits<double>::infinity(), numeric_limits<double>::infinity()};
    }

    double secondBest = numeric_limits<double>::infinity();

    for (size_t i = 0; i < edges.size(); ++i) {
        const RawEdge& e = edges[i];
        bool isInMst = false;
        for (const auto& [u, v] : mstEdges) {
            if ((u == e.from && v == e.to) || (u == e.to && v == e.from)) {
                isInMst = true;
                break;
            }
        }
        if (!isInMst) {
            continue;
        }

        auto [candidate, _] = kruskalMST(static_cast<int>(i));
        if (candidate > bestWeight && candidate < secondBest) {
            secondBest = candidate;
        }
    }

    return {bestWeight, secondBest};
}

vector<int> GraphWeighted::buildPath(int src, int dst, const vector<int>& parent) {
    if (src == dst) {
        return {src};
    }
    vector<int> path;
    for (int cur = dst; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
        if (cur == src) {
            reverse(path.begin(), path.end());
            return path;
        }
    }
    return {};
}

vector<int> GraphWeighted::shortestPath(int src, int dst) const {
    validateVertex(src);
    validateVertex(dst);
    vector<double> dist;
    vector<int> parent;
    dijkstra(src, dist, parent);
    if (dist[dst] == numeric_limits<double>::infinity()) {
        return {};
    }
    return buildPath(src, dst, parent);
}
