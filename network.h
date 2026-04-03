// network.h
#ifndef NETWORK_H
#define NETWORK_H
#include "graph.h"
#include <vector>
#include <string>

class Network{
public:
    Graph g;
    std::vector<bool> nodeActive;

    Network(int n);

    void addLink(int u,int v,int w);
    void failLink(int u,int v);
    void restoreLink(int u,int v,int w);
    void failNode(int n);
    void restoreNode(int n);
    void updateCost(int u,int v,int w);

    void save(std::string file);
    void load(std::string file);

    void show();
};
#endif