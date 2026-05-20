#include <catch2/catch_all.hpp>
#include "Graph.h"

TEST_CASE("Graph: addVertex and getVertex", "[Graph]") {
    Graph g;
    Vertex* v = g.addVertex("A");
    
    REQUIRE(v != nullptr);
    REQUIRE(v->getId() == "A");
    REQUIRE(g.getVertex("A") == v);
}

TEST_CASE("Graph: hasVertex", "[Graph]") {
    Graph g;
    g.addVertex("A");
    
    REQUIRE(g.hasVertex("A") == true);
    REQUIRE(g.hasVertex("B") == false);
}

TEST_CASE("Graph: addVertex duplicate", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("A");
    Vertex* v2 = g.addVertex("A");
    
    REQUIRE(v1 != nullptr);
    REQUIRE(v2 == nullptr);
    REQUIRE(g.getVertexCount() == 1);
}

TEST_CASE("Graph: getVertexCount", "[Graph]") {
    Graph g;
    REQUIRE(g.getVertexCount() == 0);
    
    g.addVertex("A");
    REQUIRE(g.getVertexCount() == 1);
    
    g.addVertex("B");
    REQUIRE(g.getVertexCount() == 2);
}

TEST_CASE("Graph: addEdge", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    Edge* e = g.addEdge(v1, v2, 5, true);
    
    REQUIRE(e != nullptr);
    REQUIRE(e->getSource() == v1);
    REQUIRE(e->getTarget() == v2);
    REQUIRE(e->getWeight() == 5);
    REQUIRE(e->isDirected() == true);
}

TEST_CASE("Graph: getEdgeCount", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    
    REQUIRE(g.getEdgeCount() == 0);
    
    g.addEdge(v1, v2);
    REQUIRE(g.getEdgeCount() == 1);
}

TEST_CASE("Graph: clear", "[Graph]") {
    Graph g;
    g.addVertex("A");
    g.addVertex("B");
    Vertex* v1 = g.getVertex("A");
    Vertex* v2 = g.getVertex("B");
    g.addEdge(v1, v2);
    
    REQUIRE(g.getVertexCount() == 2);
    REQUIRE(g.getEdgeCount() == 1);
    
    g.clear();
    
    REQUIRE(g.getVertexCount() == 0);
    REQUIRE(g.getEdgeCount() == 0);
}

TEST_CASE("Graph: getVertexByIndex", "[Graph]") {
    Graph g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    
    REQUIRE(g.getVertexByIndex(0)->getId() == "A");
    REQUIRE(g.getVertexByIndex(1)->getId() == "B");
    REQUIRE(g.getVertexByIndex(2)->getId() == "C");
    REQUIRE(g.getVertexByIndex(3) == nullptr);
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("Graph: addEdge null vertices", "[Graph]") {
    Graph g;
    Edge* e = g.addEdge(nullptr, nullptr);
    REQUIRE(e == nullptr);
}

TEST_CASE("Graph: addEdge between same vertex", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Edge* e = g.addEdge(v1, v1);
    
    REQUIRE(e != nullptr);
    REQUIRE(e->isLoop() == true);
}

TEST_CASE("Graph: multiple edges", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    
    g.addEdge(v1, v2);
    g.addEdge(v1, v2);
    g.addEdge(v1, v2);
    
    REQUIRE(g.getEdgeCount() == 3);
}

TEST_CASE("Graph: getVertices returns all vertices", "[Graph]") {
    Graph g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    
    const auto& vertices = g.getVertices();
    REQUIRE(vertices.size() == 3);
}

TEST_CASE("Graph: getEdges returns all edges", "[Graph]") {
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    g.addEdge(v1, v2);
    g.addEdge(v2, v1);
    
    const auto& edges = g.getEdges();
    REQUIRE(edges.size() == 2);
}