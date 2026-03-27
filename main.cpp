#include <iostream>

#include "GraphWeighted.h"

using namespace std;

int main() {

    GraphWeighted g(5);
    g.addEdge(0, 1, 4.0, true);
    g.addEdge(0, 2, 1.0, true);
    g.addEdge(2, 1, 2.0, true);
    g.addEdge(1, 3, 1.0, true);
    g.addEdge(2, 3, 5.0, true);
    g.addEdge(3, 4, 3.0, true);

    vector<double> dist;
    vector<int> prev;
    int source = 0;

    g.dijkstra(source, dist, prev);

    cout << "Кратчайшие расстояния от вершины " << source << ":\n";
    for (int i = 0; i < dist.size(); ++i) {
        cout << "до " << i << " = " << dist[i];
        if (prev[i] != -1)
            cout << "( " << prev[i] << ")";
        cout << endl;
    }


    return 0;
}
