#pragma once
#include "Station.h"
#include <vector>
#include <map>
#include <limits>

struct Edge {
    int from;
    int to;
    double weight;
    
    Edge(int f, int t, double w);
    bool operator<(const Edge& other) const;
    bool operator>(const Edge& other) const;
};

class Graph {
private:
    std::vector<Station> stations;
    std::vector<std::vector<double>> adjacencyMatrix;
    int stationCount;
    
    int findStationIndex(int stationId) const;
    void dfsRecursive(int index, std::vector<bool>& visited, std::vector<int>& result);

public:
    Graph();
    Graph(int size);
    
    void addStation(const Station& station);
    void addEdge(int fromId, int toId, double weight);
    void removeEdge(int fromId, int toId);
    bool hasEdge(int fromId, int toId) const;
    double getEdgeWeight(int fromId, int toId) const;
    
    std::vector<Station> getStations() const;
    Station getStation(int stationId) const;
    int getStationCount() const;
    std::vector<std::vector<double>> getAdjacencyMatrix() const;
    
    std::vector<int> dijkstra(int sourceId, int destinationId, double& totalDistance);
    std::vector<std::vector<double>> floydWarshall();
    std::vector<int> bfs(int startId);
    std::vector<int> dfs(int startId);
    std::vector<Edge> kruskal();
    std::vector<Edge> prim(int startId);
    
    void clear();
};
