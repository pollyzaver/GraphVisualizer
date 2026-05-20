#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <memory>
#include <string>
#include "Vertex.h"
#include "Edge.h"

class Graph {
private:
    std::vector<std::unique_ptr<Vertex>> vertices;
    std::vector<std::unique_ptr<Edge>> edges;

public:
    // Управление вершинами
    Vertex* addVertex(const std::string& id);
    Vertex* getVertex(const std::string& id) const;
    Vertex* getVertexByIndex(int index) const;
    const std::vector<std::unique_ptr<Vertex>>& getVertices() const;
    bool hasVertex(const std::string& id) const;
    
    // Управление рёбрами
    Edge* addEdge(Vertex* source, Vertex* target, int weight = 1, bool directed = false);
    void addExistingEdge(Edge* edge);
    Edge* getEdgeByIndex(int index) const;
    const std::vector<std::unique_ptr<Edge>>& getEdges() const;
    
    // Вспомогательные методы
    int getVertexCount() const;
    int getEdgeCount() const;
    void clear();
};

#endif // GRAPH_H