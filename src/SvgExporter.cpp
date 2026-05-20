#include "SvgExporter.h"
#include <fstream>
#include <sstream>
#include <cmath>

SvgExporter::SvgExporter() 
    : width(800), height(600), backgroundColor("#ffffff") {}

SvgExporter::~SvgExporter() {}

void SvgExporter::setWidth(int w) {
    width = w;
}

void SvgExporter::setHeight(int h) {
    height = h;
}

void SvgExporter::setBackgroundColor(const std::string& color) {
    backgroundColor = color;
}

std::string SvgExporter::escapeXml(const std::string& str) {
    std::string result;
    for (char c : str) {
        switch (c) {
            case '&': result += "&amp;"; break;
            case '<': result += "&lt;"; break;
            case '>': result += "&gt;"; break;
            case '"': result += "&quot;"; break;
            case '\'': result += "&apos;"; break;
            default: result += c; break;
        }
    }
    return result;
}

std::string SvgExporter::generateSvgContent(Graph* graph) {
    if (!graph) return "";
    
    std::stringstream svg;
    
    // Заголовок SVG
    svg << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\"\n";
    svg << "     width=\"" << width << "\" height=\"" << height << "\"\n";
    svg << "     viewBox=\"0 0 " << width << " " << height << "\">\n";
    
    // Фон
    svg << "<rect width=\"100%\" height=\"100%\" fill=\"" << backgroundColor << "\"/>\n";
    
    // Рисуем рёбра (сначала, чтобы вершины были поверх)
    for (const auto& edge : graph->getEdges()) {
        Vertex* source = edge->getSource();
        Vertex* target = edge->getTarget();
        
        double x1 = source->getX();
        double y1 = source->getY();
        double x2 = target->getX();
        double y2 = target->getY();
        
        // Вычисляем точки на границе кругов вершин
        double dx = x2 - x1;
        double dy = y2 - y1;
        double angle = atan2(dy, dx);
        double r = 20; // радиус вершины
        
        double startX = x1 + cos(angle) * r;
        double startY = y1 + sin(angle) * r;
        double endX = x2 - cos(angle) * r;
        double endY = y2 - sin(angle) * r;
        
        // Рисуем линию ребра
        svg << "<line x1=\"" << startX << "\" y1=\"" << startY 
            << "\" x2=\"" << endX << "\" y2=\"" << endY 
            << "\" stroke=\"#2c3e50\" stroke-width=\"2\"";
        
        // Добавляем стрелку для ориентированных рёбер
        if (edge->isDirected()) {
            svg << " marker-end=\"url(#arrowhead)\"";
        }
        svg << "/>\n";
        
        // Рисуем вес ребра
        if (edge->getWeight() > 1) {
            double midX = (startX + endX) / 2;
            double midY = (startY + endY) / 2;
            svg << "<text x=\"" << midX << "\" y=\"" << midY - 5 
                << "\" fill=\"#e74c3c\" font-size=\"12\" text-anchor=\"middle\">"
                << edge->getWeight() << "</text>\n";
        }
    }
    
    // Определяем стрелку для маркера
    svg << "<defs>\n";
    svg << "  <marker id=\"arrowhead\" markerWidth=\"10\" markerHeight=\"7\"\n";
    svg << "          refX=\"9\" refY=\"3.5\" orient=\"auto\">\n";
    svg << "    <polygon points=\"0 0, 10 3.5, 0 7\" fill=\"#2c3e50\"/>\n";
    svg << "  </marker>\n";
    svg << "</defs>\n";
    
    // Рисуем вершины
    for (const auto& vertex : graph->getVertices()) {
        double x = vertex->getX();
        double y = vertex->getY();
        double r = 20;
        
        svg << "<circle cx=\"" << x << "\" cy=\"" << y << "\" r=\"" << r 
            << "\" fill=\"#3498db\" stroke=\"#2980b9\" stroke-width=\"2\"/>\n";
        
        // ID вершины
        svg << "<text x=\"" << x << "\" y=\"" << y + 5 
            << "\" fill=\"#ffffff\" font-size=\"14\" font-weight=\"bold\" text-anchor=\"middle\">"
            << escapeXml(vertex->getId()) << "</text>\n";
    }
    
    svg << "</svg>";
    
    return svg.str();
}

bool SvgExporter::exportGraph(Graph* graph, const std::string& filePath) {
    if (!graph) return false;
    
    std::string content = generateSvgContent(graph);
    if (content.empty()) return false;
    
    std::ofstream file(filePath);
    if (!file.is_open()) return false;
    
    file << content;
    file.close();
    
    return true;
}