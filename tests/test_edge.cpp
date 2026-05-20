#include <catch2/catch_all.hpp>
#include "Edge.h"
#include "Vertex.h"

TEST_CASE("Edge constructor and getters", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e(&v1, &v2, 5, true);
    
    REQUIRE(e.getSource() == &v1);
    REQUIRE(e.getTarget() == &v2);
    REQUIRE(e.getWeight() == 5);
    REQUIRE(e.isDirected() == true);
}

TEST_CASE("Edge default weight", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e(&v1, &v2);
    
    REQUIRE(e.getWeight() == 1);
    REQUIRE(e.isDirected() == false);
}

TEST_CASE("Edge isLoop", "[Edge]") {
    Vertex v1("1");
    Edge e(&v1, &v1);
    
    REQUIRE(e.isLoop() == true);
}

TEST_CASE("Edge not a loop", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e(&v1, &v2);
    
    REQUIRE(e.isLoop() == false);
}

TEST_CASE("DirectedEdge type", "[Edge]") {
    Vertex v1("1"), v2("2");
    DirectedEdge e(&v1, &v2);
    
    REQUIRE(e.isDirected() == true);
    REQUIRE(e.getType() == "DirectedEdge");
}

TEST_CASE("WeightedEdge weight", "[Edge]") {
    Vertex v1("1"), v2("2");
    WeightedEdge e(&v1, &v2, 10);
    
    REQUIRE(e.getWeight() == 10);
    REQUIRE(e.isDirected() == false);
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("Edge loop with weight", "[Edge]") {
    Vertex v1("1");
    Edge e(&v1, &v1, 7);
    
    REQUIRE(e.isLoop() == true);
    REQUIRE(e.getWeight() == 7);
}

TEST_CASE("Edge zero weight", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e(&v1, &v2, 0);
    
    REQUIRE(e.getWeight() == 0);
}

TEST_CASE("Edge negative weight", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e(&v1, &v2, -5);
    
    REQUIRE(e.getWeight() == -5);
}

TEST_CASE("Edge multiple edges same vertices", "[Edge]") {
    Vertex v1("1"), v2("2");
    Edge e1(&v1, &v2);
    Edge e2(&v1, &v2);
    
    REQUIRE(e1.getSource() == e2.getSource());
    REQUIRE(e1.getTarget() == e2.getTarget());
}

TEST_CASE("DirectedWeightedEdge combined", "[Edge]") {
    Vertex v1("1"), v2("2");
    DirectedWeightedEdge e(&v1, &v2, 15);
    
    REQUIRE(e.isDirected() == true);
    REQUIRE(e.getWeight() == 15);
    REQUIRE(e.getType() == "DirectedWeightedEdge");
}