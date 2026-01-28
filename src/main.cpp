#include <QApplication>
#include <QStyleFactory>
#include <QIcon>
#include "ui/MainWindow.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // Set application info
    app.setApplicationName("Calla");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("Calla");
    app.setOrganizationDomain("calla.app");

    // Set application icon
    app.setWindowIcon(QIcon(":/icon.png"));

    // Use Fusion style for consistent look across platforms
    app.setStyle(QStyleFactory::create("Fusion"));

    // Set dark palette - matching the reference image exactly
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(26, 26, 26));           // #1a1a1a - very dark bg
    darkPalette.setColor(QPalette::WindowText, QColor(200, 200, 200));    // Light gray text
    darkPalette.setColor(QPalette::Base, QColor(28, 30, 32));             // #1c1e20 - darker base
    darkPalette.setColor(QPalette::AlternateBase, QColor(32, 34, 36));    // Slightly lighter alternate
    darkPalette.setColor(QPalette::ToolTipBase, QColor(30, 30, 30));
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, QColor(200, 200, 200));
    darkPalette.setColor(QPalette::Button, QColor(40, 42, 44));           // Button background
    darkPalette.setColor(QPalette::ButtonText, QColor(180, 180, 180));
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(74, 158, 255));           // #4a9eff - blue accent
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));      // #2a82da - selection blue
    darkPalette.setColor(QPalette::HighlightedText, Qt::white);
    darkPalette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(100, 100, 100));
    darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(100, 100, 100));
    darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(100, 100, 100));

    app.setPalette(darkPalette);

    // Set comprehensive stylesheet matching the reference image
    app.setStyleSheet(R"(
        /* Global font settings */
        * {
            font-family: "Segoe UI", "Arial", sans-serif;
        }

        /* Tooltips */
        QToolTip {
            color: #ffffff;
            background-color: #2a2a2a;
            border: 1px solid #4a9eff;
            padding: 4px;
        }

        /* Main window background */
        QMainWindow {
            background-color: #1a1a1a;
        }

        /* Progress slider - horizontal */
        QSlider::groove:horizontal {
            border: none;
            height: 6px;
            background: #2a2c2e;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            background: #4a9eff;
            border: none;
            width: 12px;
            height: 12px;
            margin: -3px 0;
            border-radius: 6px;
        }
        QSlider::handle:horizontal:hover {
            background: #5aafff;
        }
        QSlider::sub-page:horizontal {
            background: #2a82da;
            border-radius: 3px;
        }
        QSlider::add-page:horizontal {
            background: #2a2c2e;
            border-radius: 3px;
        }

        /* Default button style */
        QPushButton {
            background-color: #2a2c2e;
            border: 1px solid #3a3c3e;
            border-radius: 3px;
            color: #c8c8c8;
            padding: 5px 10px;
        }
        QPushButton:hover {
            background-color: #3a3c3e;
            border-color: #4a4c4e;
        }
        QPushButton:pressed {
            background-color: #2a82da;
        }
        QPushButton:flat {
            border: none;
            background: transparent;
        }
        QPushButton:flat:hover {
            background-color: rgba(74, 158, 255, 0.2);
        }

        /* List widget */
        QListWidget {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            border-radius: 3px;
            color: #c8c8c8;
            outline: none;
        }
        QListWidget::item {
            padding: 5px 8px;
            border: none;
        }
        QListWidget::item:selected {
            background-color: #2a82da;
            color: #ffffff;
        }
        QListWidget::item:hover:!selected {
            background-color: #2a2c2e;
        }

        /* Line edit / Search box */
        QLineEdit {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            border-radius: 3px;
            color: #c8c8c8;
            padding: 6px 10px;
            selection-background-color: #2a82da;
        }
        QLineEdit:focus {
            border-color: #4a9eff;
        }
        QLineEdit::placeholder {
            color: #666;
        }

        /* Combo box */
        QComboBox {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            border-radius: 3px;
            color: #c8c8c8;
            padding: 5px 10px;
            min-height: 20px;
        }
        QComboBox:hover {
            border-color: #4a9eff;
        }
        QComboBox::drop-down {
            border: none;
            width: 20px;
        }
        QComboBox::down-arrow {
            width: 10px;
            height: 10px;
        }
        QComboBox QAbstractItemView {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            selection-background-color: #2a82da;
            color: #c8c8c8;
        }

        /* Menu bar */
        QMenuBar {
            background-color: #1a1a1a;
            color: #c8c8c8;
            border: none;
            spacing: 0px;
        }
        QMenuBar::item {
            background: transparent;
            padding: 6px 12px;
        }
        QMenuBar::item:selected {
            background-color: #2a2c2e;
        }
        QMenuBar::item:pressed {
            background-color: #2a82da;
        }

        /* Menu */
        QMenu {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            color: #c8c8c8;
            padding: 5px;
        }
        QMenu::item {
            padding: 6px 25px 6px 20px;
            border-radius: 2px;
        }
        QMenu::item:selected {
            background-color: #2a82da;
        }
        QMenu::separator {
            height: 1px;
            background: #2a3a4a;
            margin: 5px 10px;
        }

        /* Status bar */
        QStatusBar {
            background-color: #1a1a1a;
            color: #888;
            border-top: 1px solid #2a3a4a;
        }

        /* Scroll bars */
        QScrollBar:vertical {
            background: #1c1e20;
            width: 10px;
            border: none;
        }
        QScrollBar::handle:vertical {
            background: #3a3c3e;
            border-radius: 5px;
            min-height: 30px;
        }
        QScrollBar::handle:vertical:hover {
            background: #4a4c4e;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: none;
        }

        QScrollBar:horizontal {
            background: #1c1e20;
            height: 10px;
            border: none;
        }
        QScrollBar::handle:horizontal {
            background: #3a3c3e;
            border-radius: 5px;
            min-width: 30px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #4a4c4e;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0px;
        }
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
            background: none;
        }
    )");

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    Q_UNUSED(hInstance);
    Q_UNUSED(hPrevInstance);
    Q_UNUSED(lpCmdLine);
    Q_UNUSED(nCmdShow);
    return main(__argc, __argv);
}
#endif
