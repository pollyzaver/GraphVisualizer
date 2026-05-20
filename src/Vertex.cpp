#include "Vertex.h"

Vertex::Vertex(const std::string& id) 
    : id(id), x(0), y(0), color("#3498db"), size(30) {}

std::string Vertex::getId() const {
    return id;
}

double Vertex::getX() const {
    return x;
}

double Vertex::getY() const {
    return y;
}

void Vertex::setPosition(double newX, double newY) {
    x = newX;
    y = newY;
}

std::string Vertex::getColor() const {
    return color;
}

void Vertex::setColor(const std::string& newColor) {
    color = newColor;
}

int Vertex::getSize() const {
    return size;
}

void Vertex::setSize(int newSize) {
    size = newSize;
}