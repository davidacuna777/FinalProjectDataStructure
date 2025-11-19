#include "TreeVisualizer.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <cmath>

TreeVisualizer::TreeVisualizer(QWidget* parent) 
    : QWidget(parent), tree(nullptr), rootNode(nullptr) {
    setMinimumSize(800, 500);
}

void TreeVisualizer::setTree(AVLTree* avl, AVLNode* root) {
    tree = avl;
    rootNode = root;
    nodePositions.clear();
    if (rootNode) {
        int height = getTreeHeight(rootNode);
        int nodeCount = getNodeCount(rootNode);
        int spacing = std::max(150, width() / std::max(4, nodeCount / 2));
        calculatePositions(rootNode, width() / 2, 50, spacing, 0);
    }
    update();
}

void TreeVisualizer::setHighlightedNodes(const std::vector<int>& nodes) {
    highlightedNodes = nodes;
    update();
}

void TreeVisualizer::clearHighlights() {
    highlightedNodes.clear();
    update();
}

int TreeVisualizer::getTreeHeight(AVLNode* node) {
    if (!node) return 0;
    int leftHeight = getTreeHeight(node->left);
    int rightHeight = getTreeHeight(node->right);
    return 1 + std::max(leftHeight, rightHeight);
}

int TreeVisualizer::getNodeCount(AVLNode* node) {
    if (!node) return 0;
    return 1 + getNodeCount(node->left) + getNodeCount(node->right);
}

void TreeVisualizer::calculatePositions(AVLNode* node, int x, int y, int horizontalSpacing, int depth) {
    if (!node) return;
    
    NodePosition pos;
    pos.id = node->data.getIdentification();
    pos.x = x;
    pos.y = y;
    pos.node = node;
    nodePositions.push_back(pos);
    
    int nextSpacing = std::max(20, horizontalSpacing / 2);
    int verticalSpacing = 70;
    
    if (node->left) {
        int leftX = x - std::max(60, horizontalSpacing);
        calculatePositions(node->left, leftX, y + verticalSpacing, nextSpacing, depth + 1);
    }
    
    if (node->right) {
        int rightX = x + std::max(60, horizontalSpacing);
        calculatePositions(node->right, rightX, y + verticalSpacing, nextSpacing, depth + 1);
    }
}

void TreeVisualizer::drawNode(QPainter& painter, int x, int y, const User& user, bool highlighted, int height) {
    int radius = 25;
    
    if (highlighted) {
        painter.setBrush(QColor(255, 200, 100));
        painter.setPen(QPen(QColor(255, 140, 0), 3));
    } else {
        painter.setBrush(QColor(100, 200, 100));
        painter.setPen(QPen(QColor(0, 120, 0), 2));
    }
    
    painter.drawEllipse(QPoint(x, y), radius, radius);
    
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 10, QFont::Bold));
    QString idText = QString::number(user.getIdentification());
    QRect textRect(x - radius, y - 10, radius * 2, 20);
    painter.drawText(textRect, Qt::AlignCenter, idText);
    
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 8));
    QString nameText = QString::fromStdString(user.getName());
    if (nameText.length() > 10) {
        nameText = nameText.left(8) + "...";
    }
    painter.drawText(x - 40, y + 45, nameText);
    
    painter.setPen(QColor(0, 80, 0));
    painter.setFont(QFont("Arial", 7));
    painter.drawText(x + 28, y + 5, QString("h=%1").arg(height));
}

void TreeVisualizer::drawConnection(QPainter& painter, int x1, int y1, int x2, int y2) {
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    painter.drawLine(x1, y1 + 25, x2, y2 - 25);
}

void TreeVisualizer::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    painter.fillRect(rect(), QColor(250, 250, 250));
    
    if (!rootNode) {
        painter.setPen(Qt::black);
        painter.setFont(QFont("Arial", 12));
        painter.drawText(rect(), Qt::AlignCenter, "No hay usuarios en el arbol AVL");
        return;
    }
    
    painter.setPen(QColor(100, 100, 100));
    painter.setFont(QFont("Arial", 11, QFont::Bold));
    painter.drawText(15, 25, "Arbol AVL Auto-Balanceado");
    
    for (const NodePosition& pos : nodePositions) {
        if (pos.node->left) {
            for (const NodePosition& childPos : nodePositions) {
                if (childPos.node == pos.node->left) {
                    drawConnection(painter, pos.x, pos.y, childPos.x, childPos.y);
                    break;
                }
            }
        }
        
        if (pos.node->right) {
            for (const NodePosition& childPos : nodePositions) {
                if (childPos.node == pos.node->right) {
                    drawConnection(painter, pos.x, pos.y, childPos.x, childPos.y);
                    break;
                }
            }
        }
    }
    
    for (const NodePosition& pos : nodePositions) {
        bool highlighted = false;
        for (int id : highlightedNodes) {
            if (id == pos.id) {
                highlighted = true;
                break;
            }
        }
        drawNode(painter, pos.x, pos.y, pos.node->data, highlighted, pos.node->height);
    }
}
