#include "src/ui/mainWindow.h"

void mainWindow::styleSheetLight(bool isLightMode) {
    if (isLightMode) return; 
    this->setStyleSheet(R"(
        #myMainWindow {
            background-color: #f5f5f5;
        }
        QWidget#rootContainer, QWidget#libraryPage, QStackedWidget#tabs {
            background-color: #f5f5f5;
        }
        #panel {
            background-color: #e5e5e5;
            border-right: 1px solid #c9c9c9;
        }
        QMenuBar {
            background-color: #ffffff;
            color: #333333;
            border-bottom: 1px solid #d0d0d0;
            padding: 4px 8px;
        }
        QMenuBar::item {
            padding: 7px 12px;
            border-radius: 6px;
            background: transparent;
        }
        QMenuBar::item:selected {
            background-color: #e5e5e5;
            color: #111111;
        }
        QMenu {
            background-color: #ffffff;
            color: #333333;
            border: 1px solid #c9c9c9;
            padding: 5px;
        }
        QMenu::item {
            padding: 7px 28px 7px 12px;
            border-radius: 5px;
        }
        QMenu::item:selected {
            background-color: #e3e3e3;
            color: #1a1a1a;
        }
        QPushButton {
            background-color: transparent;
            border: 1px solid transparent;
            padding: 9px;
            border-radius: 8px;
            color: #333333;
        }
        QPushButton:hover {
            background-color: #ebebeb;
            color: #111111;
        }
        QPushButton:pressed {
            background-color: #d6d6d6;
        }
        QPushButton:checked {
            background-color: #e3e3e3;
            border-color: #8c8c8c;
            color: #1a1a1a;
        }
        QPushButton:focus {
            border-color: #4a4a4a;
        }
        QPushButton#homeNavigationButton,
        QPushButton#playstationNavigationButton,
        QPushButton#xboxNavigationButton,
        QPushButton#nintendoNavigationButton {
            min-width: 48px;
            min-height: 48px;
        }
        QMessageBox {
            background-color: #ffffff;
            color: #333333;
        }
        QMessageBox QLabel {
            color: #333333;
            background: transparent;
        }
        QMessageBox QPushButton {
            background-color: #f0f0f0;
            border: 1px solid #c9c9c9;
            border-radius: 6px;
            color: #222222;
            min-width: 88px;
            padding: 8px 16px;
        }
        QMessageBox QPushButton:hover {
            background-color: #e5e5e5;
            border-color: #999999;
        }
        QMessageBox QPushButton:pressed {
            background-color: #d6d6d6;
        }
        QMessageBox QPushButton:focus {
            border-color: #555555;
        }
        QDialog, QMessageBox {
            background-color: #ffffff;
            color: #333333;
        }
        QPushButton#gameCardWidget {
            background-color: #ffffff;
            border: 1px solid #d0d0d0;
            border-radius: 12px;
        }
        QPushButton#gameCardWidget:hover {
            border: 1px solid #777777;
        }
        QPushButton#gameCardWidget:focus {
            border: 2px solid #4a4a4a;
        }
        QLabel#noImagePlaceholder {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #f5f5f5, stop:1 #e5e5e5);
            color: #555555;
            font-weight: bold;
            font-size: 12px;
            border: 1px dashed #b3b3b3;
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
        QLabel[console="PS"]   { color: #333333; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel[console="XBOX"] { color: #555555; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel[console="NIN"]  { color: #777777; font-size: 11px; font-weight: bold; background: transparent; }
        QLabel#pageTitle {
            font-size: 22px;
            font-weight: bold;
            color: #111111;
            padding: 4px 0 8px 0;
        }
        QLabel#gameProfileTitle {
            font-size: 24px;
            font-weight: bold;
            color: #111111;
        }
        QWidget#gameProfileHero {
            background-color: #f0f0f0;
            border-bottom: 1px solid #d0d0d0;
        }
        QLabel#gameProfileConsole {
            color: #555555;
            font-size: 12px;
            font-weight: bold;
        }
        QLabel#gameProfileSectionTitle {
            color: #111111;
            font-size: 17px;
            font-weight: bold;
        }
        QLabel#gameProfileMetadata {
            color: #666666;
            font-size: 12px;
        }
        QPushButton#gameProfilePlayButton {
            background-color: #222222;
            border: 1px solid #111111;
            border-radius: 6px;
            color: #ffffff;
            font-weight: bold;
            min-width: 110px;
            padding: 10px 24px;
        }
        QPushButton#gameProfilePlayButton:hover {
            background-color: #444444;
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
            background: #c9c9c9;
            min-height: 28px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover {
            background: #a3a3a3;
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
            background: #c9c9c9;
            min-width: 28px;
            border-radius: 5px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #a3a3a3;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0;
        }
        QStatusBar {
            background-color: #ffffff;
            color: #555555;
            border-top: 1px solid #d0d0d0;
        }
    )");
}
