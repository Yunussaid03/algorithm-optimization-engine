#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

struct Edge {
    string dest;
    int weight;
};

map<string, vector<Edge>> graph;

void addPath() {
    string from, to;
    int distance;
    cout << "Enter source city: ";
    cin >> from;
    cout << "Enter destination city: ";
    cin >> to;
    cout << "Enter distance (km): ";
    cin >> distance;

    graph[from].push_back({to, distance});
    graph[to].push_back({from, distance}); // bidirectional
    cout << "Path added: " << from << " to " << to << " (" << distance << " km)\n";
}

void dijkstra(const string& start, const string& end) {
    map<string, int> dist;
    map<string, string> prev;
    map<string, bool> visited;

    for (auto& node : graph) {
        dist[node.first] = INT_MAX;
        visited[node.first] = false;
    }

    dist[start] = 0;

    for (size_t i = 0; i < graph.size(); ++i) {
        string u;
        int minDist = INT_MAX;

        for (auto& node : dist) {
            if (!visited[node.first] && node.second < minDist) {
                u = node.first;
                minDist = node.second;
            }
        }

        if (u.empty()) break;
        visited[u] = true;

        for (auto& edge : graph[u]) {
            if (!visited[edge.dest]) {
                int newDist = dist[u] + edge.weight;
                if (newDist < dist[edge.dest]) {
                    dist[edge.dest] = newDist;
                    prev[edge.dest] = u;
                }
            }
        }
    }

    if (dist[end] == INT_MAX) {
        cout << "No path from " << start << " to " << end << ".\n";
        return;
    }

    vector<string> path;
    for (string at = end; !at.empty(); at = prev[at]) {
        path.push_back(at);
        if (prev.find(at) == prev.end()) break;
    }
    reverse(path.begin(), path.end());

    cout << "\nShortest Path: ";
    for (const string& city : path) cout << city << " ";
    cout << "\nTotal Distance: " << dist[end] << " km\n";
}

void handleShortestPath() {
    string src, dest;
    cout << "Enter starting city: ";
    cin >> src;
    cout << "Enter destination city: ";
    cin >> dest;
    dijkstra(src, dest);
}

#endif // GRAPH_H

