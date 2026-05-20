#include <catch2/catch_all.hpp>
#include "LayoutEngine.h"
#include "Graph.h"

TEST_CASE("LayoutEngine: setWidth and getWidth", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setWidth(1024);
    REQUIRE(engine.getWidth() == 1024);
}

TEST_CASE("LayoutEngine: setHeight and getHeight", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setHeight(768);
    REQUIRE(engine.getHeight() == 768);
}

TEST_CASE("LayoutEngine: circularLayout on empty graph", "[LayoutEngine]") {
    LayoutEngine engine;
    Graph g;
    engine.circularLayout(&g);
    REQUIRE(g.getVertexCount() == 0);
}

TEST_CASE("LayoutEngine: circularLayout on single vertex", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setWidth(800);
    engine.setHeight(600);
    
    Graph g;
    Vertex* v = g.addVertex("1");
    engine.circularLayout(&g);
    
    REQUIRE(v->getX() == 400);
    REQUIRE(v->getY() == 300);
}

TEST_CASE("LayoutEngine: computeLayout on empty graph", "[LayoutEngine]") {
    LayoutEngine engine;
    Graph g;
    engine.computeLayout(&g);
    REQUIRE(g.getVertexCount() == 0);
}

TEST_CASE("LayoutEngine: computeLayout on single vertex", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setWidth(800);
    engine.setHeight(600);
    
    Graph g;
    Vertex* v = g.addVertex("1");
    engine.computeLayout(&g);
    
    REQUIRE(v->getX() == 400);
    REQUIRE(v->getY() == 300);
}

TEST_CASE("LayoutEngine: setRepulsionForce and getRepulsionForce", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setRepulsionForce(2000.0);
    REQUIRE(engine.getRepulsionForce() == 2000.0);
}

TEST_CASE("LayoutEngine: setIterations and getMaxIterations", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setIterations(500);
    REQUIRE(engine.getMaxIterations() == 500);
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("LayoutEngine: setAttractionForce and getAttractionForce", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setAttractionForce(0.02);
    REQUIRE(engine.getAttractionForce() == 0.02);
}

TEST_CASE("LayoutEngine: setCoolingFactor and getCoolingFactor", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setCoolingFactor(0.9);
    REQUIRE(engine.getCoolingFactor() == 0.9);
}

TEST_CASE("LayoutEngine: circularLayout on 2 vertices", "[LayoutEngine]") {
    LayoutEngine engine;
    engine.setWidth(800);
    engine.setHeight(600);
    
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    engine.circularLayout(&g);
    
    // Обе вершины должны иметь координаты (не нулевые)
    REQUIRE(v1->getX() != 0);
    REQUIRE(v2->getX() != 0);
}

TEST_CASE("LayoutEngine: multiple computeLayout calls", "[LayoutEngine]") {
    LayoutEngine engine;
    Graph g;
    g.addVertex("1");
    g.addVertex("2");
    
    engine.computeLayout(&g);
    engine.computeLayout(&g);
    engine.computeLayout(&g);
    
    // Не должно упасть
    SUCCEED();
}