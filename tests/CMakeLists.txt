cmake_minimum_required(VERSION 3.16)

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(Catch2)

add_executable(GraphVisualizerTests
    test_main.cpp
    test_vertex.cpp
    test_edge.cpp
    test_graph.cpp
    test_graph_parser.cpp
    test_layout_engine.cpp
    test_svg_exporter.cpp
    test_scenarios.cpp
    ${CMAKE_SOURCE_DIR}/src/Vertex.cpp
    ${CMAKE_SOURCE_DIR}/src/Edge.cpp
    ${CMAKE_SOURCE_DIR}/src/Graph.cpp
    ${CMAKE_SOURCE_DIR}/src/GraphParser.cpp
    ${CMAKE_SOURCE_DIR}/src/LayoutEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/SvgExporter.cpp
)

target_include_directories(GraphVisualizerTests PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(GraphVisualizerTests PRIVATE 
    Catch2::Catch2WithMain
)

include(CTest)
add_test(NAME GraphVisualizerTests COMMAND GraphVisualizerTests)
