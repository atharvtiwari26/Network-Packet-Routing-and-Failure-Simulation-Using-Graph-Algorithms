#ifndef GRAPH_H
#define GRAPH_H

#include <vector>

using namespace std;

struct Edge {
    int to;
    int weight;
};

class Graph {

public:

    int n;

    vector<vector<Edge>> graph;
    vector<vector<Edge>> originalGraph;

    Graph();

    void createGraph(int nodes);

    bool addEdge(int u, int v, int w);

    void removeEdge(int u, int v);
};

#endif