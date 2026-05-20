#include "LayoutEngine.h"
#include <cmath>
#include <random>

LayoutEngine::LayoutEngine() 
    : width(1200), height(900), 
      repulsionForce(1000.0), 
      attractionForce(0.01), 
      maxIterations(200),
      coolingFactor(0.95) {}

LayoutEngine::~LayoutEngine() {}

void LayoutEngine::setWidth(int w) {
    width = w;
}

void LayoutEngine::setHeight(int h) {
    height = h;
}

void LayoutEngine::setRepulsionForce(double force) { repulsionForce = force; }
void LayoutEngine::setAttractionForce(double force) { attractionForce = force; }
void LayoutEngine::setIterations(int iterations) { maxIterations = iterations; }
void LayoutEngine::setCoolingFactor(double factor) { coolingFactor = factor; }

// Геттеры для тестирования
int LayoutEngine::getWidth() const { return width; }
int LayoutEngine::getHeight() const { return height; }
double LayoutEngine::getRepulsionForce() const { return repulsionForce; }
double LayoutEngine::getAttractionForce() const { return attractionForce; }
int LayoutEngine::getMaxIterations() const { return maxIterations; }
double LayoutEngine::getCoolingFactor() const { return coolingFactor; }

void LayoutEngine::computeLayout(Graph* graph) {
    if (!graph || graph->getVertexCount() == 0) return;
    
    // Для больших графов (более 50 вершин) используем круговой макет
    if (graph->getVertexCount() > 50) {
        circularLayout(graph);
        return;
    }
    
    forceDirectedLayout(graph);
}

void LayoutEngine::circularLayout(Graph* graph) {
    int n = graph->getVertexCount();
    if (n == 0) return;
    
    double centerX = width / 2.0;
    double centerY = height / 2.0;
    
    // Если всего одна вершина, ставим её в центр
    if (n == 1) {
        graph->getVertices()[0]->setPosition(centerX, centerY);
        return;
    }
    
    double radius = std::min(width, height) * 0.4;
    
    int i = 0;
    for (const auto& vertex : graph->getVertices()) {
        double angle = 2 * M_PI * i / n;
        double x = centerX + radius * cos(angle);
        double y = centerY + radius * sin(angle);;
        vertex->setPosition(x, y);
        i++;
    }
}

void LayoutEngine::forceDirectedLayout(Graph* graph) {
    if (!graph) return;
    
    int n = graph->getVertexCount();
    if (n <= 1) {
        if (n == 1) {
            graph->getVertices()[0]->setPosition(width / 2.0, height / 2.0);
        }
        return;
    }

    // СНАЧАЛА РАЗМЕЩАЕМ ПО КРУГУ (хорошее начальное положение)
    circularLayout(graph);
    
    // Адаптивные параметры
    double repulsion = 8000.0;      // Очень сильное отталкивание
    double attraction = 0.0005;     // Очень слабое притяжение
    int iterations = 300;
    
    // Начальная температура (скорость движения)
    double temperature = std::min(width, height) / 2.0;
    
    for (int iter = 0; iter < iterations; ++iter) {
        std::vector<Vector2D> forces(n);
        
        // === ОТТАЛКИВАНИЕ ===
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                Vertex* v1 = graph->getVertices()[i].get();
                Vertex* v2 = graph->getVertices()[j].get();
                
                double dx = v1->getX() - v2->getX();
                double dy = v1->getY() - v2->getY();
                double distance = sqrt(dx * dx + dy * dy);
                
                if (distance < 30.0) {
                    distance = 30.0;
                }
                
                double force = repulsion / (distance * distance);
                Vector2D direction(dx / distance, dy / distance);
                Vector2D forceVec = direction * force;
                
                forces[i] += forceVec;
                forces[j] -= forceVec;
            }
        }
        
        // === ПРИТЯЖЕНИЕ ПО РЁБРАМ ===
        for (const auto& edge : graph->getEdges()) {
            Vertex* source = edge->getSource();
            Vertex* target = edge->getTarget();
            if (source == target) continue;  // петли пропускаем
            
            int srcIdx = -1, tgtIdx = -1;
            for (int i = 0; i < n; ++i) {
                if (graph->getVertices()[i].get() == source) srcIdx = i;
                if (graph->getVertices()[i].get() == target) tgtIdx = i;
            }
            
            if (srcIdx == -1 || tgtIdx == -1) continue;
            
            double dx = source->getX() - target->getX();
            double dy = source->getY() - target->getY();
            double distance = sqrt(dx * dx + dy * dy);
            
            double idealDistance = 120.0;
            double force = attraction * (distance - idealDistance);
            Vector2D direction(dx / distance, dy / distance);
            Vector2D forceVec = direction * force;
            
            forces[srcIdx] -= forceVec;
            forces[tgtIdx] += forceVec;
        }
        
        // === ОБНОВЛЕНИЕ ПОЗИЦИЙ ===
        for (int i = 0; i < n; ++i) {
            Vertex* vertex = graph->getVertices()[i].get();
            double forceLen = forces[i].length();
            
            if (forceLen > temperature) {
                forces[i].x = forces[i].x / forceLen * temperature;
                forces[i].y = forces[i].y / forceLen * temperature;
            }
            
            double newX = vertex->getX() + forces[i].x;
            double newY = vertex->getY() + forces[i].y;
            
            newX = std::max(60.0, std::min((double)width - 60, newX));
            newY = std::max(60.0, std::min((double)height - 60, newY));
            
            vertex->setPosition(newX, newY);
        }
        
        temperature *= 0.98;
    }
    
    // Финальная проверка: если вершины всё ещё слишком близко
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            Vertex* v1 = graph->getVertices()[i].get();
            Vertex* v2 = graph->getVertices()[j].get();
            
            double dx = v1->getX() - v2->getX();
            double dy = v1->getY() - v2->getY();
            double distance = sqrt(dx * dx + dy * dy);
            
            if (distance < 50.0) {
                double angle = atan2(dy, dx);
                double move = (50.0 - distance) / 2.0;
                v1->setPosition(v1->getX() - cos(angle) * move, v1->getY() - sin(angle) * move);
                v2->setPosition(v2->getX() + cos(angle) * move, v2->getY() + sin(angle) * move);
            }
        }
    }
}