#include "MainWindow.h"
#include "GraphParser.h"
#include "SvgExporter.h" 
#include "SettingsDialog.h" 
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QSplitter>
#include <QSettings>
#include <QDir>
#include <QWheelEvent>
#include <set>

MainWindow::MainWindow(QWidget* parent) 
    : QWidget(parent), currentGraph(nullptr) {
    
    setWindowTitle("Визуализатор графов");
    resize(1200, 700);

    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    
    //Левая панель: ввод данных
    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    
    QLabel* label = new QLabel("Введите список смежности (формат: вершина: сосед1,сосед2,...):");
    leftLayout->addWidget(label);
    
    inputTextEdit = new QTextEdit();
    inputTextEdit->setPlaceholderText("Пример:\n1: 2,3\n2: 1,4\n3: 1,4,5\n4: 2,3\n5: 3");
    leftLayout->addWidget(inputTextEdit);
    
    // Кнопки
    QPushButton* parseButton = new QPushButton("Визуализировать");
    QPushButton* loadButton = new QPushButton("Загрузить из файла");
    QPushButton* exportButton = new QPushButton("Экспорт в SVG");
    QPushButton* settingsButton = new QPushButton("Настройки");
    
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(parseButton);
    buttonLayout->addWidget(loadButton);
    buttonLayout->addWidget(exportButton);
    leftLayout->addLayout(buttonLayout);
    buttonLayout->addWidget(settingsButton);
    
    statusLabel = new QLabel("Готов к работе");
    statusLabel->setStyleSheet("QLabel { color: gray; }");
    leftLayout->addWidget(statusLabel);
    
    leftLayout->addStretch();
    
    //Правая панель: визуализация графа
    QWidget* rightPanel = new QWidget();
    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    
    graphicsView = new QGraphicsView();
    graphicsView->setRenderHint(QPainter::Antialiasing);
    graphicsView->setBackgroundBrush(QBrush(Qt::white));
    graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    rightLayout->addWidget(graphicsView);
    graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse); 

    // Инициализация рендерера
    renderer = new GraphRenderer(this);
    renderer->setView(graphicsView);   // <-- Устанавливаем view
    renderer->setSceneSize(800, 600);

    // Инициализация компонентов
    layoutEngine = new LayoutEngine();
    layoutEngine->setWidth(800);
    layoutEngine->setHeight(600);
  
    // Создаём панель с кнопками масштабирования
    QHBoxLayout* zoomLayout = new QHBoxLayout();
    QPushButton* zoomInButton = new QPushButton("➕ Увеличить");
    QPushButton* zoomOutButton = new QPushButton("➖ Уменьшить");
    QPushButton* zoomResetButton = new QPushButton("Сброс");
    zoomLayout->addWidget(zoomInButton);
    zoomLayout->addWidget(zoomOutButton);
    zoomLayout->addWidget(zoomResetButton);

    rightLayout->addLayout(zoomLayout);
    rightLayout->addWidget(graphicsView);

    // Подключаем кнопки
    connect(zoomInButton, &QPushButton::clicked, [this]() {
        graphicsView->scale(1.2, 1.2);
    });
    connect(zoomOutButton, &QPushButton::clicked, [this]() {
        graphicsView->scale(0.8, 0.8);
    });
    connect(zoomResetButton, &QPushButton::clicked, [this]() {
        graphicsView->resetTransform();
    });

    // Добавляем панели в сплиттер
    splitter->addWidget(leftPanel);
    splitter->addWidget(rightPanel);
    splitter->setSizes({400, 800});
    
    // Главный layout
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(splitter);
    
    // Подключение сигналов
    connect(parseButton, &QPushButton::clicked, this, &MainWindow::onParseClicked);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadClicked);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::onExportClicked);
    connect(settingsButton, &QPushButton::clicked, this, &MainWindow::onSettingsClicked);
}

MainWindow::~MainWindow() {
    delete currentGraph;
    delete renderer;
    delete layoutEngine;
}

int countUniqueEdges(Graph* graph) {
    if (!graph) return 0;
    
    std::set<std::pair<std::string, std::string>> uniqueEdges;
    
    for (const auto& edge : graph->getEdges()) {
        Vertex* src = edge->getSource();
        Vertex* tgt = edge->getTarget();
        std::string srcId = src->getId();
        std::string tgtId = tgt->getId();
        
        // Для неориентированных рёбер сохраняем в каноническом виде (меньший id первым)
        if (!edge->isDirected()) {
            if (srcId > tgtId) {
                std::swap(srcId, tgtId);
            }
        }
        uniqueEdges.insert({srcId, tgtId});
    }
    
    return static_cast<int>(uniqueEdges.size());
}

void MainWindow::onParseClicked() {
    QString text = inputTextEdit->toPlainText();
    if (text.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите данные графа");
        return;
    }
    
    std::string errorMessage;
    delete currentGraph;
    currentGraph = GraphParser::parseFromText(text.toStdString(), errorMessage);
    
    if (currentGraph) {
        // Вычисляем расположение вершин
        layoutEngine->computeLayout(currentGraph);

        // Отрисовываем граф
        renderer->resetManualRadius();
        renderer->drawGraph(currentGraph);

        // Показываем статистику
        statusLabel->setText(QString("Граф загружен. Вершин: %1, Рёбер: %2")
            .arg(currentGraph->getVertexCount())
            .arg(countUniqueEdges(currentGraph)));  // <-- ИСПРАВЛЕНО: передаём currentGraph
        statusLabel->setStyleSheet("QLabel { color: green; }");

    } else {
        statusLabel->setText("Ошибка: " + QString::fromStdString(errorMessage));
        statusLabel->setStyleSheet("QLabel { color: red; }");
        QMessageBox::critical(this, "Ошибка", QString::fromStdString(errorMessage));
    }
}

void MainWindow::onLoadClicked() {
    QString filePath = QFileDialog::getOpenFileName(this, 
        "Выберите файл с графом", 
        QString(), 
        "Текстовые файлы (*.txt);;Все файлы (*)");
    
    if (filePath.isEmpty()) return;
    
    std::string errorMessage;
    delete currentGraph;
    currentGraph = GraphParser::parseFromFile(filePath.toStdString(), errorMessage);
    
    if (currentGraph) {
        // Показываем содержимое файла в текстовом поле
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QTextStream stream(&file);
            inputTextEdit->setPlainText(stream.readAll());
            file.close();
        }

        // Вычисляем расположение вершин
        layoutEngine->computeLayout(currentGraph);

        // Отрисовываем граф
        renderer->resetManualRadius(); 
        renderer->drawGraph(currentGraph);
        
        // Показываем статистику
        statusLabel->setText(QString("Граф загружен из файла. Вершин: %1, Рёбер: %2")
            .arg(currentGraph->getVertexCount())
            .arg(countUniqueEdges(currentGraph)));  // <-- ИСПРАВЛЕНО: вызываем функцию с currentGraph
        statusLabel->setStyleSheet("QLabel { color: green; }");
        
    } else {
        statusLabel->setText("Ошибка: " + QString::fromStdString(errorMessage));
        statusLabel->setStyleSheet("QLabel { color: red; }");
        QMessageBox::critical(this, "Ошибка", QString::fromStdString(errorMessage));
    }
}

void MainWindow::onExportClicked() {
    if (!currentGraph) {
        QMessageBox::warning(this, "Ошибка", "Сначала загрузите или визуализируйте граф");
        return;
    }
    
    QString filePath = QFileDialog::getSaveFileName(this,
        "Сохранить визуализацию в SVG",
        QDir::home().filePath("graph_visualization.svg"),
        "SVG файлы (*.svg);;Все файлы (*)");
    
    if (filePath.isEmpty()) return;
    
    SvgExporter exporter;
    exporter.setWidth(800);
    exporter.setHeight(600);
    
    if (exporter.exportGraph(currentGraph, filePath.toStdString())) {
        statusLabel->setText("Граф успешно экспортирован в " + filePath);
        statusLabel->setStyleSheet("QLabel { color: green; }");
        QMessageBox::information(this, "Успех", "Визуализация сохранена в SVG!");
    } else {
        statusLabel->setText("Ошибка при экспорте");
        statusLabel->setStyleSheet("QLabel { color: red; }");
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
    }
}

void MainWindow::onSettingsClicked() {
    SettingsDialog dialog(this);
    
    // Загружаем текущие настройки в диалог
    QSettings settings("GraphVisualizer", "Settings");
    dialog.setVertexColor(settings.value("vertexColor", QColor("#3498db")).value<QColor>());
    dialog.setEdgeColor(settings.value("edgeColor", QColor("#2c3e50")).value<QColor>());
    dialog.setVertexSize(settings.value("vertexSize", 25).toInt());
    
    if (dialog.exec() == QDialog::Accepted) {
        // Сохраняем настройки
        settings.setValue("vertexColor", dialog.getVertexColor());
        settings.setValue("edgeColor", dialog.getEdgeColor());
        settings.setValue("vertexSize", dialog.getVertexSize());
        
        // Применяем
        renderer->setVertexRadius(dialog.getVertexSize());
        renderer->setVertexColor(dialog.getVertexColor().name());
        renderer->setEdgeColor(dialog.getEdgeColor().name());
        
        if (currentGraph) {
            renderer->drawGraph(currentGraph);
        }
        
        statusLabel->setText("Настройки сохранены");
        statusLabel->setStyleSheet("QLabel { color: green; }");
    }
}

void MainWindow::wheelEvent(QWheelEvent* event) {
    if (graphicsView && graphicsView->underMouse()) {
        if (event->angleDelta().y() > 0) {
            graphicsView->scale(1.1, 1.1);
        } else {
            graphicsView->scale(0.9, 0.9);
        }
    }
}