#include "validation.h"

bool validNode(Graph &g, int node) {

    return (
        node >= 0 &&
        node < g.n
    );
}

bool validWeight(int w) {

    return w > 0;
} 