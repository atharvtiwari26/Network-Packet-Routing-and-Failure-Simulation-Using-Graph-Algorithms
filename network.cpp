// network.cpp
#include "network.h"
#include <fstream>
#include <iostream>
using namespace std;

Network::Network(int n):g(n){
    nodeActive.assign(n,true);
}

void Network::addLink(int u,int v,int w){ g.addEdge(u,v,w); }
void Network::failLink(int u,int v){ g.removeEdge(u,v); }
void Network::restoreLink(int u,int v,int w){ g.addEdge(u,v,w); }

void Network::failNode(int n){ nodeActive[n]=false; }
void Network::restoreNode(int n){ nodeActive[n]=true; }

void Network::updateCost(int u,int v,int w){
    g.removeEdge(u,v);
    g.addEdge(u,v,w);
}

void Network::save(string file){
    ofstream f(file);
    f<<g.V<<"\n";
    for(int i=0;i<g.V;i++)
        for(auto e:g.adj[i])
            f<<i<<" "<<e.to<<" "<<e.weight<<"\n";
}

void Network::load(string file){
    ifstream f(file);
    int n; f>>n;
    g=Graph(n);
    int u,v,w;
    while(f>>u>>v>>w)
        g.addEdge(u,v,w);
}

void Network::show(){ g.printGraph(); }