#ifndef VISUALIZATIONSWIDGET_H
#define VISUALIZATIONSWIDGET_H

#include <QWidget>
#include <QColor>
#include <QPushButton>
#include <QLabel>
#include <QSlider>
#include <QCheckBox>

class VisualizationsWidget : public QWidget {
    Q_OBJECT

public:
    explicit VisualizationsWidget(QWidget* parent = nullptr);

    QColor accentColor() const { return m_accentColor; }
    QColor backgroundColor() const { return m_backgroundColor; }
    QColor textColor() const { return m_textColor; }
    QColor borderColor() const { return m_borderColor; }
    int grainIntensity() const { return m_grainIntensity; }
    bool grainEnabled() const { return m_grainEnabled; }

signals:
    void accentColorChanged(const QColor& color);
    void backgroundColorChanged(const QColor& color);
    void textColorChanged(const QColor& color);
    void borderColorChanged(const QColor& color);
    void grainIntensityChanged(int intensity);
    void grainEnabledChanged(bool enabled);
    void resetRequested();

private slots:
    void onAccentColorClicked();
    void onBackgroundColorClicked();
    void onTextColorClicked();
    void onBorderColorClicked();
    void onGrainSliderChanged(int value);
    void onGrainCheckboxChanged(bool checked);
    void onResetClicked();

private:
    void setupUi();
    void updateColorButton(QPushButton* btn, const QColor& color);
    QColor pickColor(const QColor& initial, const QString& title);

    QPushButton* m_accentColorBtn;
    QPushButton* m_backgroundColorBtn;
    QPushButton* m_textColorBtn;
    QPushButton* m_borderColorBtn;
    QSlider* m_grainSlider;
    QLabel* m_grainValueLabel;
    QCheckBox* m_grainCheckbox;
    QPushButton* m_resetBtn;

    QColor m_accentColor;
    QColor m_backgroundColor;
    QColor m_textColor;
    QColor m_borderColor;
    int m_grainIntensity;
    bool m_grainEnabled;
};

#endif // VISUALIZATIONSWIDGET_H
