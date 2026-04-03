#include "graph.h"
#include <iostream>
using namespace std;

Graph::Graph(int V){
    this->V=V;
    adj.resize(V);
}

void Graph::addEdge(int u,int v,int w){
    adj[u].push_back({v,w});
    adj[v].push_back({u,w});
}

void Graph::removeEdge(int u,int v){
    for(auto it=adj[u].begin();it!=adj[u].end();){
        if(it->to==v) it=adj[u].erase(it);
        else ++it;
    }
    for(auto it=adj[v].begin();it!=adj[v].end();){
        if(it->to==u) it=adj[v].erase(it);
        else ++it;
    }
}

void Graph::printGraph(){
    for(int i=0;i<V;i++){
        cout<<"Node "<<i<<": ";
        for(auto e:adj[i])
            cout<<"("<<e.to<<","<<e.weight<<") ";
        cout<<"\n";
    }
}