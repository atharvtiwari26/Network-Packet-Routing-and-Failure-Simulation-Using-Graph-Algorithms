#include "graph.h"

Graph::Graph() {
    n = 0;
}

void Graph::createGraph(int nodes) {

    n = nodes;

    graph.clear();
    originalGraph.clear();

    graph.resize(n);
    originalGraph.resize(n);
}

bool Graph::addEdge(int u, int v, int w) {

    if (
        u < 0 || u >= n ||
        v < 0 || v >= n
    ) {
        return false;
    }

    if (w <= 0) {
        return false;
    }

    for (Edge e : graph[u]) {

        if (e.to == v) {
            return false;
        }
    }

    graph[u].push_back({v, w});
    graph[v].push_back({u, w});

    originalGraph[u].push_back({v, w});
    originalGraph[v].push_back({u, w});

    return true;
}

void Graph::removeEdge(int u, int v) {

    vector<Edge> temp;

    for (Edge e : graph[u]) {

        if (e.to != v) {
            temp.push_back(e);
        }
    }

    graph[u] = temp;

    temp.clear();

    for (Edge e : graph[v]) {

        if (e.to != u) {
            temp.push_back(e);
        }
    }

    graph[v] = temp;
}