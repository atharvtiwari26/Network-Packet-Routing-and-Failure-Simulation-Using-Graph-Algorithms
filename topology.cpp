#include "topology.h"

#include <cstdlib>

void generateRandomTopology(
    Graph &g,
    int extraEdges
) {

    // backbone connectivity
    for (int i = 0; i < g.n - 1; i++) {

        int w = rand() % 20 + 1;

        g.addEdge(i, i + 1, w);
    }

    // random extra edges
    for (int i = 0; i < extraEdges; i++) {

        int u = rand() % g.n;
        int v = rand() % g.n;

        if (u == v) {
            continue;
        }

        int w = rand() % 20 + 1;

        g.addEdge(u, v, w);
    }
}