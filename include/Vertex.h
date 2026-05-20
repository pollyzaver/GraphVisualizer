#ifndef VERTEX_H
#define VERTEX_H

#include <string>

class Vertex {
private:
    std::string id;
    double x;
    double y;
    std::string color;
    int size;

public:
    Vertex(const std::string& id);
    
    std::string getId() const;
    double getX() const;
    double getY() const;
    std::string getColor() const;
    int getSize() const;
    
    void setPosition(double newX, double newY);
    void setColor(const std::string& newColor);
    void setSize(int newSize);
};

#endif // VERTEX_H