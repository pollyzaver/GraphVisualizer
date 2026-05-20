#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QTextEdit>
#include <QLabel>
#include <QGraphicsView>
#include "Graph.h"
#include "GraphRenderer.h"
#include "LayoutEngine.h"
#include "SvgExporter.h"
#include "SettingsDialog.h"

class MainWindow : public QWidget {
    Q_OBJECT

private:
    QTextEdit* inputTextEdit;
    QLabel* statusLabel;
    QGraphicsView* graphicsView;
    Graph* currentGraph;
    GraphRenderer* renderer;
    LayoutEngine* layoutEngine;

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void wheelEvent(QWheelEvent* event) override;

private slots:
    void onParseClicked();
    void onLoadClicked();
    void onExportClicked();
    void onSettingsClicked();
};

#endif // MAINWINDOW_H