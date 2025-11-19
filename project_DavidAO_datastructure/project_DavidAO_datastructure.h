#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_project_DavidAO_datastructure.h"
#include "AVLTree.h"
#include "Graph.h"
#include "FileManager.h"
#include "GraphVisualizer.h"
#include "TreeVisualizer.h"
#include <QDialog>

class project_DavidAO_datastructure : public QMainWindow
{
    Q_OBJECT

private:
    Ui::project_DavidAO_datastructureClass ui;
    AVLTree userTree;
    Graph transportGraph;
    FileManager fileManager;
    GraphVisualizer* graphVisualizer;
    
    void setupUIStyles();
    void setupConnections();
    void loadData();
    void saveData();
    void refreshUserTable();
    void refreshStationTable();
    void updateGraphVisualization();
    void showTreeVisualization(const QString& title, const std::vector<int>& highlightOrder);

private slots:
    void addUser();
    void searchUser();
    void deleteUser();
    void showUsersInOrder();
    void showUsersPreOrder();
    void showUsersPostOrder();
    void showUsersSortedByName();
    
    void addStation();
    void addRoute();
    void findShortestPath();
    void calculateFloydWarshall();
    void performBFS();
    void performDFS();
    void calculateKruskal();
    void calculatePrim();
    
    void loadFilesManually();
    void saveFilesManually();
    void generateReport();

public:
    project_DavidAO_datastructure(QWidget *parent = nullptr);
    ~project_DavidAO_datastructure();
};

