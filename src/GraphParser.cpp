#include "GraphParser.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <regex>

std::vector<std::string> GraphParser::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        std::string trimmed = trim(token);
        if (!trimmed.empty()) {
            tokens.push_back(trimmed);
        }
    }
    return tokens;
}

std::string GraphParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

int GraphParser::extractWeight(const std::string& token) {
    std::regex weightRegex(R"(\((\d+)\))");
    std::smatch match;
    if (std::regex_search(token, match, weightRegex)) {
        return std::stoi(match[1]);
    }
    return 1;
}

bool GraphParser::isDirected(const std::string& token) {
    return token.find("->") != std::string::npos;
}

Edge* GraphParser::createEdge(Vertex* source, Vertex* target, bool isDirected, int weight) {
    if (isDirected && weight > 1) {
        return new DirectedWeightedEdge(source, target, weight);
    } else if (isDirected) {
        return new DirectedEdge(source, target, weight);
    } else if (weight > 1) {
        return new WeightedEdge(source, target, weight);
    } else {
        return new Edge(source, target, weight, false);
    }
}

std::string GraphParser::cleanToken(const std::string& token) {
    std::string result = token;
    size_t arrowPos = result.find("->");
    if (arrowPos != std::string::npos) {
        result = result.substr(arrowPos + 2);
    }
    size_t parenPos = result.find('(');
    if (parenPos != std::string::npos) {
        result = result.substr(0, parenPos);
    }
    return trim(result);
}

bool GraphParser::parseLine(const std::string& line, std::string& vertexId, 
                            std::vector<std::string>& neighbors,
                            std::vector<bool>& directed,
                            std::vector<int>& weights) {
    size_t colonPos = line.find(':');
    if (colonPos == std::string::npos) {
        return false;
    }
    
    vertexId = trim(line.substr(0, colonPos));
    std::string neighborsStr = trim(line.substr(colonPos + 1));
    
    if (!neighborsStr.empty()) {
        std::vector<std::string> tokens = split(neighborsStr, ',');
        for (const auto& token : tokens) {
            neighbors.push_back(cleanToken(token));
            directed.push_back(isDirected(token));
            weights.push_back(extractWeight(token));
        }
    }
    
    return true;
}

Graph* GraphParser::parseFromFile(const std::string& filePath, std::string& errorMessage) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        errorMessage = "Не удалось открыть файл: " + filePath;
        return nullptr;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return parseFromText(buffer.str(), errorMessage, false);
}

Graph* GraphParser::parseFromText(const std::string& text, std::string& errorMessage, bool isManualInput) {
    Graph* graph = new Graph();
    std::stringstream ss(text);
    std::string line;
    int lineNumber = 0;
    int vertexCount = 0;
    
    while (std::getline(ss, line)) {
        lineNumber++;
        
        if (trim(line).empty()) {
            continue;
        }
        
        std::string vertexId;
        std::vector<std::string> neighbors;
        std::vector<bool> directed;
        std::vector<int> weights;
        
        if (!parseLine(line, vertexId, neighbors, directed, weights)) {
            errorMessage = "Ошибка формата в строке " + std::to_string(lineNumber);
            delete graph;
            return nullptr;
        }
        
        if (!graph->hasVertex(vertexId)) {
            graph->addVertex(vertexId);
            vertexCount++;
        }
        
        Vertex* source = graph->getVertex(vertexId);
        
        for (size_t i = 0; i < neighbors.size(); ++i) {
            const std::string& neighborId = neighbors[i];
            bool isDirectedEdge = directed[i];
            int weight = weights[i];
            
            if (!graph->hasVertex(neighborId)) {
                graph->addVertex(neighborId);
                vertexCount++;
            }
            Vertex* target = graph->getVertex(neighborId);
            
            bool edgeExists = false;
            for (const auto& existingEdge : graph->getEdges()) {
                if (existingEdge->getSource() == source && 
                    existingEdge->getTarget() == target) {
                    edgeExists = true;
                    break;
                }
            }
            
            if (!edgeExists) {
                Edge* newEdge = createEdge(source, target, isDirectedEdge, weight);
                graph->addExistingEdge(newEdge);
            }
            
            if (!isDirectedEdge) {
                bool reverseEdgeExists = false;
                for (const auto& existingEdge : graph->getEdges()) {
                    if (existingEdge->getSource() == target && 
                        existingEdge->getTarget() == source) {
                        reverseEdgeExists = true;
                        break;
                    }
                }
                
                if (!reverseEdgeExists) {
                    Edge* reverseEdge = createEdge(target, source, false, weight);
                    graph->addExistingEdge(reverseEdge);
                }
            }
        }
    }
    
    if (isManualInput && vertexCount > 10) {
        errorMessage = "Превышено максимальное количество вершин (10). " + 
                       std::to_string(vertexCount) + " вершин(ы) обнаружено.";
        delete graph;
        return nullptr;
    }
    
    if (graph->getVertexCount() == 0) {
        errorMessage = "Файл не содержит данных о графе";
        delete graph;
        return nullptr;
    }
    
    errorMessage = "";
    return graph;
}