#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <climits>

using namespace std;

void dijkstra(char start, char end, unordered_map<char, vector<pair<char, int>>>& graph) {
    unordered_map<char, int> dist;
    unordered_map<char, char> pred;
    unordered_set<char> visited;

    // Initialize distances to infinity
    for (auto& node : graph) {
        dist[node.first] = INT_MAX;
    }
    dist[start] = 0;

    // Priority queue to get the next node with the smallest distance
    priority_queue<pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        int current_dist = pq.top().first;
        char current_node = pq.top().second;
        pq.pop();

        if (visited.count(current_node)) {
            continue;
        }
        visited.insert(current_node);

        // Explore neighbors
        for (auto& neighbor : graph[current_node]) {
            char next_node = neighbor.first;
            int weight = neighbor.second;

            if (!visited.count(next_node)) {
                int new_dist = current_dist + weight;
                if (new_dist < dist[next_node]) {
                    dist[next_node] = new_dist;
                    pred[next_node] = current_node;
                    pq.push({new_dist, next_node});
                }
            }
        }
    }

    // Check if end node is unreachable
    if (dist[end] == INT_MAX) {
        cout << "No path exists from " << start << " to " << end << endl;
        return;
    }

    // Reconstruct the path
    vector<char> path;
    char current = end;
    while (current != start) {
        path.push_back(current);
        if (pred.find(current) == pred.end()) {
            cout << "No path exists from " << start << " to " << end << endl;
            return;
        }
        current = pred[current];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());

    // Output the result
    cout << "Cost: " << dist[end] << ", Path: ";
    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i];
        if (i != path.size() - 1) {
            cout << " -> ";
        }
    }
    cout << endl;
}

int main() {
    // Hardcoded graph with 11 nodes (A-K)
    unordered_map<char, vector<pair<char, int>>> graph = {
        {'A', {{'B', 2}, {'D', 1}}},
        {'B', {{'C', 3}, {'E', 5}}},
        {'C', {{'F', 4}}},
        {'D', {{'E', 2}, {'G', 7}}},
        {'E', {{'F', 1}, {'H', 3}}},
        {'F', {{'I', 6}}},
        {'G', {{'H', 2}, {'J', 4}}},
        {'H', {{'I', 5}, {'K', 5}}},
        {'I', {{'K', 3}}},
        {'J', {{'K', 2}}},
        {'K', {}}
    };

    char start, end;
    cout << "Enter start node (A-K): ";
    cin >> start;
    cout << "Enter end node (A-K): ";
    cin >> end;

    // Check if nodes exist in the graph
    if (graph.find(start) == graph.end() || graph.find(end) == graph.end()) {
        cout << "Invalid node entered." << endl;
        return 1;
    }

    dijkstra(start, end, graph);

    return 0;
}