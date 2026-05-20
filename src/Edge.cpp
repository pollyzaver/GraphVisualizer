#include "Edge.h"

// Базовый класс Edge
Edge::Edge(Vertex* src, Vertex* tgt, int w, bool dir)
    : source(src), target(tgt), weight(w), directed(dir) {}

Vertex* Edge::getSource() const { return source; }
Vertex* Edge::getTarget() const { return target; }
int Edge::getWeight() const { return weight; }
bool Edge::isDirected() const { return directed; }
std::string Edge::getType() const { return "Edge"; }

bool Edge::isLoop() const {
    return source == target;
}

// DirectedEdge
DirectedEdge::DirectedEdge(Vertex* src, Vertex* tgt, int w)
    : Edge(src, tgt, w, true) {}
std::string DirectedEdge::getType() const { return "DirectedEdge"; }

// WeightedEdge
WeightedEdge::WeightedEdge(Vertex* src, Vertex* tgt, int w)
    : Edge(src, tgt, w, false) {}
std::string WeightedEdge::getType() const { return "WeightedEdge"; }

// DirectedWeightedEdge
DirectedWeightedEdge::DirectedWeightedEdge(Vertex* src, Vertex* tgt, int w)
    : Edge(src, tgt, w, true) {}
std::string DirectedWeightedEdge::getType() const { return "DirectedWeightedEdge"; }