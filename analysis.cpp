#include "analysis.h"
#include <queue>
#include <vector>
using namespace std;

bool isConnected(Graph &g,int src,int dest){
    vector<bool> vis(g.V,false);
    queue<int> q; q.push(src); vis[src]=true;

    while(!q.empty()){
        int u=q.front(); q.pop();
        if(u==dest) return true;
        for(auto e:g.adj[u]){
            if(!vis[e.to]){
                vis[e.to]=true;
                q.push(e.to);
            }
        }
    }
    return false;
}

void dfs(Graph &g,int u,vector<bool>& vis){
    vis[u]=true;
    for(auto e:g.adj[u])
        if(!vis[e.to])
            dfs(g,e.to,vis);
}

int countComponents(Graph &g){
    vector<bool> vis(g.V,false);
    int count=0;
    for(int i=0;i<g.V;i++){
        if(!vis[i]){
            dfs(g,i,vis);
            count++;
        }
    }
    return count;
}

double reachability(Graph &g,int src){
    vector<bool> vis(g.V,false);
    queue<int> q;
    q.push(src); vis[src]=true;
    int count=1;

    while(!q.empty()){
        int u=q.front(); q.pop();
        for(auto e:g.adj[u]){
            if(!vis[e.to]){
                vis[e.to]=true;
                q.push(e.to);
                count++;
            }
        }
    }
    return (double)count/g.V*100.0;
}