#include "Graph.h"
#include <algorithm>

Vertex* Graph::addVertex(const std::string& id) {
    if (getVertex(id) != nullptr) {
        return nullptr;
    }
    vertices.push_back(std::make_unique<Vertex>(id));
    return vertices.back().get();
}

Vertex* Graph::getVertex(const std::string& id) const {
    for (const auto& v : vertices) {
        if (v->getId() == id) {
            return v.get();
        }
    }
    return nullptr;
}

Vertex* Graph::getVertexByIndex(int index) const {
    if (index >= 0 && index < static_cast<int>(vertices.size())) {
        return vertices[index].get();
    }
    return nullptr;
}

const std::vector<std::unique_ptr<Vertex>>& Graph::getVertices() const {
    return vertices;
}

bool Graph::hasVertex(const std::string& id) const {
    return getVertex(id) != nullptr;
}

void Graph::addExistingEdge(Edge* edge) {
    edges.push_back(std::unique_ptr<Edge>(edge));
}

Edge* Graph::addEdge(Vertex* source, Vertex* target, int weight, bool directed) {
    if (source == nullptr || target == nullptr) {
        return nullptr;
    }
    edges.push_back(std::make_unique<Edge>(source, target, weight, directed));
    return edges.back().get();
}

Edge* Graph::getEdgeByIndex(int index) const {
    if (index >= 0 && index < static_cast<int>(edges.size())) {
        return edges[index].get();
    }
    return nullptr;
}

const std::vector<std::unique_ptr<Edge>>& Graph::getEdges() const {
    return edges;
}

int Graph::getVertexCount() const {
    return static_cast<int>(vertices.size());
}

int Graph::getEdgeCount() const {
    return static_cast<int>(edges.size());
}

void Graph::clear() {
    vertices.clear();
    edges.clear();
}