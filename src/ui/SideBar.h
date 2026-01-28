#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>

class SideBar : public QWidget {
    Q_OBJECT

public:
    explicit SideBar(QWidget* parent = nullptr);

    void setActiveButton(int index);

signals:
    void buttonClicked(int index);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void setupButton(QPushButton* btn, const QString& iconPath, const QString& tooltip, bool isActive = false);
    void updateButtonStyles();

    QPushButton* m_faceButton;
    QPushButton* m_musicButton;
    QPushButton* m_listButton;

    QVector<QPushButton*> m_buttons;
    int m_activeIndex;
};

#endif // SIDEBAR_H
