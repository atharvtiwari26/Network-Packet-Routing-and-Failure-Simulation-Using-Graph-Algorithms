#include <iostream>
#include <sstream>

#include "graph.h"
#include "routing.h"
#include "state.h"
#include "utils.h"
using namespace std;

int main() {

    Graph g;

    string line;

    while (getline(cin, line)) {

        vector<string> parts = tokenize(line);

if (parts.size() == 0) {
    continue;
}

string cmd = parts[0];

        if (cmd == "create") {

            int nodes;

            ss >> nodes;

            g.createGraph(nodes);

            cout << "[OK] Graph created with "
                 << nodes
                 << " nodes\n";
        }

        else if (cmd == "add") {

            int u, v, w;

            ss >> u >> v >> w;

            bool ok = g.addEdge(u, v, w);

            if (!ok) {

                cout << "[ERROR] Invalid edge or duplicate\n";
            }

            else {

                cout << "[OK] Edge "
                     << u
                     << " <-> "
                     << v
                     << " added (cost "
                     << w
                     << ")\n";
            }
        }

        else if (cmd == "route") {

            int s, d;

            ss >> s >> d;

            int cost;

            vector<int> path;

            bool found = dijkstra(
                g,
                s,
                d,
                cost,
                path
            );

            if (!found) {

                cout << "[ERROR] No path found\n";
            }

            else {

                cout << "Cost: "
                     << cost
                     << "\nPath: ";

                for (int x : path) {

                    cout << x << " ";
                }

                cout << "\n";
            }
        }

        else if (cmd == "fail") {

            int u, v;

            ss >> u >> v;

            g.removeEdge(u, v);

            cout << "[OK] Edge removed\n";
        }

        else if (cmd == "failnode") {

            int node;

            ss >> node;

            failNode(g, node);

            cout << "[OK] Node failed\n";
        }

        else if (cmd == "restorenode") {

            int node;

            ss >> node;

            restoreNode(g, node);

            cout << "[OK] Node restored\n";
        }

        else {

            cout << "[ERROR] Unknown command\n";
        }
    }

    return 0;
}