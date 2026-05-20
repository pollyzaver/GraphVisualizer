#include <catch2/catch_all.hpp>
#include "GraphParser.h"
#include <fstream>

TEST_CASE("GraphParser: parse simple undirected graph", "[GraphParser]") {
    std::string input = "1: 2,3\n2: 1\n3: 1\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    REQUIRE(error.empty());
    
    delete g;
}

TEST_CASE("GraphParser: parse directed graph", "[GraphParser]") {
    std::string input = "1: ->2,->3\n2: ->4\n3: ->4\n4:\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 4);
    
    bool allDirected = true;
    for (const auto& e : g->getEdges()) {
        if (!e->isDirected()) allDirected = false;
    }
    REQUIRE(allDirected == true);
    
    delete g;
}

TEST_CASE("GraphParser: parse weighted graph", "[GraphParser]") {
    std::string input = "1: ->2(5),3(2)\n2: 1(5)\n3: 1(2)\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    
    bool hasWeights = false;
    for (const auto& e : g->getEdges()) {
        if (e->getWeight() > 1) hasWeights = true;
    }
    REQUIRE(hasWeights == true);
    
    delete g;
}

TEST_CASE("GraphParser: parse mixed graph", "[GraphParser]") {
    std::string input = "1: 2,->3\n2: 1\n3:\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    REQUIRE(g->getEdgeCount() > 0);
    
    delete g;
}

TEST_CASE("GraphParser: empty input", "[GraphParser]") {
    std::string input = "";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g == nullptr);
    REQUIRE(!error.empty());
}

TEST_CASE("GraphParser: invalid format", "[GraphParser]") {
    std::string input = "1 2,3\n2: 1\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g == nullptr);
    REQUIRE(!error.empty());
}

TEST_CASE("GraphParser: manual input limit 10 vertices", "[GraphParser]") {
    std::string input;
    for (int i = 1; i <= 11; i++) {
        input += std::to_string(i) + ": \n";
    }
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error, true);
    
    REQUIRE(g == nullptr);
    REQUIRE(error.find("10") != std::string::npos);
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("GraphParser: graph with spaces", "[GraphParser]") {
    std::string input = "1: 2, 3\n2: 1\n3: 1\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    
    delete g;
}

TEST_CASE("GraphParser: graph with empty lines", "[GraphParser]") {
    std::string input = "\n1: 2,3\n\n2: 1\n\n3: 1\n\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    
    delete g;
}

TEST_CASE("GraphParser: single vertex no edges", "[GraphParser]") {
    std::string input = "1: \n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 1);
    REQUIRE(g->getEdgeCount() == 0);
    
    delete g;
}

TEST_CASE("GraphParser: multiple spaces after colon", "[GraphParser]") {
    std::string input = "1:    2,3\n2:    1\n3:    1\n";
    std::string error;
    Graph* g = GraphParser::parseFromText(input, error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    
    delete g;
}

TEST_CASE("GraphParser: file input (simulated)", "[GraphParser]") {
    // Создаём временный файл
    std::ofstream file("test_graph.txt");
    file << "1: 2,3\n2: 1\n3: 1\n";
    file.close();
    
    std::string error;
    Graph* g = GraphParser::parseFromFile("test_graph.txt", error);
    
    REQUIRE(g != nullptr);
    REQUIRE(g->getVertexCount() == 3);
    
    delete g;
    std::remove("test_graph.txt");
}