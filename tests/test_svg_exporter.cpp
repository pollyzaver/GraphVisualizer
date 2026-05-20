#include <catch2/catch_all.hpp>
#include "SvgExporter.h"
#include "Graph.h"
#include <fstream>

TEST_CASE("SvgExporter: export empty graph", "[SvgExporter]") {
    SvgExporter exporter;
    Graph g;
    
    bool result = exporter.exportGraph(&g, "test_empty.svg");
    REQUIRE(result == true);
    
    std::ifstream file("test_empty.svg");
    REQUIRE(file.good() == true);
    file.close();
    std::remove("test_empty.svg");
}

TEST_CASE("SvgExporter: export graph with vertices", "[SvgExporter]") {
    SvgExporter exporter;
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    v1->setPosition(100, 100);
    v2->setPosition(200, 100);
    g.addEdge(v1, v2);
    
    bool result = exporter.exportGraph(&g, "test_graph.svg");
    REQUIRE(result == true);
    
    std::ifstream file("test_graph.svg");
    REQUIRE(file.good() == true);
    file.close();
    std::remove("test_graph.svg");
}

TEST_CASE("SvgExporter: setWidth and setHeight", "[SvgExporter]") {
    SvgExporter exporter;
    exporter.setWidth(1024);
    exporter.setHeight(768);
    
    Graph g;
    bool result = exporter.exportGraph(&g, "test_size.svg");
    REQUIRE(result == true);
    
    std::remove("test_size.svg");
}

TEST_CASE("SvgExporter: export graph with loop", "[SvgExporter]") {
    SvgExporter exporter;
    Graph g;
    Vertex* v1 = g.addVertex("1");
    g.addEdge(v1, v1, 1, true);
    
    bool result = exporter.exportGraph(&g, "test_loop.svg");
    REQUIRE(result == true);
    
    std::remove("test_loop.svg");
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("SvgExporter: setBackgroundColor", "[SvgExporter]") {
    SvgExporter exporter;
    exporter.setBackgroundColor("#cccccc");
    
    Graph g;
    bool result = exporter.exportGraph(&g, "test_bg.svg");
    REQUIRE(result == true);
    
    std::remove("test_bg.svg");
}

TEST_CASE("SvgExporter: export with non-existent graph", "[SvgExporter]") {
    SvgExporter exporter;
    bool result = exporter.exportGraph(nullptr, "test_null.svg");
    REQUIRE(result == false);
}

TEST_CASE("SvgExporter: export with invalid file path", "[SvgExporter]") {
    SvgExporter exporter;
    Graph g;
    // Некорректный путь (символы, которые не могут быть в имени файла)
    bool result = exporter.exportGraph(&g, "/invalid/path/test.svg");
    // Должен вернуть false, так как директория не существует
    REQUIRE(result == false);
}

TEST_CASE("SvgExporter: export graph with multiple edges", "[SvgExporter]") {
    SvgExporter exporter;
    Graph g;
    Vertex* v1 = g.addVertex("1");
    Vertex* v2 = g.addVertex("2");
    Vertex* v3 = g.addVertex("3");
    v1->setPosition(100, 100);
    v2->setPosition(200, 100);
    v3->setPosition(150, 200);
    g.addEdge(v1, v2);
    g.addEdge(v2, v3);
    g.addEdge(v3, v1);
    
    bool result = exporter.exportGraph(&g, "test_multi.svg");
    REQUIRE(result == true);
    
    std::remove("test_multi.svg");
}