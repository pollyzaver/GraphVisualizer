#ifndef EDGE_H
#define EDGE_H

#include "Vertex.h"
#include <string>

class Edge {
protected:
    Vertex* source;
    Vertex* target;
    int weight;
    bool directed;
    
public:
    Edge(Vertex* src, Vertex* tgt, int w = 1, bool dir = false);
    virtual ~Edge() = default;
    
    virtual Vertex* getSource() const;
    virtual Vertex* getTarget() const;
    virtual int getWeight() const;
    virtual bool isDirected() const;
    virtual std::string getType() const;
    virtual bool isLoop() const;
};

class DirectedEdge : public Edge {
public:
    DirectedEdge(Vertex* src, Vertex* tgt, int w = 1);
    std::string getType() const override;
};

class WeightedEdge : public Edge {
public:
    WeightedEdge(Vertex* src, Vertex* tgt, int w);
    std::string getType() const override;
};

class DirectedWeightedEdge : public Edge {
public:
    DirectedWeightedEdge(Vertex* src, Vertex* tgt, int w);
    std::string getType() const override;
};

#endif // EDGE_H