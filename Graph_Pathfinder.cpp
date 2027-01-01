#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class GraphPathfinder {
public:
    void addEdge(const string& u, const string& v, double weight = 1.0, bool bidirectional = true) {
        adj_[u].push_back({v, weight});
        if (adj_.find(v) == adj_.end()) {
            adj_[v] = {};
        }
        if (bidirectional) {
            adj_[v].push_back({u, weight});
            if (adj_.find(u) == adj_.end()) {
                adj_[u] = {};
            }
        }
    }

    vector<string> bfs(const string& start) const {
        vector<string> order;
        if (adj_.find(start) == adj_.end()) return order;

        unordered_map<string, bool> visited;
        queue<string> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            string curr = q.front();
            q.pop();
            order.push_back(curr);

            for (const auto& edge : adj_.at(curr)) {
                if (!visited[edge.first]) {
                    visited[edge.first] = true;
                    q.push(edge.first);
                }
            }
        }
        return order;
    }

    pair<double, vector<string>> dijkstra(const string& start, const string& target) const {
        const double INF = numeric_limits<double>::infinity();
        unordered_map<string, double> dist;
        unordered_map<string, string> parent;

        for (const auto& kv : adj_) {
            dist[kv.first] = INF;
        }
        if (dist.find(start) == dist.end() || dist.find(target) == dist.end()) {
            return {INF, {}};
        }

        using State = pair<double, string>;
        priority_queue<State, vector<State>, greater<State>> pq;

        dist[start] = 0.0;
        pq.push({0.0, start});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;
            if (u == target) break;

            for (const auto& edge : adj_.at(u)) {
                const string& v = edge.first;
                double w = edge.second;
                if (w < 0) {
                    throw runtime_error("Dijkstra does not support negative edge weights");
                }
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[target] == INF) {
            return {INF, {}};
        }

        vector<string> path;
        for (string at = target; !at.empty(); at = parent.count(at) ? parent[at] : "") {
            path.push_back(at);
            if (at == start) break;
        }
        reverse(path.begin(), path.end());
        return {dist[target], path};
    }

private:
    unordered_map<string, vector<pair<string, double>>> adj_;
};

int main() {
    GraphPathfinder g;
    g.addEdge("A", "B", 4);
    g.addEdge("A", "C", 2);
    g.addEdge("C", "B", 1);
    g.addEdge("B", "D", 5);
    g.addEdge("C", "D", 8);
    g.addEdge("D", "E", 2);

    vector<string> bfsOrder = g.bfs("A");
    cout << "BFS from A: ";
    for (size_t i = 0; i < bfsOrder.size(); ++i) {
        cout << bfsOrder[i] << (i + 1 < bfsOrder.size() ? " -> " : "\n");
    }

    try {
        auto [cost, path] = g.dijkstra("A", "E");
        if (path.empty()) {
            cout << "No path from A to E\n";
        } else {
            cout << "Shortest path A -> E (cost " << cost << "): ";
            for (size_t i = 0; i < path.size(); ++i) {
                cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
            }
        }
    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << '\n';
    }

    return 0;
}