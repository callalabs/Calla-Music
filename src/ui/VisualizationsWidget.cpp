#include "VisualizationsWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QColorDialog>
#include <QLabel>

VisualizationsWidget::VisualizationsWidget(QWidget* parent)
    : QWidget(parent)
    , m_accentColor("#4a9eff")
    , m_backgroundColor("#1c1e20")
    , m_textColor("#c8c8c8")
    , m_borderColor("#0a4a6a")
    , m_grainIntensity(15)
    , m_grainEnabled(true)
{
    setupUi();
}

void VisualizationsWidget::setupUi() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(15);

    // Title
    QLabel* titleLabel = new QLabel("Appearance Customization", this);
    titleLabel->setStyleSheet(R"(
        QLabel {
            color: #4a9eff;
            font-size: 14px;
            font-weight: bold;
            background: transparent;
        }
    )");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Colors Group
    QGroupBox* colorsGroup = new QGroupBox("Colors", this);
    colorsGroup->setStyleSheet(R"(
        QGroupBox {
            color: #888;
            font-size: 11px;
            font-weight: bold;
            border: 1px solid #333;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 10px;
            background: transparent;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px;
        }
    )");

    QVBoxLayout* colorsLayout = new QVBoxLayout(colorsGroup);
    colorsLayout->setSpacing(8);

    // Accent Color
    QHBoxLayout* accentRow = new QHBoxLayout();
    QLabel* accentLabel = new QLabel("Accent Color:", this);
    accentLabel->setStyleSheet("color: #888; font-size: 10px; background: transparent;");
    accentLabel->setFixedWidth(100);
    m_accentColorBtn = new QPushButton(this);
    m_accentColorBtn->setFixedSize(60, 24);
    m_accentColorBtn->setCursor(Qt::PointingHandCursor);
    updateColorButton(m_accentColorBtn, m_accentColor);
    connect(m_accentColorBtn, &QPushButton::clicked, this, &VisualizationsWidget::onAccentColorClicked);
    accentRow->addWidget(accentLabel);
    accentRow->addWidget(m_accentColorBtn);
    accentRow->addStretch();
    colorsLayout->addLayout(accentRow);

    // Background Color
    QHBoxLayout* bgRow = new QHBoxLayout();
    QLabel* bgLabel = new QLabel("Background:", this);
    bgLabel->setStyleSheet("color: #888; font-size: 10px; background: transparent;");
    bgLabel->setFixedWidth(100);
    m_backgroundColorBtn = new QPushButton(this);
    m_backgroundColorBtn->setFixedSize(60, 24);
    m_backgroundColorBtn->setCursor(Qt::PointingHandCursor);
    updateColorButton(m_backgroundColorBtn, m_backgroundColor);
    connect(m_backgroundColorBtn, &QPushButton::clicked, this, &VisualizationsWidget::onBackgroundColorClicked);
    bgRow->addWidget(bgLabel);
    bgRow->addWidget(m_backgroundColorBtn);
    bgRow->addStretch();
    colorsLayout->addLayout(bgRow);

    // Text Color
    QHBoxLayout* textRow = new QHBoxLayout();
    QLabel* textLabel = new QLabel("Text Color:", this);
    textLabel->setStyleSheet("color: #888; font-size: 10px; background: transparent;");
    textLabel->setFixedWidth(100);
    m_textColorBtn = new QPushButton(this);
    m_textColorBtn->setFixedSize(60, 24);
    m_textColorBtn->setCursor(Qt::PointingHandCursor);
    updateColorButton(m_textColorBtn, m_textColor);
    connect(m_textColorBtn, &QPushButton::clicked, this, &VisualizationsWidget::onTextColorClicked);
    textRow->addWidget(textLabel);
    textRow->addWidget(m_textColorBtn);
    textRow->addStretch();
    colorsLayout->addLayout(textRow);

    // Border Color
    QHBoxLayout* borderRow = new QHBoxLayout();
    QLabel* borderLabel = new QLabel("Border Color:", this);
    borderLabel->setStyleSheet("color: #888; font-size: 10px; background: transparent;");
    borderLabel->setFixedWidth(100);
    m_borderColorBtn = new QPushButton(this);
    m_borderColorBtn->setFixedSize(60, 24);
    m_borderColorBtn->setCursor(Qt::PointingHandCursor);
    updateColorButton(m_borderColorBtn, m_borderColor);
    connect(m_borderColorBtn, &QPushButton::clicked, this, &VisualizationsWidget::onBorderColorClicked);
    borderRow->addWidget(borderLabel);
    borderRow->addWidget(m_borderColorBtn);
    borderRow->addStretch();
    colorsLayout->addLayout(borderRow);

    mainLayout->addWidget(colorsGroup);

    // Effects Group
    QGroupBox* effectsGroup = new QGroupBox("Effects", this);
    effectsGroup->setStyleSheet(R"(
        QGroupBox {
            color: #888;
            font-size: 11px;
            font-weight: bold;
            border: 1px solid #333;
            border-radius: 5px;
            margin-top: 10px;
            padding-top: 10px;
            background: transparent;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px;
        }
    )");

    QVBoxLayout* effectsLayout = new QVBoxLayout(effectsGroup);
    effectsLayout->setSpacing(8);

    // Grain Enable
    m_grainCheckbox = new QCheckBox("Enable Film Grain", this);
    m_grainCheckbox->setChecked(m_grainEnabled);
    m_grainCheckbox->setStyleSheet(R"(
        QCheckBox {
            color: #888;
            font-size: 10px;
            background: transparent;
        }
        QCheckBox::indicator {
            width: 14px;
            height: 14px;
            border: 1px solid #444;
            border-radius: 3px;
            background: #252729;
        }
        QCheckBox::indicator:checked {
            background: #4a9eff;
            border-color: #4a9eff;
        }
        QCheckBox::indicator:hover {
            border-color: #4a9eff;
        }
    )");
    connect(m_grainCheckbox, &QCheckBox::toggled, this, &VisualizationsWidget::onGrainCheckboxChanged);
    effectsLayout->addWidget(m_grainCheckbox);

    // Grain Intensity
    QHBoxLayout* grainRow = new QHBoxLayout();
    QLabel* grainLabel = new QLabel("Grain Intensity:", this);
    grainLabel->setStyleSheet("color: #888; font-size: 10px; background: transparent;");
    grainLabel->setFixedWidth(100);

    m_grainSlider = new QSlider(Qt::Horizontal, this);
    m_grainSlider->setRange(0, 50);
    m_grainSlider->setValue(m_grainIntensity);
    m_grainSlider->setStyleSheet(R"(
        QSlider::groove:horizontal {
            border: none;
            height: 4px;
            background: #333;
            border-radius: 2px;
        }
        QSlider::handle:horizontal {
            background: #4a9eff;
            border: none;
            width: 12px;
            height: 12px;
            margin: -4px 0;
            border-radius: 6px;
        }
        QSlider::handle:horizontal:hover {
            background: #6abfff;
        }
        QSlider::sub-page:horizontal {
            background: #2a82da;
            border-radius: 2px;
        }
    )");
    connect(m_grainSlider, &QSlider::valueChanged, this, &VisualizationsWidget::onGrainSliderChanged);

    m_grainValueLabel = new QLabel(QString("%1%").arg(m_grainIntensity), this);
    m_grainValueLabel->setStyleSheet("color: #4a9eff; font-size: 10px; background: transparent;");
    m_grainValueLabel->setFixedWidth(30);

    grainRow->addWidget(grainLabel);
    grainRow->addWidget(m_grainSlider, 1);
    grainRow->addWidget(m_grainValueLabel);
    effectsLayout->addLayout(grainRow);

    mainLayout->addWidget(effectsGroup);

    // Reset Button
    m_resetBtn = new QPushButton("Reset to Defaults", this);
    m_resetBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 5px;
            color: #888;
            padding: 8px 15px;
            font-size: 10px;
        }
        QPushButton:hover {
            background-color: #333;
            border-color: #4a9eff;
            color: #fff;
        }
    )");
    m_resetBtn->setCursor(Qt::PointingHandCursor);
    connect(m_resetBtn, &QPushButton::clicked, this, &VisualizationsWidget::onResetClicked);
    mainLayout->addWidget(m_resetBtn);

    mainLayout->addStretch();
}

void VisualizationsWidget::updateColorButton(QPushButton* btn, const QColor& color) {
    btn->setStyleSheet(QString(R"(
        QPushButton {
            background-color: %1;
            border: 2px solid #444;
            border-radius: 4px;
        }
        QPushButton:hover {
            border-color: #4a9eff;
        }
    )").arg(color.name()));
}

QColor VisualizationsWidget::pickColor(const QColor& initial, const QString& title) {
    QColorDialog dialog(initial, this);
    dialog.setWindowTitle(title);
    dialog.setStyleSheet(R"(
        QColorDialog {
            background-color: #1c1e20;
        }
    )");

    if (dialog.exec() == QDialog::Accepted) {
        return dialog.currentColor();
    }
    return initial;
}

void VisualizationsWidget::onAccentColorClicked() {
    QColor newColor = pickColor(m_accentColor, "Select Accent Color");
    if (newColor != m_accentColor) {
        m_accentColor = newColor;
        updateColorButton(m_accentColorBtn, m_accentColor);
        emit accentColorChanged(m_accentColor);
    }
}

void VisualizationsWidget::onBackgroundColorClicked() {
    QColor newColor = pickColor(m_backgroundColor, "Select Background Color");
    if (newColor != m_backgroundColor) {
        m_backgroundColor = newColor;
        updateColorButton(m_backgroundColorBtn, m_backgroundColor);
        emit backgroundColorChanged(m_backgroundColor);
    }
}

void VisualizationsWidget::onTextColorClicked() {
    QColor newColor = pickColor(m_textColor, "Select Text Color");
    if (newColor != m_textColor) {
        m_textColor = newColor;
        updateColorButton(m_textColorBtn, m_textColor);
        emit textColorChanged(m_textColor);
    }
}

void VisualizationsWidget::onBorderColorClicked() {
    QColor newColor = pickColor(m_borderColor, "Select Border Color");
    if (newColor != m_borderColor) {
        m_borderColor = newColor;
        updateColorButton(m_borderColorBtn, m_borderColor);
        emit borderColorChanged(m_borderColor);
    }
}

void VisualizationsWidget::onGrainSliderChanged(int value) {
    m_grainIntensity = value;
    m_grainValueLabel->setText(QString("%1%").arg(value));
    emit grainIntensityChanged(value);
}

void VisualizationsWidget::onGrainCheckboxChanged(bool checked) {
    m_grainEnabled = checked;
    m_grainSlider->setEnabled(checked);
    emit grainEnabledChanged(checked);
}

void VisualizationsWidget::onResetClicked() {
    m_accentColor = QColor("#4a9eff");
    m_backgroundColor = QColor("#1c1e20");
    m_textColor = QColor("#c8c8c8");
    m_borderColor = QColor("#0a4a6a");
    m_grainIntensity = 15;
    m_grainEnabled = true;

    updateColorButton(m_accentColorBtn, m_accentColor);
    updateColorButton(m_backgroundColorBtn, m_backgroundColor);
    updateColorButton(m_textColorBtn, m_textColor);
    updateColorButton(m_borderColorBtn, m_borderColor);
    m_grainSlider->setValue(m_grainIntensity);
    m_grainCheckbox->setChecked(m_grainEnabled);

    emit resetRequested();
}
