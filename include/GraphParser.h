#ifndef GRAPHPARSER_H
#define GRAPHPARSER_H

#include <string>
#include <vector>
#include "Graph.h"

class GraphParser {
public:
    static Graph* parseFromFile(const std::string& filePath, std::string& errorMessage);
    static Graph* parseFromText(const std::string& text, std::string& errorMessage, bool isManualInput = true);
    
private:
    static Edge* createEdge(Vertex* source, Vertex* target, bool isDirected, int weight);
    static std::vector<std::string> split(const std::string& str, char delimiter);
    static std::string trim(const std::string& str);
    static bool parseLine(const std::string& line, std::string& vertexId, 
                          std::vector<std::string>& neighbors,
                          std::vector<bool>& directed,
                          std::vector<int>& weights);
    static int extractWeight(const std::string& token);
    static bool isDirected(const std::string& token);
    static std::string cleanToken(const std::string& token);
};

#endif // GRAPHPARSER_H