#pragma once

#include <QObject>
#include <QElapsedTimer>
#include <QSet>
#include <QString>
#include <QTimer>

class QStackedWidget;
class QDialog;
class QLabel;
class QMessageBox;
class QStatusBar;
class QMenuBar;
class QAction;
class QMenu;
class QWidget;
struct SDL_Gamepad;

class ControllerSupport final : public QObject {
public:
    explicit ControllerSupport(
        QWidget *window,
        QStackedWidget *pageStack = nullptr,
        QMenuBar *menuBar = nullptr,
        QStatusBar *statusBar = nullptr,
        QObject *parent = nullptr);
    ~ControllerSupport() override;

private:
    void initialize();
    void pollEvents();
    QMessageBox *activeMessageBox() const;
    QDialog *activeDialog() const;
    void focusModalDefaultButton();
    void handleButton(int button);
    void moveFocus(int horizontal, int vertical);
    void activateFocusedWidget();
    void cancelCurrentInteraction();
    void changeLibraryPage(int direction);
    void openSubmenu(QMenu *menu, QAction *action);
    void registerMenu(QMenu *menu);
    bool menuBarMenuIsOpen() const;
    void moveMenuSelection(int direction);
    void moveMenuHorizontal(int direction);
    void focusNavigationButton();
    void showStatusMessage(const QString &message);
    QMenu *activeMenu() const;

    QWidget *m_window;
    QStackedWidget *m_pageStack;
    QMenuBar *m_menuBar;
    QStatusBar *m_statusBar;
    QLabel *m_controllerStatusLabel = nullptr;
    SDL_Gamepad *m_gamepad = nullptr;
    QTimer m_pollTimer;
    QElapsedTimer m_navigationTimer;
    QSet<int> m_pressedButtons;
    QSet<QMenu *> m_menuBarMenus;
    bool m_initialized = false;
};
