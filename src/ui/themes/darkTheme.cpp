#include "src/ui/mainWindow.h"

void mainWindow::styleSheetDark(bool isDarkMode) {
    if (!isDarkMode) return;
    this->setStyleSheet(R"(
        #myMainWindow {
            background-color: #0b0b0b;
        }
        QWidget#rootContainer, QWidget#libraryPage, QStackedWidget#tabs {
            background-color: #0b0b0b;
        }
        #panel {
            background-color: #171717;
            border-right: 1px solid #303030;
        }
        QMenuBar {
            background-color: #171717;
            color: #d4d4d4;
            border-bottom: 1px solid #303030;
            padding: 4px 8px;
        }
        QMenuBar::item {
            padding: 7px 12px;
            border-radius: 6px;
            background: transparent;
        }
        QMenuBar::item:selected {
            background-color: #262626;
            color: #f5f5f5;
        }
        QMenu {
            background-color: #171717;
            color: #e5e5e5;
            border: 1px solid #3a3a3a;
            padding: 5px;
        }
        QMenu::item {
            padding: 7px 28px 7px 12px;
            border-radius: 5px;
        }
        QMenu::item:selected {
            background-color: #303030;
            color: #ffffff;
        }
        QPushButton {
            background-color: transparent;
            border: 1px solid transparent;
            padding: 9px;
            border-radius: 8px;
            color: #dddddd;
        }
        QPushButton:hover {
            background-color: #262626;
            color: #ffffff;
        }
        QPushButton:pressed {
            background-color: #383838;
        }
        QPushButton:checked {
            background-color: #303030;
            border-color: #858585;
            color: #ffffff;
        }
        QPushButton:focus {
            border-color: #d4d4d4;
        }
        QPushButton#homeNavigationButton,
        QPushButton#playstationNavigationButton,
        QPushButton#xboxNavigationButton,
        QPushButton#nintendoNavigationButton {
            min-width: 48px;
            min-height: 48px;
        }
        QMessageBox {
            background-color: #171717;
            color: #e5e5e5;
        }
        QMessageBox QLabel {
            color: #e5e5e5;
            background: transparent;
        }
        QMessageBox QPushButton {
            background-color: #262626;
            border: 1px solid #444444;
            border-radius: 6px;
            color: #f5f5f5;
            min-width: 88px;
            padding: 8px 16px;
        }
        QMessageBox QPushButton:hover {
            background-color: #383838;
            border-color: #777777;
        }
        QMessageBox QPushButton:pressed {
            background-color: #444444;
        }
        QMessageBox QPushButton:focus {
            border-color: #b3b3b3;
        }
        QDialog, QMessageBox {
            background-color: #171717;
            color: #e5e5e5;
        }
        QPushButton#gameCardWidget {
            background-color: #171717;
            border: 1px solid #303030;
            border-radius: 12px;
        }
        QPushButton#gameCardWidget:hover {
            border: 1px solid #a3a3a3;
        }
        QPushButton#gameCardWidget:focus {
            border: 2px solid #d4d4d4;
        }
        QLabel#noImagePlaceholder {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #222222, stop:1 #151515);
            color: #a3a3a3;
            font-weight: bold;
            font-size: 12px;
            border: 1px dashed #555555;
            border-radius: 10px;
        }
        QLabel#gameCardTitle {
            color: #f5f5f5;
            font-size: 13px;
            font-weight: bold;
            background-color: rgba(0, 0, 0, 220);
            padding: 8px;
            border-radius: 6px;
        }
        QLabel[console="PS"]   { color: #c7c7c7; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel[console="XBOX"] { color: #a3a3a3; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel[console="NIN"]  { color: #e0e0e0; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel#pageTitle {
            font-size: 22px;
            font-weight: bold;
            color: #f5f5f5;
            padding: 4px 0 8px 0;
        }
        QLabel#gameProfileTitle {
            font-size: 24px;
            font-weight: bold;
            color: #f5f5f5;
        }
        QWidget#gameProfileHero {
            background-color: #111111;
            border-bottom: 1px solid #303030;
        }
        QLabel#gameProfileConsole {
            color: #a3a3a3;
            font-size: 12px;
            font-weight: bold;
        }
        QLabel#gameProfileSectionTitle {
            color: #f5f5f5;
            font-size: 17px;
            font-weight: bold;
        }
        QLabel#gameProfileMetadata {
            color: #a3a3a3;
            font-size: 12px;
        }
        QPushButton#gameProfilePlayButton {
            background-color: #e5e5e5;
            border: 1px solid #f5f5f5;
            border-radius: 6px;
            color: #111111;
            font-weight: bold;
            min-width: 110px;
            padding: 10px 24px;
        }
        QPushButton#gameProfilePlayButton:hover {
            background-color: #ffffff;
        }
        QScrollArea#libraryScrollArea,
        QScrollArea#libraryScrollArea > QWidget > QWidget#libraryScrollContent,
        QScrollArea#libraryScrollArea QWidget#qt_scrollarea_viewport {
            border: none;
            background: transparent;
        }
        QScrollBar:vertical {
            background: transparent;
            width: 10px;
            margin: 3px;
        }
        QScrollBar::handle:vertical {
            background: #3a3a3a;
            min-height: 28px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover {
            background: #555555;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
        QScrollBar:horizontal {
            background: transparent;
            height: 10px;
            margin: 3px;
        }
        QScrollBar::handle:horizontal {
            background: #3a3a3a;
            min-width: 28px;
            border-radius: 5px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #555555;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0;
        }
        QStatusBar {
            background-color: #171717;
            color: #a3a3a3;
            border-top: 1px solid #303030;
        }
    )");
}
