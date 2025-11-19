#pragma once

#include <QWidget>
#include <QPainter>
#include <vector>

#include "Graph.h"

class GraphVisualizer : public QWidget {
 private:
  Graph* graph;
  std::vector<int> highlightedPath;
  std::vector<Edge> highlightedEdges;
  bool showMST;

  QPoint getStationPosition(int stationId, int width, int height) const;

 public:
  GraphVisualizer(QWidget* parent = nullptr);

  void setGraph(Graph* g);
  void setHighlightedPath(const std::vector<int>& path);
  void setHighlightedEdges(const std::vector<Edge>& edges);
  void clearHighlights();
  void setShowMST(bool show);

 protected:
  void paintEvent(QPaintEvent* event) override;
};
