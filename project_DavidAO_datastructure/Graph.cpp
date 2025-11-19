#include "Graph.h"
#include <queue>
#include <algorithm>
#include <set>

const double INF = std::numeric_limits<double>::infinity();

Edge::Edge(int f, int t, double w) : from(f), to(t), weight(w) {}

bool Edge::operator<(const Edge& other) const {
    return weight < other.weight;
}

bool Edge::operator>(const Edge& other) const {
    return weight > other.weight;
}

Graph::Graph() : stationCount(0) {}

Graph::Graph(int size) : stationCount(0) {
    adjacencyMatrix.resize(size, std::vector<double>(size, INF));
    for (int i = 0; i < size; i++) {
        adjacencyMatrix[i][i] = 0;
    }
}

void Graph::addStation(const Station& station) {
    stations.push_back(station);
    stationCount = stations.size();
    
    adjacencyMatrix.resize(stationCount);
    for (int i = 0; i < stationCount; i++) {
        adjacencyMatrix[i].resize(stationCount, INF);
        adjacencyMatrix[i][i] = 0;
    }
}

void Graph::addEdge(int fromId, int toId, double weight) {
    int fromIndex = findStationIndex(fromId);
    int toIndex = findStationIndex(toId);
    
    if (fromIndex != -1 && toIndex != -1) {
        adjacencyMatrix[fromIndex][toIndex] = weight;
        adjacencyMatrix[toIndex][fromIndex] = weight;
    }
}

void Graph::removeEdge(int fromId, int toId) {
    int fromIndex = findStationIndex(fromId);
    int toIndex = findStationIndex(toId);
    
    if (fromIndex != -1 && toIndex != -1) {
        adjacencyMatrix[fromIndex][toIndex] = INF;
        adjacencyMatrix[toIndex][fromIndex] = INF;
    }
}

bool Graph::hasEdge(int fromId, int toId) const {
    int fromIndex = findStationIndex(fromId);
    int toIndex = findStationIndex(toId);
    
    if (fromIndex != -1 && toIndex != -1) {
        return adjacencyMatrix[fromIndex][toIndex] != INF && 
               adjacencyMatrix[fromIndex][toIndex] != 0;
    }
    return false;
}

double Graph::getEdgeWeight(int fromId, int toId) const {
    int fromIndex = findStationIndex(fromId);
    int toIndex = findStationIndex(toId);
    
    if (fromIndex != -1 && toIndex != -1) {
        return adjacencyMatrix[fromIndex][toIndex];
    }
    return INF;
}

int Graph::findStationIndex(int stationId) const {
    for (int i = 0; i < stationCount; i++) {
        if (stations[i].getId() == stationId) {
            return i;
        }
    }
    return -1;
}

std::vector<Station> Graph::getStations() const {
    return stations;
}

Station Graph::getStation(int stationId) const {
    int index = findStationIndex(stationId);
    if (index != -1) {
        return stations[index];
    }
    return Station();
}

int Graph::getStationCount() const {
    return stationCount;
}

std::vector<std::vector<double>> Graph::getAdjacencyMatrix() const {
    return adjacencyMatrix;
}

std::vector<int> Graph::dijkstra(int sourceId, int destinationId, double& totalDistance) {
    int sourceIndex = findStationIndex(sourceId);
    int destIndex = findStationIndex(destinationId);
    
    if (sourceIndex == -1 || destIndex == -1) {
        totalDistance = INF;
        return std::vector<int>();
    }
    
    std::vector<double> distances(stationCount, INF);
    std::vector<int> previous(stationCount, -1);
    std::vector<bool> visited(stationCount, false);
    
    distances[sourceIndex] = 0;
    
    for (int i = 0; i < stationCount; i++) {
        int minIndex = -1;
        double minDistance = INF;
        
        for (int j = 0; j < stationCount; j++) {
            if (!visited[j] && distances[j] < minDistance) {
                minDistance = distances[j];
                minIndex = j;
            }
        }
        
        if (minIndex == -1) break;
        
        visited[minIndex] = true;
        
        if (minIndex == destIndex) break;
        
        for (int j = 0; j < stationCount; j++) {
            if (!visited[j] && adjacencyMatrix[minIndex][j] != INF) {
                double newDistance = distances[minIndex] + adjacencyMatrix[minIndex][j];
                if (newDistance < distances[j]) {
                    distances[j] = newDistance;
                    previous[j] = minIndex;
                }
            }
        }
    }
    
    totalDistance = distances[destIndex];
    
    if (totalDistance == INF) {
        return std::vector<int>();
    }
    
    std::vector<int> path;
    for (int at = destIndex; at != -1; at = previous[at]) {
        path.push_back(stations[at].getId());
    }
    std::reverse(path.begin(), path.end());
    
    return path;
}

std::vector<std::vector<double>> Graph::floydWarshall() {
    std::vector<std::vector<double>> distances = adjacencyMatrix;
    
    for (int k = 0; k < stationCount; k++) {
        for (int i = 0; i < stationCount; i++) {
            for (int j = 0; j < stationCount; j++) {
                if (distances[i][k] != INF && distances[k][j] != INF) {
                    double newDistance = distances[i][k] + distances[k][j];
                    if (newDistance < distances[i][j]) {
                        distances[i][j] = newDistance;
                    }
                }
            }
        }
    }
    
    return distances;
}

std::vector<int> Graph::bfs(int startId) {
    int startIndex = findStationIndex(startId);
    if (startIndex == -1) {
        return std::vector<int>();
    }
    
    std::vector<int> result;
    std::vector<bool> visited(stationCount, false);
    std::queue<int> queue;
    
    visited[startIndex] = true;
    queue.push(startIndex);
    
    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();
        result.push_back(stations[current].getId());
        
        for (int i = 0; i < stationCount; i++) {
            if (!visited[i] && adjacencyMatrix[current][i] != INF && 
                adjacencyMatrix[current][i] != 0) {
                visited[i] = true;
                queue.push(i);
            }
        }
    }
    
    return result;
}

std::vector<int> Graph::dfs(int startId) {
    int startIndex = findStationIndex(startId);
    if (startIndex == -1) {
        return std::vector<int>();
    }
    
    std::vector<int> result;
    std::vector<bool> visited(stationCount, false);
    dfsRecursive(startIndex, visited, result);
    
    return result;
}

void Graph::dfsRecursive(int index, std::vector<bool>& visited, std::vector<int>& result) {
    visited[index] = true;
    result.push_back(stations[index].getId());
    
    for (int i = 0; i < stationCount; i++) {
        if (!visited[i] && adjacencyMatrix[index][i] != INF && 
            adjacencyMatrix[index][i] != 0) {
            dfsRecursive(i, visited, result);
        }
    }
}

class UnionFind {
private:
    std::vector<int> parent;
    std::vector<int> rank;
    
public:
    UnionFind(int size) {
        parent.resize(size);
        rank.resize(size, 0);
        for (int i = 0; i < size; i++) {
            parent[i] = i;
        }
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX == rootY) {
            return false;
        }
        
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        
        return true;
    }
};

std::vector<Edge> Graph::kruskal() {
    std::vector<Edge> edges;
    
    for (int i = 0; i < stationCount; i++) {
        for (int j = i + 1; j < stationCount; j++) {
            if (adjacencyMatrix[i][j] != INF && adjacencyMatrix[i][j] != 0) {
                edges.push_back(Edge(stations[i].getId(), stations[j].getId(), 
                                    adjacencyMatrix[i][j]));
            }
        }
    }
    
    std::sort(edges.begin(), edges.end());
    
    std::vector<Edge> mst;
    UnionFind uf(stationCount);
    
    for (const Edge& edge : edges) {
        int fromIndex = findStationIndex(edge.from);
        int toIndex = findStationIndex(edge.to);
        
        if (uf.unite(fromIndex, toIndex)) {
            mst.push_back(edge);
            if (mst.size() == stationCount - 1) {
                break;
            }
        }
    }
    
    return mst;
}

std::vector<Edge> Graph::prim(int startId) {
    int startIndex = findStationIndex(startId);
    if (startIndex == -1) {
        return std::vector<Edge>();
    }
    
    std::vector<Edge> mst;
    std::vector<bool> inMST(stationCount, false);
    std::priority_queue<Edge, std::vector<Edge>, std::greater<Edge>> pq;
    
    inMST[startIndex] = true;
    
    for (int i = 0; i < stationCount; i++) {
        if (adjacencyMatrix[startIndex][i] != INF && adjacencyMatrix[startIndex][i] != 0) {
            pq.push(Edge(stations[startIndex].getId(), stations[i].getId(), 
                        adjacencyMatrix[startIndex][i]));
        }
    }
    
    while (!pq.empty() && mst.size() < stationCount - 1) {
        Edge edge = pq.top();
        pq.pop();
        
        int toIndex = findStationIndex(edge.to);
        
        if (inMST[toIndex]) {
            continue;
        }
        
        mst.push_back(edge);
        inMST[toIndex] = true;
        
        for (int i = 0; i < stationCount; i++) {
            if (!inMST[i] && adjacencyMatrix[toIndex][i] != INF && 
                adjacencyMatrix[toIndex][i] != 0) {
                pq.push(Edge(stations[toIndex].getId(), stations[i].getId(), 
                            adjacencyMatrix[toIndex][i]));
            }
        }
    }
    
    return mst;
}

void Graph::clear() {
    stations.clear();
    adjacencyMatrix.clear();
    stationCount = 0;
}
