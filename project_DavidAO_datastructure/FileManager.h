#pragma once
#include "AVLTree.h"
#include "Graph.h"
#include <string>

class FileManager {
private:
    std::string usersFilePath;
    std::string routesFilePath;
    std::string reportsFilePath;

public:
    FileManager();
    FileManager(const std::string& usersFile, const std::string& routesFile, 
                const std::string& reportsFile);
    
    bool loadUsers(AVLTree& avl);
    bool saveUsers(AVLTree& avl);
    bool loadRoutes(Graph& graph);
    bool saveRoutes(Graph& graph);
    bool saveReport(const std::string& content);
    
    void setUsersFilePath(const std::string& path);
    void setRoutesFilePath(const std::string& path);
    void setReportsFilePath(const std::string& path);
    
    std::string getUsersFilePath() const;
    std::string getRoutesFilePath() const;
    std::string getReportsFilePath() const;
};
