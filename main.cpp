#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#include <iostream>
#include <sstream>
#include <vector>
#include <chrono>
#include <climits>

#include "core/network.h"
#include "core/routing.h"
#include "core/analysis.h"

using namespace std;
using namespace chrono;

Network* net = nullptr;
vector<int> lastDist;

// -------- PATH PRINT --------
void printPath(int d, vector<int>& p) {
    if (d == -1) return;
    printPath(p[d], p);
    cout << d << " ";
}

// -------- HELP MENU --------
void showHelp() {
    cout << "\nAvailable Commands:\n";
    cout << "---------------------------------\n";
    cout << "create N            → Create network with N nodes\n";
    cout << "add u v w           → Add link (u-v with cost w)\n";
    cout << "show                → Display network\n";
    cout << "route s d           → Shortest path from s to d\n";
    cout << "dijkstra s          → Run Dijkstra from source s\n";
    cout << "bellman s           → Run Bellman-Ford\n";
    cout << "fail u v            → Remove link\n";
    cout << "failnode n          → Disable node\n";
    cout << "restore u v w       → Restore link\n";
    cout << "restorenode n       → Restore node\n";
    cout << "update u v w        → Update link cost\n";
    cout << "health              → Network status\n";
    cout << "save file.txt       → Save network\n";
    cout << "load file.txt       → Load network\n";
    cout << "help                → Show commands\n";
    cout << "exit                → Quit\n";
    cout << "---------------------------------\n\n";
}

// -------- MAIN --------
int main() {

    cout << "=====================================\n";
    cout << "   NETWORK SIMULATOR CLI (ADVANCED)\n";
    cout << "=====================================\n";
    cout << "Type 'help' to see all commands.\n\n";

    string line;

    while (true) {
        cout << "net> ";
        getline(cin, line);

        if (line.empty()) continue;

        stringstream ss(line);
        string cmd;
        ss >> cmd;

        // -------- HELP --------
        if (cmd == "help") {
            showHelp();
        }

        // -------- CREATE --------
        else if (cmd == "create") {
            int n;
            if (!(ss >> n)) {
                cout<< RED << "❌ Usage: create <nodes>\n"<< RESET;
                continue;
            }

            if (net) delete net;
            net = new Network(n);

            cout << GREEN << "✅ Network created with " << n << " nodes\n"<< RESET;
        }

        // -------- ADD EDGE --------
        else if (cmd == "add") {
            if (!net) {
                cout << RED << "❌ Create network first\n"<< RESET;
                continue;
            }

            int u, v, w;
            if (!(ss >> u >> v >> w)) {
                cout<< RED << "❌ Usage: add <u> <v> <weight>\n"<< RESET;
                continue;
            }

            net->addLink(u, v, w);
            cout<< GREEN << "✅ Link added: " << u << " ↔ " << v << " (cost " << w << ")\n"<< RESET;
        }

        // -------- SHOW --------
        else if (cmd == "show") {
            if (!net) {
                cout<< RED << "❌ Create network first\n"<< RESET;
                continue;
            }
            net->show();
        }

        // -------- ROUTE --------
        else if (cmd == "route") {
            if (!net) {
                cout<< RED << "❌ Create network first\n"<< RESET;
                continue;
            }

            int s, d;
            if (!(ss >> s >> d)) {
                cout<< RED << "❌ Usage: route <source> <destination>\n"<< RESET;
                continue;
            }

            vector<int> dist, parent;
            dijkstra(net->g, s, dist, parent);

            if (dist[d] == INT_MAX) {
                cout<< RED << "❌ No path found\n"<< RESET;
            } else {
                cout<< GREEN << "✅ Cost: " << dist[d] << "\nPath: "<< RESET;
                printPath(d, parent);
                cout << "\n";
            }
        }

        // -------- DIJKSTRA --------
        else if (cmd == "dijkstra") {
            if (!net) {
                cout<< RED << "❌ Create network first\n"<< RESET;
                continue;
            }

            int s;
            if (!(ss >> s)) {
                cout<< RED << "❌ Usage: dijkstra <source>\n"<< RESET;
                continue;
            }

            vector<int> dist, parent;

            auto t1 = high_resolution_clock::now();
            dijkstra(net->g, s, dist, parent);
            auto t2 = high_resolution_clock::now();

            lastDist = dist;

            cout << "\n--- Distances ---\n";
            for (int i = 0; i < dist.size(); i++) {
                if (dist[i] == INT_MAX)
                    cout << "Node " << i << " : INF\n";
                else
                    cout << "Node " << i << " : " << dist[i] << "\n";
            }

            cout<< YELLOW << "⏱ Time: "
                 << duration<double, milli>(t2 - t1).count()
                 << " ms\n"<< RESET;
        }

        // -------- BELLMAN --------
        else if (cmd == "bellman") {
            if (!net) {
                cout<< RED << "❌ Create network first\n"<< RESET;
                continue;
            }

            int s;
            if (!(ss >> s)) {
                cout<< RED << "❌ Usage: bellman <source>\n"<< RESET;
                continue;
            }

            vector<int> dist, parent;
            bool neg;

            bellmanFord(net->g, s, dist, parent, neg);

            if (neg) {
                cout<< YELLOW << "⚠️ Negative cycle detected\n"<< RESET;
            } else {
                cout << "\n--- Distances ---\n";
                for (int i = 0; i < dist.size(); i++) {
                    if (dist[i] == INT_MAX)
                        cout << "Node " << i << " : INF\n";
                    else
                        cout << "Node " << i << " : " << dist[i] << "\n";
                }
            }
        }

        // -------- FAIL LINK --------
        else if (cmd == "fail") {
            int u, v;
            if (!(ss >> u >> v)) {
                cout<< RED << "❌ Usage: fail <u> <v>\n"<< RESET;
                continue;
            }

            net->failLink(u, v);
            cout<< YELLOW << "⚠️ Link " << u << "-" << v << " removed\n"<< RESET;
        }

        // -------- FAIL NODE --------
        else if (cmd == "failnode") {
            int n;
            if (!(ss >> n)) {
                cout<< RED << "❌ Usage: failnode <node>\n"<< RESET;
                continue;
            }

            net->failNode(n);
            cout<< YELLOW << "⚠️ Node " << n << " disabled\n"<< RESET;
        }

        // -------- RESTORE LINK --------
        else if (cmd == "restore") {
            int u, v, w;
            if (!(ss >> u >> v >> w)) {
                cout<< RED << "❌ Usage: restore <u> <v> <weight>\n"<< RESET;
                continue;
            }

            net->restoreLink(u, v, w);
            cout<< GREEN << "✅ Link restored\n"<< RESET;
        }

        // -------- RESTORE NODE --------
        else if (cmd == "restorenode") {
            int n;
            if (!(ss >> n)) {
                cout<< RED << "❌ Usage: restorenode <node>\n"<< RESET;
                continue;
            }

            net->restoreNode(n);
            cout<< GREEN << "✅ Node restored\n"<< RESET;
        }

        // -------- UPDATE COST --------
        else if (cmd == "update") {
            int u, v, w;
            if (!(ss >> u >> v >> w)) {
                cout<< RED << "❌ Usage: update <u> <v> <weight>\n"<< RESET;
                continue;
            }

            net->updateCost(u, v, w);
            cout<< CYAN << "🔄 Cost updated\n"<< RESET;
        }

        // -------- HEALTH --------
        else if (cmd == "health") {
            cout << "\n--- Network Health ---\n";
            cout << "Components: " << countComponents(net->g) << "\n";
            cout << "Reachability: " << reachability(net->g, 0) << "%\n";
        }

        // -------- SAVE --------
        else if (cmd == "save") {
            string file;
            if (!(ss >> file)) {
                cout<< RED << "❌ Usage: save <filename>\n"<< RESET;
                continue;
            }

            net->save(file);
            cout << "💾 Network saved\n";
        }

        // -------- LOAD --------
        else if (cmd == "load") {
            string file;
            if (!(ss >> file)) {
                cout << "❌ Usage: load <filename>\n";
                continue;
            }

            net->load(file);
            cout << "📂 Network loaded\n";
        }

        // -------- EXIT --------
        else if (cmd == "exit") {
            cout << "👋 Exiting simulator\n";
            break;
        }

        // -------- UNKNOWN --------
        else {
            cout << "❌ Unknown command. Type 'help'\n";
        }
    }

    return 0;
}