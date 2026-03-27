//
// Created by Milana on 04.03.2026.
//

#include "GraphUnweighted.h"

#include <iostream>
#include <queue>
#include <stack>


GraphUnweighted::GraphUnweighted(int vertices) : numVertices(vertices) {
    adj.resize(numVertices);
}

void GraphUnweighted::addEdge(int u, int v) {
    adj[u].push_back(v);
}

void GraphUnweighted::BFS(int start) const {
    vector visited(numVertices, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS начиная с вершины " << start << ": ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

void GraphUnweighted::DFS(int start) const {
    vector<bool> visited(numVertices, false);
    stack<int> stk;

    stk.push(start);
    visited[start] = true;

    cout << "DFS начиная с вершины " << start << ": ";
    while (!stk.empty()) {
        int u = stk.top();
        stk.pop();
        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                stk.push(v);
            }
        }
    }
    cout << endl;
}
