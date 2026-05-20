#ifndef LAYOUTENGINE_H
#define LAYOUTENGINE_H

#include "Graph.h"
#include <cmath>

struct Vector2D {
    double x;
    double y;
    
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}
    
    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }
    
    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x - other.x, y - other.y);
    }
    
    Vector2D operator*(double scalar) const {
        return Vector2D(x * scalar, y * scalar);
    }
    
    Vector2D& operator+=(const Vector2D& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    
    Vector2D& operator-=(const Vector2D& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    
    double length() const {
        return sqrt(x * x + y * y);
    }
};

class LayoutEngine {
public:
    LayoutEngine();
    ~LayoutEngine();
    
    void computeLayout(Graph* graph);
    void circularLayout(Graph* graph);
    void forceDirectedLayout(Graph* graph);
    
    void setWidth(int w);
    void setHeight(int h);
    void setRepulsionForce(double force);
    void setAttractionForce(double force);
    void setIterations(int iterations);
    void setCoolingFactor(double factor);
    
    // Геттеры для тестирования
    int getWidth() const;
    int getHeight() const;
    double getRepulsionForce() const;
    double getAttractionForce() const;
    int getMaxIterations() const;
    double getCoolingFactor() const;
    
private:
    int width;
    int height;
    double repulsionForce;
    double attractionForce;
    int maxIterations;
    double coolingFactor;
};

#endif // LAYOUTENGINE_H