#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QColor>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QColorDialog>
#include <QDialogButtonBox>

class SettingsDialog : public QDialog {
    Q_OBJECT

private:
    QPushButton* vertexColorButton;
    QPushButton* edgeColorButton;
    QSpinBox* vertexSizeSpinBox;
    QLabel* vertexColorPreview;
    QLabel* edgeColorPreview;
    
    QColor m_vertexColor;
    QColor m_edgeColor;
    int m_vertexSize;
    
public:
    SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog();
    
    QColor getVertexColor() const;
    QColor getEdgeColor() const;
    int getVertexSize() const;
    void setVertexColor(const QColor& color);
    void setEdgeColor(const QColor& color);
    void setVertexSize(int size);
    
private slots:
    void onVertexColorClicked();
    void onEdgeColorClicked();
};

#endif // SETTINGSDIALOG_H