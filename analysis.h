#ifndef ANALYSIS_H
#define ANALYSIS_H
#include "graph.h"

bool isConnected(Graph &g,int src,int dest);
int countComponents(Graph &g);
double reachability(Graph &g,int src);

#endif