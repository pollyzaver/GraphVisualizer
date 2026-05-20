#include <catch2/catch_all.hpp>
#include "GraphParser.h"
#include "SvgExporter.h"
#include "LayoutEngine.h"
#include <fstream>

// СЦЕНАРИЙ TS-01: Загрузка неориентированного графа
TEST_CASE("TS-01: Load undirected graph", "[Scenario]") {
    std::string input = "1: 2,3\n2: 1\n3: 1\n";
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error);
    
    REQUIRE(graph != nullptr);
    REQUIRE(graph->getVertexCount() == 3);
    
    delete graph;
}

// СЦЕНАРИЙ TS-02: Загрузка ориентированного графа
TEST_CASE("TS-02: Load directed graph", "[Scenario]") {
    std::string input = "1: ->2,->3\n2: ->4\n3: ->4\n4:\n";
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error);
    
    REQUIRE(graph != nullptr);
    
    bool allDirected = true;
    for (const auto& e : graph->getEdges()) {
        if (!e->isDirected()) allDirected = false;
    }
    REQUIRE(allDirected == true);
    
    delete graph;
}


// СЦЕНАРИЙ TS-03: Загрузка взвешенного графа
TEST_CASE("TS-03: Load weighted graph", "[Scenario]") {
    std::string input = "1: ->2(5),3(2)\n2: 1(5)\n3: 1(2)\n";
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error);
    
    REQUIRE(graph != nullptr);
    
    bool hasWeights = false;
    for (const auto& e : graph->getEdges()) {
        if (e->getWeight() > 1) hasWeights = true;
    }
    REQUIRE(hasWeights == true);
    
    delete graph;
}


// СЦЕНАРИЙ TS-04: Экспорт в SVG
TEST_CASE("TS-04: Export to SVG", "[Scenario]") {
    Graph g;
    Vertex* v1 = g.addVertex("A");
    Vertex* v2 = g.addVertex("B");
    v1->setPosition(100, 100);
    v2->setPosition(200, 100);
    g.addEdge(v1, v2);
    
    SvgExporter exporter;
    bool result = exporter.exportGraph(&g, "test_ts04.svg");
    
    REQUIRE(result == true);
    
    std::ifstream file("test_ts04.svg");
    REQUIRE(file.good() == true);
    file.close();
    std::remove("test_ts04.svg");
}

// ============================================
// СЦЕНАРИЙ TS-05: Изменение настроек (ПРОПУЩЕН, требует Qt)
// ============================================
// GraphRenderer требует QApplication, поэтому тест пропущен.
// Функциональность проверяется вручную при запуске приложения.

// СЦЕНАРИЙ TS-06: Обработка ошибки формата
TEST_CASE("TS-06: Invalid format error", "[Scenario]") {
    std::string input = "1 2,3\n2: 1\n3: 1\n";
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error);
    
    REQUIRE(graph == nullptr);
    REQUIRE(!error.empty());
}

// СЦЕНАРИЙ TS-07: Циклический граф с петлями
TEST_CASE("TS-07: Graph with loops", "[Scenario]") {
    std::string input = "1: ->1,->2\n2: ->2\n";
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error);
    
    REQUIRE(graph != nullptr);
    
    bool hasLoop = false;
    for (const auto& e : graph->getEdges()) {
        if (e->isLoop()) hasLoop = true;
    }
    REQUIRE(hasLoop == true);
    
    delete graph;
}

// СЦЕНАРИЙ TS-08: Ограничение до 10 вершин
TEST_CASE("TS-08: Manual input limit 10 vertices", "[Scenario]") {
    std::string input;
    for (int i = 1; i <= 11; i++) {
        input += std::to_string(i) + ": \n";
    }
    std::string error;
    Graph* graph = GraphParser::parseFromText(input, error, true);
    
    REQUIRE(graph == nullptr);
    REQUIRE(error.find("10") != std::string::npos);
}