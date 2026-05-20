#include <catch2/catch_all.hpp>
#include "Vertex.h"

TEST_CASE("Vertex constructor and getId", "[Vertex]") {
    Vertex v("A");
    REQUIRE(v.getId() == "A");
}

TEST_CASE("Vertex setPosition and getX/getY", "[Vertex]") {
    Vertex v("A");
    v.setPosition(10.5, 20.3);
    REQUIRE(v.getX() == 10.5);
    REQUIRE(v.getY() == 20.3);
}

TEST_CASE("Vertex setColor and getColor", "[Vertex]") {
    Vertex v("A");
    v.setColor("#ff0000");
    REQUIRE(v.getColor() == "#ff0000");
}

TEST_CASE("Vertex setSize and getSize", "[Vertex]") {
    Vertex v("A");
    v.setSize(25);
    REQUIRE(v.getSize() == 25);
}

TEST_CASE("Vertex default values", "[Vertex]") {
    Vertex v("B");
    REQUIRE(v.getX() == 0);
    REQUIRE(v.getY() == 0);
    REQUIRE(v.getColor() == "#3498db");
    REQUIRE(v.getSize() == 30);
}

// НОВЫЕ ТЕСТЫ
TEST_CASE("Vertex negative coordinates", "[Vertex]") {
    Vertex v("A");
    v.setPosition(-100, -200);
    REQUIRE(v.getX() == -100);
    REQUIRE(v.getY() == -200);
}

TEST_CASE("Vertex zero coordinates", "[Vertex]") {
    Vertex v("A");
    v.setPosition(0, 0);
    REQUIRE(v.getX() == 0);
    REQUIRE(v.getY() == 0);
}

TEST_CASE("Vertex empty id", "[Vertex]") {
    Vertex v("");
    REQUIRE(v.getId() == "");
}

TEST_CASE("Vertex large size", "[Vertex]") {
    Vertex v("A");
    v.setSize(100);
    REQUIRE(v.getSize() == 100);
}

TEST_CASE("Vertex small size", "[Vertex]") {
    Vertex v("A");
    v.setSize(5);
    REQUIRE(v.getSize() == 5);
}