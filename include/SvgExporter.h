#ifndef SVGEXPORTER_H
#define SVGEXPORTER_H

#include <string>
#include "Graph.h"

class SvgExporter {
public:
    SvgExporter();
    ~SvgExporter();
    
    bool exportGraph(Graph* graph, const std::string& filePath);
    
    void setWidth(int w);
    void setHeight(int h);
    void setBackgroundColor(const std::string& color);
    
private:
    int width;
    int height;
    std::string backgroundColor;
    
    std::string generateSvgContent(Graph* graph);
    std::string escapeXml(const std::string& str);
};

#endif // SVGEXPORTER_H