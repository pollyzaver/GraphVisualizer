#ifndef GRAPHRENDERER_H
#define GRAPHRENDERER_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QWheelEvent>
#include "Graph.h"

class GraphRenderer : public QObject {
    Q_OBJECT

private:
    QGraphicsScene* scene;
    QGraphicsView* view;
    
    int vertexRadius;
    QString vertexColor;
    QString edgeColor;
    QString textColor;
    int sceneWidth;
    int sceneHeight;
    
    bool manualRadius;  // Флаг: установлен ли радиус вручную пользователем
    
public:
    GraphRenderer(QObject* parent = nullptr);
    ~GraphRenderer();

    void setView(QGraphicsView* newView);
    void drawGraph(Graph* graph);
    
    void setVertexRadius(int radius);
    void setVertexColor(const QString& color);
    void setEdgeColor(const QString& color);
    void setTextColor(const QString& color);
    void setSceneSize(int width, int height);
    
    void clear();
    void autoConfigure(Graph* graph);
    
    void zoomIn();
    void zoomOut();
    void resetZoom();
    void centerOnContent();
    
    int getVertexRadius() const;
    void resetManualRadius();  // Сброс флага при загрузке нового графа
    
private:
    void drawVertex(Vertex* vertex);
    void drawEdge(Edge* edge);
    void drawLoop(Vertex* vertex, bool isDirected, int weight);
    void drawArrow(const QPointF& start, const QPointF& end);
    QString getVertexId(Vertex* vertex);
};

#endif // GRAPHRENDERER_H