#ifndef ROUTING_H
#define ROUTING_H
#include "graph.h"
#include <vector>

void dijkstra(Graph &g,int src,vector<int>& dist,vector<int>& parent);
bool bellmanFord(Graph &g,int src,vector<int>& dist,vector<int>& parent,bool &negCycle);

#endif