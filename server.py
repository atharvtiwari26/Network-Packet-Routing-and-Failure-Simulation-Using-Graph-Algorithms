from flask import Flask, request, jsonify
from flask_cors import CORS
import heapq

app = Flask(__name__)
CORS(app)

# GLOBAL GRAPH
graph = {}
original_graph = {}
n = 0

# CREATE GRAPH
def create_graph(nodes):
    global graph, original_graph, n

    n = nodes

    graph = {}
    original_graph = {}

    for i in range(n):
        graph[i] = []
        original_graph[i] = []

# ADD EDGE
def add_edge(u, v, w):

    # avoid duplicate edges
    for node, weight in graph[u]:
        if node == v:
            return False

    graph[u].append((v, w))
    graph[v].append((u, w))

    original_graph[u].append((v, w))
    original_graph[v].append((u, w))

    return True

# REMOVE EDGE
def remove_edge(u, v):
    graph[u] = [x for x in graph[u] if x[0] != v]
    graph[v] = [x for x in graph[v] if x[0] != u]

# DIJKSTRA
def dijkstra(src, dest):
    dist = [float('inf')] * n
    parent = [-1] * n
    dist[src] = 0

    pq = [(0, src)]

    while pq:
        d, u = heapq.heappop(pq)

        for v, w in graph[u]:
            if v < 0 or v >= n:
                continue
            if dist[v] > d + w:
                dist[v] = d + w
                parent[v] = u
                heapq.heappush(pq, (dist[v], v))

    if dist[dest] == float('inf'):
        return None, None

    path = []
    cur = dest
    while cur != -1:
        path.append(cur)
        cur = parent[cur]

    path.reverse()
    return dist[dest], path


@app.route("/run", methods=["POST"])
def run_command():
    cmd = request.json.get("command")
    parts = cmd.split()

    try:
        if parts[0] == "create":
            nodes = int(parts[1])
            create_graph(nodes)
            return jsonify({"output": f"[OK] Graph created with {nodes} nodes"})

        elif parts[0] == "add":
            u, v, w = map(int, parts[1:])

            if (
                u < 0 or u >= n or
                v < 0 or v >= n
            ):
                return jsonify({"output": "[ERROR] Invalid nodes"})

            if w <= 0:
                return jsonify({"output": "[ERROR] Weight must be positive"})

            added = add_edge(u, v, w)

            if not added:
                return jsonify({"output": "[ERROR] Edge already exists"})

            return jsonify({
                "output": f"[OK] Edge {u} <-> {v} added (cost {w})"
            })

        elif parts[0] == "route":
            s, d = map(int, parts[1:])
            if s < 0 or s >= n or d < 0 or d >= n:
                 return jsonify({"output": "[ERROR] Invalid nodes"})
            cost, path = dijkstra(s, d)

            if cost is None:
                return jsonify({"output": "[ERROR] No path found"})

            return jsonify({
                "output": f"Cost: {cost}\nPath: {' '.join(map(str, path))}"
            })

        elif parts[0] == "fail":
            u, v = map(int, parts[1:])
            remove_edge(u, v)
            return jsonify({"output": f"[OK] Edge {u} <-> {v} removed"})

        elif parts[0] == "failnode":
            node = int(parts[1])

            if node not in graph:
                return jsonify({"output": "[ERROR] Invalid node"})

            # remove all edges connected to this node
            for v, _ in list(graph[node]):
                graph[v] = [x for x in graph[v] if x[0] != node]

            graph[node] = []

            return jsonify({"output": f"[OK] Node {node} failed"})
        elif parts[0] == "restorenode":
            node = int(parts[1])

            if node < 0 or node >= n:
                return jsonify({"output": "[ERROR] Invalid node"})

            # restore all original edges
            for v, w in original_graph[node]:

                # restore node -> v
                if (v, w) not in graph[node]:
                    graph[node].append((v, w))

                # restore v -> node
                if (node, w) not in graph[v]:
                    graph[v].append((node, w))

            return jsonify({"output": f"[OK] Node {node} restored"})
        else:
            return jsonify({"output": "[ERROR] Unknown command"})

    except:
        return jsonify({"output": "[ERROR] Invalid input"})


if __name__ == "__main__":
    app.run(debug=True)