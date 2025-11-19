#include "FileManager.h"
#include <fstream>
#include <sstream>

FileManager::FileManager() 
    : usersFilePath("usuarios.txt"), 
      routesFilePath("rutas.txt"), 
      reportsFilePath("reportes.txt") {}

FileManager::FileManager(const std::string& usersFile, const std::string& routesFile, 
                         const std::string& reportsFile)
    : usersFilePath(usersFile), 
      routesFilePath(routesFile), 
      reportsFilePath(reportsFile) {}

bool FileManager::loadUsers(AVLTree& avl) {
    std::ifstream file(usersFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    avl.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int id, age;
        double balance;
        std::string name;
        
        if (iss >> id) {
            iss.ignore();
            std::getline(iss, name, ',');
            iss >> age;
            iss.ignore();
            iss >> balance;
            
            User user(id, name, age, balance);
            avl.insert(user);
        }
    }
    
    file.close();
    return true;
}

bool FileManager::saveUsers(AVLTree& avl) {
    std::ofstream file(usersFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    std::vector<User> users = avl.getInOrder();
    for (const User& user : users) {
        file << user.getIdentification() << "," 
             << user.getName() << "," 
             << user.getAge() << "," 
             << user.getCardBalance() << "\n";
    }
    
    file.close();
    return true;
}

bool FileManager::loadRoutes(Graph& graph) {
    std::ifstream file(routesFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    graph.clear();
    
    std::string line;
    bool readingStations = false;
    bool readingEdges = false;
    
    while (std::getline(file, line)) {
        if (line == "STATIONS") {
            readingStations = true;
            readingEdges = false;
            continue;
        } else if (line == "EDGES") {
            readingStations = false;
            readingEdges = true;
            continue;
        } else if (line.empty()) {
            continue;
        }
        
        std::istringstream iss(line);
        
        if (readingStations) {
            int id;
            double lat, lon;
            std::string name;
            
            if (iss >> id) {
                iss.ignore();
                std::getline(iss, name, ',');
                iss >> lat;
                iss.ignore();
                iss >> lon;
                
                Station station(id, name, lat, lon);
                graph.addStation(station);
            }
        } else if (readingEdges) {
            int from, to;
            double weight;
            
            if (iss >> from) {
                iss.ignore();
                iss >> to;
                iss.ignore();
                iss >> weight;
                
                graph.addEdge(from, to, weight);
            }
        }
    }
    
    file.close();
    return true;
}

bool FileManager::saveRoutes(Graph& graph) {
    std::ofstream file(routesFilePath);
    if (!file.is_open()) {
        return false;
    }
    
    file << "STATIONS\n";
    std::vector<Station> stations = graph.getStations();
    for (const Station& station : stations) {
        file << station.getId() << "," 
             << station.getName() << "," 
             << station.getLatitude() << "," 
             << station.getLongitude() << "\n";
    }
    
    file << "\nEDGES\n";
    for (int i = 0; i < stations.size(); i++) {
        for (int j = i + 1; j < stations.size(); j++) {
            if (graph.hasEdge(stations[i].getId(), stations[j].getId())) {
                double weight = graph.getEdgeWeight(stations[i].getId(), stations[j].getId());
                file << stations[i].getId() << "," 
                     << stations[j].getId() << "," 
                     << weight << "\n";
            }
        }
    }
    
    file.close();
    return true;
}

bool FileManager::saveReport(const std::string& content) {
    std::ofstream file(reportsFilePath, std::ios::app);
    if (!file.is_open()) {
        return false;
    }
    
    file << content << "\n";
    file.close();
    return true;
}

void FileManager::setUsersFilePath(const std::string& path) {
    usersFilePath = path;
}

void FileManager::setRoutesFilePath(const std::string& path) {
    routesFilePath = path;
}

void FileManager::setReportsFilePath(const std::string& path) {
    reportsFilePath = path;
}

std::string FileManager::getUsersFilePath() const {
    return usersFilePath;
}

std::string FileManager::getRoutesFilePath() const {
    return routesFilePath;
}

std::string FileManager::getReportsFilePath() const {
    return reportsFilePath;
}
