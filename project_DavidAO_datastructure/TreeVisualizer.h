#pragma once
#include <QWidget>
#include <QPainter>
#include <vector>
#include "AVLTree.h"

class TreeVisualizer : public QWidget {

private:
    AVLTree* tree;
    std::vector<int> highlightedNodes;
    AVLNode* rootNode;
    
    struct NodePosition {
        int id;
        int x;
        int y;
        AVLNode* node;
    };
    
    std::vector<NodePosition> nodePositions;
    
    void calculatePositions(AVLNode* node, int x, int y, int horizontalSpacing, int depth);
    void drawNode(QPainter& painter, int x, int y, const User& user, bool highlighted, int height);
    void drawConnection(QPainter& painter, int x1, int y1, int x2, int y2);
    int getTreeHeight(AVLNode* node);
    int getNodeCount(AVLNode* node);

public:
    TreeVisualizer(QWidget* parent = nullptr);
    
    void setTree(AVLTree* avl, AVLNode* root);
    void setHighlightedNodes(const std::vector<int>& nodes);
    void clearHighlights();

protected:
    void paintEvent(QPaintEvent* event) override;
};
