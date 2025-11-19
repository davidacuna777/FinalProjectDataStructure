#include "GraphVisualizer.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <cmath>

GraphVisualizer::GraphVisualizer(QWidget* parent) 
    : QWidget(parent), graph(nullptr), showMST(false) {
    setMinimumSize(800, 600);
}

void GraphVisualizer::setGraph(Graph* g) {
    graph = g;
    update();
}

void GraphVisualizer::setHighlightedPath(const std::vector<int>& path) {
    highlightedPath = path;
    highlightedEdges.clear();
    showMST = false;
    update();
}

void GraphVisualizer::setHighlightedEdges(const std::vector<Edge>& edges) {
    highlightedEdges = edges;
    highlightedPath.clear();
    showMST = true;
    update();
}

void GraphVisualizer::clearHighlights() {
    highlightedPath.clear();
    highlightedEdges.clear();
    showMST = false;
    update();
}

void GraphVisualizer::setShowMST(bool show) {
    showMST = show;
    update();
}

QPoint GraphVisualizer::getStationPosition(int stationId, int width, int height) const {
    if (!graph) return QPoint(0, 0);
    
    std::vector<Station> stations = graph->getStations();
    int count = stations.size();
    
    if (count == 0) return QPoint(0, 0);
    
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (stations[i].getId() == stationId) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return QPoint(0, 0);
    
    double angle = 2.0 * M_PI * index / count;
    int centerX = width / 2;
    int centerY = height / 2;
    int radius = std::min(width, height) / 2 - 80;
    
    int x = centerX + static_cast<int>(radius * cos(angle));
    int y = centerY + static_cast<int>(radius * sin(angle));
    
    return QPoint(x, y);
}

void GraphVisualizer::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    painter.fillRect(rect(), QColor(43, 43, 43));
    
    if (!graph || graph->getStationCount() == 0) {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 12));
        painter.drawText(rect(), Qt::AlignCenter, "No hay estaciones para mostrar");
        return;
    }
    
    int w = width();
    int h = height();
    
    std::vector<Station> stations = graph->getStations();
    std::vector<std::vector<double>> matrix = graph->getAdjacencyMatrix();
    
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    for (int i = 0; i < stations.size(); i++) {
        for (int j = i + 1; j < stations.size(); j++) {
            if (graph->hasEdge(stations[i].getId(), stations[j].getId())) {
                QPoint p1 = getStationPosition(stations[i].getId(), w, h);
                QPoint p2 = getStationPosition(stations[j].getId(), w, h);
                painter.drawLine(p1, p2);
                
                QPoint mid = (p1 + p2) / 2;
                double weight = graph->getEdgeWeight(stations[i].getId(), stations[j].getId());
                
                painter.setBrush(QColor(50, 50, 50));
                painter.setPen(Qt::NoPen);
                painter.drawEllipse(mid, 20, 15);
                
                painter.setPen(QColor(255, 255, 100));
                painter.setFont(QFont("Arial", 10, QFont::Bold));
                painter.drawText(mid.x() - 15, mid.y() + 5, 
                               QString::number(weight, 'f', 1));
                painter.setPen(QPen(QColor(100, 100, 100), 2));
            }
        }
    }
    
    if (showMST && !highlightedEdges.empty()) {
        painter.setPen(QPen(QColor(76, 175, 80), 5));
        for (const Edge& edge : highlightedEdges) {
            QPoint p1 = getStationPosition(edge.from, w, h);
            QPoint p2 = getStationPosition(edge.to, w, h);
            painter.drawLine(p1, p2);
            
            QPoint mid = (p1 + p2) / 2;
            
            painter.setBrush(QColor(27, 94, 32));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(mid, 22, 17);
            
            painter.setFont(QFont("Arial", 11, QFont::Bold));
            painter.setPen(QColor(200, 255, 200));
            painter.drawText(mid.x() - 15, mid.y() + 5, 
                           QString::number(edge.weight, 'f', 1));
        }
    }
    
    if (!highlightedPath.empty() && highlightedPath.size() > 1) {
        painter.setPen(QPen(QColor(244, 67, 54), 5));
        for (size_t i = 0; i < highlightedPath.size() - 1; i++) {
            QPoint p1 = getStationPosition(highlightedPath[i], w, h);
            QPoint p2 = getStationPosition(highlightedPath[i + 1], w, h);
            painter.drawLine(p1, p2);
        }
    }
    
    for (const Station& station : stations) {
        QPoint pos = getStationPosition(station.getId(), w, h);
        
        bool isHighlighted = false;
        for (int id : highlightedPath) {
            if (id == station.getId()) {
                isHighlighted = true;
                break;
            }
        }
        
        if (isHighlighted) {
            painter.setBrush(QColor(244, 67, 54));
            painter.setPen(QPen(QColor(198, 40, 40), 3));
        } else {
            painter.setBrush(QColor(33, 150, 243));
            painter.setPen(QPen(QColor(13, 71, 161), 3));
        }
        
        painter.drawEllipse(pos, 30, 30);
        
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 11, QFont::Bold));
        QString idText = QString::number(station.getId());
        QRect textRect(pos.x() - 20, pos.y() - 8, 40, 16);
        painter.drawText(textRect, Qt::AlignCenter, idText);
        
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 10, QFont::Bold));
        QString name = QString::fromStdString(station.getName());
        if (name.length() > 15) {
            name = name.left(13) + "...";
        }
        
        painter.setBrush(QColor(50, 50, 50, 200));
        painter.setPen(Qt::NoPen);
        QRect nameRect(pos.x() - 50, pos.y() + 35, 100, 25);
        painter.drawRoundedRect(nameRect, 4, 4);
        
        painter.setPen(QColor(200, 200, 200));
        painter.drawText(nameRect, Qt::AlignCenter, name);
    }
}
