#include "SettingsDialog.h"

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent), m_vertexColor("#3498db"), m_edgeColor("#2c3e50"), m_vertexSize(20) {
    
    setWindowTitle("Настройки визуализации");
    setMinimumWidth(350);
    setModal(true);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Цвет вершин
    QHBoxLayout* vertexColorLayout = new QHBoxLayout();
    vertexColorLayout->addWidget(new QLabel("Цвет вершин:"));
    
    vertexColorPreview = new QLabel();
    vertexColorPreview->setFixedSize(40, 25);
    vertexColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_vertexColor.name()));
    vertexColorLayout->addWidget(vertexColorPreview);
    
    vertexColorButton = new QPushButton("Выбрать");
    vertexColorLayout->addWidget(vertexColorButton);
    mainLayout->addLayout(vertexColorLayout);
    
    // Цвет рёбер
    QHBoxLayout* edgeColorLayout = new QHBoxLayout();
    edgeColorLayout->addWidget(new QLabel("Цвет рёбер:"));
    
    edgeColorPreview = new QLabel();
    edgeColorPreview->setFixedSize(40, 25);
    edgeColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_edgeColor.name()));
    edgeColorLayout->addWidget(edgeColorPreview);
    
    edgeColorButton = new QPushButton("Выбрать");
    edgeColorLayout->addWidget(edgeColorButton);
    mainLayout->addLayout(edgeColorLayout);
    
    // Размер вершин
    QHBoxLayout* sizeLayout = new QHBoxLayout();
    sizeLayout->addWidget(new QLabel("Размер вершин:"));
    vertexSizeSpinBox = new QSpinBox();
    vertexSizeSpinBox->setRange(10, 50);
    vertexSizeSpinBox->setValue(m_vertexSize);
    sizeLayout->addWidget(vertexSizeSpinBox);
    mainLayout->addLayout(sizeLayout);
    
    // Кнопки OK/Cancel
    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    mainLayout->addWidget(buttonBox);
    
    // Подключения
    connect(vertexColorButton, &QPushButton::clicked, this, &SettingsDialog::onVertexColorClicked);
    connect(edgeColorButton, &QPushButton::clicked, this, &SettingsDialog::onEdgeColorClicked);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

SettingsDialog::~SettingsDialog() {}

void SettingsDialog::onVertexColorClicked() {
    QColor color = QColorDialog::getColor(m_vertexColor, this, "Выберите цвет вершин");
    if (color.isValid()) {
        m_vertexColor = color;
        vertexColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_vertexColor.name()));
    }
}

void SettingsDialog::onEdgeColorClicked() {
    QColor color = QColorDialog::getColor(m_edgeColor, this, "Выберите цвет рёбер");
    if (color.isValid()) {
        m_edgeColor = color;
        edgeColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_edgeColor.name()));
    }
}

QColor SettingsDialog::getVertexColor() const {
    return m_vertexColor;
}

QColor SettingsDialog::getEdgeColor() const {
    return m_edgeColor;
}

int SettingsDialog::getVertexSize() const {
    return vertexSizeSpinBox->value();
}

void SettingsDialog::setVertexColor(const QColor& color) {
    m_vertexColor = color;
    vertexColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_vertexColor.name()));
}

void SettingsDialog::setEdgeColor(const QColor& color) {
    m_edgeColor = color;
    edgeColorPreview->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(m_edgeColor.name()));
}

void SettingsDialog::setVertexSize(int size) {
    m_vertexSize = size;
    vertexSizeSpinBox->setValue(size);
}