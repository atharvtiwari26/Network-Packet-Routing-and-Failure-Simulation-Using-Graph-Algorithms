#include "routing.h"
#include <queue>
#include <climits>
using namespace std;

void dijkstra(Graph &g,int src,vector<int>& dist,vector<int>& parent){
    dist.assign(g.V,INT_MAX);
    parent.assign(g.V,-1);

    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    dist[src]=0;
    pq.push({0,src});

    while(!pq.empty()){
        int u=pq.top().second; pq.pop();
        for(auto &e:g.adj[u]){
            int v=e.to,w=e.weight;
            if(dist[u]!=INT_MAX && dist[u]+w<dist[v]){
                dist[v]=dist[u]+w;
                parent[v]=u;
                pq.push({dist[v],v});
            }
        }
    }
}

bool bellmanFord(Graph &g,int src,vector<int>& dist,vector<int>& parent,bool &negCycle){
    dist.assign(g.V,INT_MAX);
    parent.assign(g.V,-1);
    dist[src]=0;

    for(int i=0;i<g.V-1;i++){
        for(int u=0;u<g.V;u++){
            for(auto &e:g.adj[u]){
                int v=e.to,w=e.weight;
                if(dist[u]!=INT_MAX && dist[u]+w<dist[v]){
                    dist[v]=dist[u]+w;
                    parent[v]=u;
                }
            }
        }
    }

    negCycle=false;
    for(int u=0;u<g.V;u++){
        for(auto &e:g.adj[u]){
            if(dist[u]!=INT_MAX && dist[u]+e.weight<dist[e.to]){
                negCycle=true;
                return false;
            }
        }
    }
    return true;
}