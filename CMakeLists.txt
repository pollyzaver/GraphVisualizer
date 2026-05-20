cmake_minimum_required(VERSION 3.16)

project(GraphVisualizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Включаем автоматическую обработку Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/qt")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)
# Явно указываем заголовочные файлы (чтобы moc их обработал)
set(HEADERS
    include/MainWindow.h
    include/Graph.h
    include/Vertex.h
    include/Edge.h
    include/GraphParser.h
    include/LayoutEngine.h
    include/GraphRenderer.h
    include/SvgExporter.h
    include/SettingsDialog.h 
)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Graph.cpp
    src/Vertex.cpp
    src/Edge.cpp
    src/GraphParser.cpp
    src/LayoutEngine.cpp
    src/GraphRenderer.cpp
    src/SvgExporter.cpp
    src/SettingsDialog.cpp 
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
    Qt6::Gui
)

# ========== ТЕСТЫ ==========
enable_testing()
add_subdirectory(tests)