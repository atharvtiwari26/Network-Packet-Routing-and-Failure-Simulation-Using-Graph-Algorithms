#include "state.h"

void failNode(Graph &g, int node) {

    if (
        node < 0 ||
        node >= g.n
    ) {
        return;
    }

    for (Edge e : g.graph[node]) {

        int v = e.to;

        vector<Edge> temp;

        for (Edge x : g.graph[v]) {

            if (x.to != node) {
                temp.push_back(x);
            }
        }

        g.graph[v] = temp;
    }

    g.graph[node].clear();
}

void restoreNode(Graph &g, int node) {

    if (
        node < 0 ||
        node >= g.n
    ) {
        return;
    }

    for (Edge e : g.originalGraph[node]) {

        int v = e.to;
        int w = e.weight;

        bool exists = false;

        for (Edge x : g.graph[node]) {

            if (x.to == v) {
                exists = true;
            }
        }

        if (!exists) {

            g.graph[node].push_back({v, w});

            g.graph[v].push_back({node, w});
        }
    }
}