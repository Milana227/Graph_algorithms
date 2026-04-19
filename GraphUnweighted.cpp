#include "GraphUnweighted.h"

#include <algorithm>
#include <queue>
#include <set>
#include <stack>
#include <stdexcept>

GraphUnweighted::GraphUnweighted(int vertices, bool isDirected)
    : numVertices(vertices), directed(isDirected), adj(vertices) {
    if (vertices <= 0) {
        throw invalid_argument("Number of vertices must be positive");
    }
}

int GraphUnweighted::vertices() const {
    return numVertices;
}

bool GraphUnweighted::isDirected() const {
    return directed;
}

void GraphUnweighted::validateVertex(int v) const {
    if (v < 0 || v >= numVertices) {
        throw out_of_range("Vertex index is out of range");
    }
}

void GraphUnweighted::addEdge(int u, int v) {
    validateVertex(u);
    validateVertex(v);

    adj[u].push_back(v);
    if (!directed) {
        adj[v].push_back(u);
    }
}

const vector<vector<int>>& GraphUnweighted::adjacency() const {
    return adj;
}

vector<int> GraphUnweighted::bfsOrder(int start) const {
    validateVertex(start);

    vector<int> order;
    vector<bool> visited(numVertices, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    return order;
}

void GraphUnweighted::dfsOrderImpl(int v, vector<bool>& visited, vector<int>& order) const {
    visited[v] = true;
    order.push_back(v);
    for (int to : adj[v]) {
        if (!visited[to]) {
            dfsOrderImpl(to, visited, order);
        }
    }
}

vector<int> GraphUnweighted::dfsOrder(int start) const {
    validateVertex(start);

    vector<bool> visited(numVertices, false);
    vector<int> order;
    dfsOrderImpl(start, visited, order);
    return order;
}

vector<int> GraphUnweighted::shortestPathLengths(int start) const {
    validateVertex(start);

    vector<int> dist(numVertices, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

bool GraphUnweighted::hasPath(int start, int finish) const {
    validateVertex(start);
    validateVertex(finish);
    vector<int> dist = shortestPathLengths(start);
    return dist[finish] != -1;
}

int GraphUnweighted::connectedComponentsCount() const {
    vector<vector<int>> undirectedAdj = adj;
    if (directed) {
        undirectedAdj.assign(numVertices, {});
        for (int u = 0; u < numVertices; ++u) {
            for (int v : adj[u]) {
                undirectedAdj[u].push_back(v);
                undirectedAdj[v].push_back(u);
            }
        }
    }

    int count = 0;
    vector<bool> visited(numVertices, false);
    stack<int> st;
    for (int i = 0; i < numVertices; ++i) {
        if (visited[i]) {
            continue;
        }
        ++count;
        st.push(i);
        visited[i] = true;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            for (int v : undirectedAdj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push(v);
                }
            }
        }
    }
    return count;
}

bool GraphUnweighted::hasCycleUndirectedDfs(int v, int parent, vector<bool>& visited) const {
    visited[v] = true;
    for (int to : adj[v]) {
        if (!visited[to]) {
            if (hasCycleUndirectedDfs(to, v, visited)) {
                return true;
            }
        } else if (to != parent) {
            return true;
        }
    }
    return false;
}

bool GraphUnweighted::hasUndirectedCycle() const {
    if (directed) {
        return false;
    }
    vector<bool> visited(numVertices, false);
    for (int v = 0; v < numVertices; ++v) {
        if (!visited[v] && hasCycleUndirectedDfs(v, -1, visited)) {
            return true;
        }
    }
    return false;
}

void GraphUnweighted::dfsTopo(int v, vector<int>& state, vector<int>& order, bool& hasCycle) const {
    state[v] = 1;
    for (int to : adj[v]) {
        if (state[to] == 0) {
            dfsTopo(to, state, order, hasCycle);
        } else if (state[to] == 1) {
            hasCycle = true;
        }
    }
    state[v] = 2;
    order.push_back(v);
}

pair<bool, vector<int>> GraphUnweighted::topologicalSort() const {
    vector<int> order;
    vector<int> state(numVertices, 0);
    bool hasCycle = false;
    for (int v = 0; v < numVertices; ++v) {
        if (state[v] == 0) {
            dfsTopo(v, state, order, hasCycle);
        }
    }
    reverse(order.begin(), order.end());
    return {!hasCycle, order};
}

void GraphUnweighted::bridgeDfs(int v, int parent, int& timer, vector<int>& tin, vector<int>& low, vector<pair<int, int>>& out) const {
    tin[v] = low[v] = timer++;
    for (int to : adj[v]) {
        if (to == parent) {
            continue;
        }
        if (tin[to] != -1) {
            low[v] = min(low[v], tin[to]);
        } else {
            bridgeDfs(to, v, timer, tin, low, out);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]) {
                out.push_back({min(v, to), max(v, to)});
            }
        }
    }
}

vector<pair<int, int>> GraphUnweighted::bridges() const {
    if (directed) {
        return {};
    }

    vector<int> tin(numVertices, -1), low(numVertices, -1);
    vector<pair<int, int>> out;
    int timer = 0;
    for (int i = 0; i < numVertices; ++i) {
        if (tin[i] == -1) {
            bridgeDfs(i, -1, timer, tin, low, out);
        }
    }
    sort(out.begin(), out.end());
    out.erase(unique(out.begin(), out.end()), out.end());
    return out;
}

void GraphUnweighted::componentDfsSkipBridges(int v, int color, const vector<pair<int, int>>& bridges, vector<int>& componentColor, vector<bool>& visited) const {
    visited[v] = true;
    componentColor[v] = color;
    for (int to : adj[v]) {
        pair<int, int> e = {min(v, to), max(v, to)};
        if (binary_search(bridges.begin(), bridges.end(), e)) {
            continue;
        }
        if (!visited[to]) {
            componentDfsSkipBridges(to, color, bridges, componentColor, visited);
        }
    }
}

vector<int> GraphUnweighted::twoEdgeConnectedComponents() const {
    vector<int> componentColor(numVertices, -1);
    if (directed) {
        return componentColor;
    }

    vector<pair<int, int>> bridgeList = bridges();
    vector<bool> visited(numVertices, false);
    int color = 0;
    for (int i = 0; i < numVertices; ++i) {
        if (!visited[i]) {
            componentDfsSkipBridges(i, color++, bridgeList, componentColor, visited);
        }
    }
    return componentColor;
}

pair<bool, vector<int>> GraphUnweighted::eulerianCycle(int start) const {
    validateVertex(start);
    if (directed) {
        return {false, {}};
    }

    vector<int> degree(numVertices, 0);
    int firstNonIsolated = -1;
    for (int v = 0; v < numVertices; ++v) {
        degree[v] = static_cast<int>(adj[v].size());
        if (degree[v] > 0 && firstNonIsolated == -1) {
            firstNonIsolated = v;
        }
        if (degree[v] % 2 != 0) {
            return {false, {}};
        }
    }

    if (firstNonIsolated == -1) {
        return {true, {start}};
    }

    vector<bool> visited(numVertices, false);
    stack<int> st;
    st.push(firstNonIsolated);
    visited[firstNonIsolated] = true;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                st.push(v);
            }
        }
    }
    for (int v = 0; v < numVertices; ++v) {
        if (degree[v] > 0 && !visited[v]) {
            return {false, {}};
        }
    }

    vector<multiset<int>> g(numVertices);
    for (int u = 0; u < numVertices; ++u) {
        for (int v : adj[u]) {
            g[u].insert(v);
        }
    }

    vector<int> cycle;
    stack<int> path;
    path.push(firstNonIsolated);
    while (!path.empty()) {
        int u = path.top();
        if (!g[u].empty()) {
            int v = *g[u].begin();
            g[u].erase(g[u].find(v));
            auto it = g[v].find(u);
            if (it == g[v].end()) {
                return {false, {}};
            }
            g[v].erase(it);
            path.push(v);
        } else {
            cycle.push_back(u);
            path.pop();
        }
    }

    reverse(cycle.begin(), cycle.end());
    return {true, cycle};
}
