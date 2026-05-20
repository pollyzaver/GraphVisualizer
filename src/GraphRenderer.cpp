#include "GraphRenderer.h"
#include <QPen>
#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QPainter>
#include <QWheelEvent>
#include <QScrollBar>
#include <cmath>
#include <QPainterPath>

GraphRenderer::GraphRenderer(QObject* parent)
    : QObject(parent), vertexRadius(25), vertexColor("#3498db"), 
      edgeColor("#2c3e50"), textColor("#ffffff"), sceneWidth(800), sceneHeight(600), 
      view(nullptr), manualRadius(false) {
    scene = new QGraphicsScene(this);
}

GraphRenderer::~GraphRenderer() {
    delete scene;
}

void GraphRenderer::setView(QGraphicsView* newView) {
    view = newView;
    if (view) {
        view->setScene(scene);
        view->setRenderHint(QPainter::Antialiasing);
        view->setBackgroundBrush(QBrush(Qt::white));
        view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        view->setDragMode(QGraphicsView::ScrollHandDrag);
        view->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        view->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        view->setStyleSheet("QGraphicsView { background-color: white; }");
    }
}

void GraphRenderer::setSceneSize(int width, int height) {
    sceneWidth = width;
    sceneHeight = height;
}

void GraphRenderer::autoConfigure(Graph* graph) {
    if (!graph) return;
    
    int vertexCount = graph->getVertexCount();
    
    // Устанавливаем размер сцены (всегда)
    if (vertexCount <= 10) {
        sceneWidth = 1000;
        sceneHeight = 800;
    } else if (vertexCount <= 20) {
        sceneWidth = 1400;
        sceneHeight = 1100;
    } else if (vertexCount <= 50) {
        sceneWidth = 1800;
        sceneHeight = 1500;
    } else {
        sceneWidth = 2200;
        sceneHeight = 1800;
    }
    
    // Размер вершины: только если не установлен вручную пользователем
    if (!manualRadius) {
        if (vertexCount <= 10) {
            vertexRadius = 28;
        } else if (vertexCount <= 20) {
            vertexRadius = 22;
        } else if (vertexCount <= 50) {
            vertexRadius = 18;
        } else {
            vertexRadius = 15;
        }
    }
    
    if (scene) {
        scene->setSceneRect(-sceneWidth/2, -sceneHeight/2, sceneWidth, sceneHeight);
    }
}

void GraphRenderer::clear() {
    scene->clear();
}

void GraphRenderer::zoomIn() {
    if (view) view->scale(1.15, 1.15);
}

void GraphRenderer::zoomOut() {
    if (view) view->scale(0.85, 0.85);
}

void GraphRenderer::resetZoom() {
    if (!view) return;
    view->resetTransform();
    centerOnContent();
}

void GraphRenderer::centerOnContent() {
    if (!view || !scene) return;
    
    QRectF boundingRect = scene->itemsBoundingRect();
    boundingRect.adjust(-50, -50, 50, 50);
    scene->setSceneRect(boundingRect);
    view->fitInView(boundingRect, Qt::KeepAspectRatio);
}

void GraphRenderer::drawGraph(Graph* graph) {
    if (!graph || !scene || !view) return;
    
    clear();
    autoConfigure(graph);
    
    for (const auto& edge : graph->getEdges()) {
        drawEdge(edge.get());
    }
    
    for (const auto& vertex : graph->getVertices()) {
        drawVertex(vertex.get());
    }
    
    centerOnContent();
}

void GraphRenderer::drawVertex(Vertex* vertex) {
    if (!vertex) return;
    
    double x = vertex->getX();
    double y = vertex->getY();
    double r = vertexRadius;
    
    scene->addEllipse(x - r, y - r, 2 * r, 2 * r,
        QPen(QBrush(Qt::black), 2),
        QBrush(QColor(vertexColor)));
    
    int fontSize = std::max(10, std::min(18, vertexRadius - 5));
    QGraphicsTextItem* text = scene->addText(getVertexId(vertex));
    text->setDefaultTextColor(QColor(textColor));
    text->setFont(QFont("Arial", fontSize, QFont::Bold));
    
    QRectF textRect = text->boundingRect();
    text->setPos(x - textRect.width() / 2, y - textRect.height() / 2);
}

void GraphRenderer::drawLoop(Vertex* vertex, bool isDirected, int weight) {
    if (!vertex) return;

    double x = vertex->getX();
    double y = vertex->getY();
    double r = vertexRadius;

    double loopSize = r * 2.2;
    double lift = r * 2.0;

    QPointF start(x + r, y);
    QPointF end(x - r, y);

    QPointF control1(x + loopSize, y - lift);
    QPointF control2(x - loopSize, y - lift);

    QPainterPath path;
    path.moveTo(start);
    path.cubicTo(control1, control2, end);

    QColor edgeColorObj(edgeColor);
    QPen pen;
    pen.setColor(edgeColorObj);
    pen.setWidth(2);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);

    scene->addPath(path, pen);

    if (isDirected) {
        QPointF arrowPos(x + loopSize * 0.3, y - lift * 0.6);
        QPolygonF arrow;
        arrow << arrowPos
              << QPointF(arrowPos.x() - 6, arrowPos.y() - 4)
              << QPointF(arrowPos.x() - 6, arrowPos.y() + 4);
        scene->addPolygon(arrow, QPen(edgeColorObj), QBrush(edgeColorObj));
    }

    if (weight > 1) {
        QGraphicsTextItem* text = scene->addText(QString::number(weight));
        text->setDefaultTextColor(QColor("#e74c3c"));
        text->setFont(QFont("Arial", 11));
        text->setPos(x + r + 8, y - lift);
    }
}

void GraphRenderer::drawEdge(Edge* edge) {
    if (!edge) return;
    
    Vertex* source = edge->getSource();
    Vertex* target = edge->getTarget();
    if (!source || !target) return;
    
    if (source == target) {
        drawLoop(source, edge->isDirected(), edge->getWeight());
        return;
    }
    
    QPointF start(source->getX(), source->getY());
    QPointF end(target->getX(), target->getY());
    
    double angle = atan2(end.y() - start.y(), end.x() - start.x());
    double r = vertexRadius;
    
    QPointF startAdjusted = start + QPointF(cos(angle) * r, sin(angle) * r);
    QPointF endAdjusted = end - QPointF(cos(angle) * r, sin(angle) * r);
    
    int lineWidth = std::max(1, std::min(3, vertexRadius / 10));
    
    // Рисуем ребро
    scene->addLine(startAdjusted.x(), startAdjusted.y(),
                   endAdjusted.x(), endAdjusted.y(),
                   QPen(QBrush(QColor(edgeColor)), lineWidth));
    
    // Стрелка для ориентированных рёбер
    if (edge->isDirected()) {
        drawArrow(startAdjusted, endAdjusted);
    }
    
    // Вес ребра — со смещением перпендикулярно ребру
    if (edge->getWeight() > 1) {
        QPointF midPoint = (startAdjusted + endAdjusted) / 2;
        
        // Вычисляем перпендикулярное направление
        double dx = endAdjusted.x() - startAdjusted.x();
        double dy = endAdjusted.y() - startAdjusted.y();
        double len = sqrt(dx * dx + dy * dy);
        
        if (len > 0) {
            // Нормаль (перпендикуляр) — сдвигаем текст вбок
            double nx = -dy / len;
            double ny = dx / len;
            
            // Смещение: 15 пикселей в сторону от ребра
            double offset = 20.0;
            QPointF textPos = midPoint + QPointF(nx * offset, ny * offset);
            
            QString weightStr = QString::number(edge->getWeight());
            
            QGraphicsTextItem* weightText = scene->addText(weightStr);
            weightText->setDefaultTextColor(QColor("#e74c3c"));
            weightText->setFont(QFont("Arial", 14, QFont::Bold));
            weightText->setHtml(QString("<div style='background-color: white; padding: 2px 4px; border-radius: 4px;'>%1</div>").arg(weightStr));
            
            // Центрируем текст относительно позиции
            QRectF textRect = weightText->boundingRect();
            weightText->setPos(textPos.x() - textRect.width() / 2, 
                               textPos.y() - textRect.height() / 2);
            weightText->setZValue(10);
        }
    }
}

void GraphRenderer::drawArrow(const QPointF& start, const QPointF& end) {
    double angle = atan2(end.y() - start.y(), end.x() - start.x());
    double arrowSize = std::max(10.0, std::min(18.0, vertexRadius / 1.8));
    
    QPointF arrowEnd = end;
    QPointF arrowP1 = end - QPointF(cos(angle - M_PI / 6) * arrowSize,
                                      sin(angle - M_PI / 6) * arrowSize);
    QPointF arrowP2 = end - QPointF(cos(angle + M_PI / 6) * arrowSize,
                                      sin(angle + M_PI / 6) * arrowSize);
    
    QPolygonF arrowHead;
    arrowHead << arrowEnd << arrowP1 << arrowP2;
    
    int lineWidth = std::max(1, std::min(3, vertexRadius / 10));
    scene->addPolygon(arrowHead, QPen(QBrush(QColor(edgeColor)), lineWidth), QBrush(QColor(edgeColor)));
}

QString GraphRenderer::getVertexId(Vertex* vertex) {
    return QString::fromStdString(vertex->getId());
}

void GraphRenderer::setVertexRadius(int radius) {
    vertexRadius = radius;
    manualRadius = true;  // Устанавливаем флаг, что размер изменён вручную
}

void GraphRenderer::setVertexColor(const QString& color) {
    vertexColor = color;
}

void GraphRenderer::setEdgeColor(const QString& color) {
    edgeColor = color;
}

void GraphRenderer::setTextColor(const QString& color) {
    textColor = color;
}

int GraphRenderer::getVertexRadius() const {
    return vertexRadius;
}

void GraphRenderer::resetManualRadius() {
    manualRadius = false;  // Сбрасываем флаг при загрузке нового графа
}