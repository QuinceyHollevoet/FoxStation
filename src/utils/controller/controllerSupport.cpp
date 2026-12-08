#include "src/utils/controller/controllerSupport.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <QApplication>
#include <QAction>
#include <QAbstractButton>
#include <QDialog>
#include <QDebug>
#include <QKeyEvent>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStatusBar>
#include <QWidget>

#include <iterator>
#include <limits>

namespace {
const char *const navigationButtonNames[] = {
    "homeNavigationButton",
    "playstationNavigationButton",
    "xboxNavigationButton",
    "nintendoNavigationButton"
};
}

void ControllerSupport::moveMenuHorizontal(int direction) {
    QMenu *menu = activeMenu();
    if (!menu || direction == 0) {
        return;
    }

    if (direction > 0) {
        QAction *action = menu->activeAction();
        if (action && action->menu()) {
            openSubmenu(menu, action);
            return;
        }
    } else if (QMenu *parentMenu = qobject_cast<QMenu *>(menu->parentWidget())) {
        QAction *menuAction = menu->menuAction();
        menu->close();
        parentMenu->setActiveAction(menuAction);
        parentMenu->setFocus(Qt::PopupFocusReason);
        return;
    }
}

ControllerSupport::ControllerSupport(
    QWidget *window,
    QStackedWidget *pageStack,
    QMenuBar *menuBar,
    QStatusBar *statusBar,
    QObject *parent)
    : QObject(parent),
      m_window(window),
      m_pageStack(pageStack),
      m_menuBar(menuBar),
      m_statusBar(statusBar) {
    if (m_statusBar) {
        m_statusBar->setMinimumHeight(24);
        m_statusBar->setVisible(true);
        m_controllerStatusLabel = new QLabel(
            tr("D-pad: Navigate | Cross: Select | Circle: Back"),
            m_statusBar);
        m_controllerStatusLabel->setObjectName("controllerStatusLabel");
        m_statusBar->addPermanentWidget(m_controllerStatusLabel, 1);
    }

    if (m_menuBar) {
        for (QAction *action : m_menuBar->actions()) {
            if (action->menu()) {
                registerMenu(action->menu());
            }
        }
    }
    QTimer::singleShot(100, this, &ControllerSupport::initialize);
}

void ControllerSupport::initialize() {
    SDL_SetMainReady();
    if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_GAMEPAD)) {
        qWarning() << "Could not initialize SDL gamepad support:" << SDL_GetError();
        showStatusMessage(tr("Controller support could not be initialized."));
        return;
    }
    m_initialized = true;
    SDL_SetGamepadEventsEnabled(true);
    SDL_SetJoystickEventsEnabled(true);

    int gamepadCount = 0;
    SDL_JoystickID *gamepadIds = SDL_GetGamepads(&gamepadCount);
    if (gamepadIds) {
        for (int i = 0; i < gamepadCount && !m_gamepad; ++i) {
            m_gamepad = SDL_OpenGamepad(gamepadIds[i]);
        }
        SDL_free(gamepadIds);
    }

    if (m_gamepad) {
        showStatusMessage(tr("Controller connected: %1").arg(QString::fromUtf8(SDL_GetGamepadName(m_gamepad))));
    } else {
        showStatusMessage(tr("DualSense: D-pad/left stick navigate; Cross select; Circle goes back."));
    }
    m_navigationTimer.start();
    m_pollTimer.setInterval(16);
    connect(&m_pollTimer, &QTimer::timeout, this, &ControllerSupport::pollEvents);
    m_pollTimer.start();
}

ControllerSupport::~ControllerSupport() {
    m_pollTimer.stop();
    if (m_gamepad) {
        SDL_CloseGamepad(m_gamepad);
    }
    if (m_initialized) {
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    }
}

void ControllerSupport::pollEvents() {
    SDL_PumpEvents();
    SDL_Event event;
    QSet<int> buttonDownEvents;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_GAMEPAD_ADDED && !m_gamepad) {
            m_gamepad = SDL_OpenGamepad(event.gdevice.which);
            m_pressedButtons.clear();
            if (m_gamepad) {
                showStatusMessage(tr("Controller connected: %1").arg(QString::fromUtf8(SDL_GetGamepadName(m_gamepad))));
            } else {
                qWarning() << "Could not open gamepad:" << SDL_GetError();
                showStatusMessage(tr("Could not open the connected controller."));
            }
        } else if (event.type == SDL_EVENT_GAMEPAD_REMOVED && m_gamepad &&
                   SDL_GetGamepadID(m_gamepad) == event.gdevice.which) {
            SDL_CloseGamepad(m_gamepad);
            m_gamepad = nullptr;
            m_pressedButtons.clear();
            showStatusMessage(tr("Controller disconnected. Connect a DualSense via USB or Bluetooth."));
        }

        if (m_gamepad && (!m_window || !m_window->isMinimized()) &&
            event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN &&
            event.gbutton.which == SDL_GetGamepadID(m_gamepad)) {
            const int button = event.gbutton.button;
            buttonDownEvents.insert(button);
            if (!m_pressedButtons.contains(button)) {
                m_pressedButtons.insert(button);
                handleButton(button);
            }
        } else if (m_gamepad && event.type == SDL_EVENT_GAMEPAD_BUTTON_UP &&
                   event.gbutton.which == SDL_GetGamepadID(m_gamepad)) {
            m_pressedButtons.remove(event.gbutton.button);
        }
    }

    if (m_window && m_window->isMinimized()) {
        m_pressedButtons.clear();
        return;
    }

    focusModalDefaultButton();

    if (!m_gamepad) {
        return;
    }

    SDL_UpdateGamepads();
    for (int button = 0; button < SDL_GAMEPAD_BUTTON_COUNT; ++button) {
        const bool pressed = SDL_GetGamepadButton(
            m_gamepad, static_cast<SDL_GamepadButton>(button));
        if (pressed) {
            if (!m_pressedButtons.contains(button)) {
                m_pressedButtons.insert(button);
                if (!buttonDownEvents.contains(button)) {
                    handleButton(button);
                }
            }
        } else if (!pressed) {
            m_pressedButtons.remove(button);
        }
    }

    int horizontal = 0;
    int vertical = 0;
    const Sint16 xAxis = SDL_GetGamepadAxis(m_gamepad, SDL_GAMEPAD_AXIS_LEFTX);
    const Sint16 yAxis = SDL_GetGamepadAxis(m_gamepad, SDL_GAMEPAD_AXIS_LEFTY);
    if (xAxis < -16000) horizontal = -1;
    else if (xAxis > 16000) horizontal = 1;
    if (yAxis < -16000) vertical = -1;
    else if (yAxis > 16000) vertical = 1;

    if ((horizontal != 0 || vertical != 0) && m_navigationTimer.elapsed() >= 220) {
        moveFocus(horizontal, vertical);
        m_navigationTimer.restart();
    }
}

void ControllerSupport::focusModalDefaultButton() {
    QDialog *modalWidget = activeDialog();
    if (!modalWidget) {
        return;
    }

    QAbstractButton *button = nullptr;
    QWidget *focusWidget = QApplication::focusWidget();
    if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(modalWidget)) {
        if (focusWidget && modalWidget->isAncestorOf(focusWidget) &&
            qobject_cast<QAbstractButton *>(focusWidget)) {
            return;
        }
        button = messageBox->defaultButton();
    } else if (focusWidget && modalWidget->isAncestorOf(focusWidget) &&
               focusWidget->focusPolicy() != Qt::NoFocus) {
        return;
    }

    if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(modalWidget)) {
        if (!button) {
            button = messageBox->button(QMessageBox::Ok);
        }
        if (!button) {
            button = messageBox->button(QMessageBox::Yes);
        }
    }
    if (!button) {
        for (QAbstractButton *candidate : modalWidget->findChildren<QAbstractButton *>()) {
            if (candidate->isVisible() && candidate->isEnabled() &&
                candidate->focusPolicy() != Qt::NoFocus) {
                button = candidate;
                break;
            }
        }
    }
    if (button) {
        button->setFocus(Qt::OtherFocusReason);
    }
}

QMessageBox *ControllerSupport::activeMessageBox() const {
    if (QMessageBox *messageBox =
            qobject_cast<QMessageBox *>(QApplication::activeModalWidget())) {
        return messageBox;
    }

    const QList<QWidget *> topLevelWidgets = QApplication::topLevelWidgets();
    for (auto it = topLevelWidgets.crbegin(); it != topLevelWidgets.crend(); ++it) {
        QMessageBox *messageBox = qobject_cast<QMessageBox *>(*it);
        if (!messageBox || !messageBox->isVisible()) {
            continue;
        }
        if (!m_window) {
            return messageBox;
        }
        for (QWidget *parent = messageBox->parentWidget(); parent;
             parent = parent->parentWidget()) {
            if (parent == m_window) {
                return messageBox;
            }
        }
    }
    return nullptr;
}

QDialog *ControllerSupport::activeDialog() const {
    if (QMessageBox *messageBox = activeMessageBox()) {
        return messageBox;
    }
    if (QDialog *dialog = qobject_cast<QDialog *>(QApplication::activeModalWidget())) {
        return dialog;
    }

    const QList<QWidget *> topLevelWidgets = QApplication::topLevelWidgets();
    for (auto it = topLevelWidgets.crbegin(); it != topLevelWidgets.crend(); ++it) {
        QDialog *dialog = qobject_cast<QDialog *>(*it);
        if (!dialog || !dialog->isVisible()) {
            continue;
        }
        if (!m_window) {
            return dialog;
        }
        for (QWidget *parent = dialog->parentWidget(); parent; parent = parent->parentWidget()) {
            if (parent == m_window) {
                return dialog;
            }
        }
    }
    return nullptr;
}

void ControllerSupport::handleButton(int button) {
    if (!activeDialog() && menuBarMenuIsOpen()) {
        return;
    }

    if (m_gamepad) {
        const char *buttonName =
            SDL_GetGamepadStringForButton(static_cast<SDL_GamepadButton>(button));
        showStatusMessage(
            tr("Controller connected: %1 | Last input: %2")
                .arg(QString::fromUtf8(SDL_GetGamepadName(m_gamepad)),
                     QString::fromUtf8(buttonName)));
    }

    switch (button) {
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
        moveFocus(-1, 0);
        break;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
        moveFocus(1, 0);
        break;
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
        moveFocus(0, -1);
        break;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
        moveFocus(0, 1);
        break;
    case SDL_GAMEPAD_BUTTON_SOUTH:
        activateFocusedWidget();
        break;
    case SDL_GAMEPAD_BUTTON_EAST:
    case SDL_GAMEPAD_BUTTON_BACK:
        cancelCurrentInteraction();
        break;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
        changeLibraryPage(-1);
        break;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
        changeLibraryPage(1);
        break;
    default:
        break;
    }
}

void ControllerSupport::moveFocus(int horizontal, int vertical) {
    if (horizontal == 0 && vertical == 0) {
        return;
    }

    QWidget *scope = activeDialog();
    if (!scope && menuBarMenuIsOpen()) {
        return;
    }
    if (!scope) {
        if (QMenu *menu = activeMenu()) {
            if (horizontal != 0) {
                moveMenuHorizontal(horizontal);
            } else {
                moveMenuSelection(vertical);
            }
            return;
        }
    }

    if (!scope) {
        scope = m_window;
    }
    if (!scope) {
        return;
    }

    QWidget *current = QApplication::focusWidget();
    if (!current || !scope->isAncestorOf(current) || !current->isVisible()) {
        QAbstractButton *initialButton = nullptr;
        if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(scope)) {
            initialButton = messageBox->defaultButton();
        }
        if (!initialButton) {
            const QList<QAbstractButton *> buttons = scope->findChildren<QAbstractButton *>();
            for (QAbstractButton *button : buttons) {
                if (button->isVisible() && button->isEnabled() &&
                    button->focusPolicy() != Qt::NoFocus) {
                    initialButton = button;
                    break;
                }
            }
        }
        if (initialButton) {
            initialButton->setFocus(Qt::OtherFocusReason);
        }
        return;
    }

    if (scope != m_window && !qobject_cast<QAbstractButton *>(current) &&
        current->focusPolicy() != Qt::NoFocus) {
        const int key = horizontal < 0 ? Qt::Key_Left
            : horizontal > 0 ? Qt::Key_Right
            : vertical < 0 ? Qt::Key_Up
            : Qt::Key_Down;
        QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier);
        QApplication::sendEvent(current, &press);
        QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier);
        QApplication::sendEvent(current, &release);
        return;
    }

    const QPoint currentCenter = current->mapTo(scope, current->rect().center());
    QAbstractButton *nearest = nullptr;
    double bestScore = std::numeric_limits<double>::max();
    const QList<QAbstractButton *> buttons = scope->findChildren<QAbstractButton *>();
    for (QAbstractButton *button : buttons) {
        if (button == current || !button->isVisible() || !button->isEnabled() ||
            button->focusPolicy() == Qt::NoFocus) {
            continue;
        }

        const QPoint delta = button->mapTo(scope, button->rect().center()) - currentCenter;
        const int primary = horizontal != 0 ? delta.x() * horizontal : delta.y() * vertical;
        if (primary <= 0) {
            continue;
        }

        const int crossAxis = horizontal != 0 ? qAbs(delta.y()) : qAbs(delta.x());
        const double score = primary + crossAxis * 2.0;
        if (score < bestScore) {
            bestScore = score;
            nearest = button;
        }
    }

    if (!nearest) {
        return;
    }

    nearest->setFocus(Qt::OtherFocusReason);
    for (QScrollArea *scrollArea : scope->findChildren<QScrollArea *>()) {
        if (scrollArea->widget() && scrollArea->widget()->isAncestorOf(nearest)) {
            scrollArea->ensureWidgetVisible(nearest, 20, 20);
            break;
        }
    }
}

void ControllerSupport::activateFocusedWidget() {
    if (QMessageBox *messageBox = activeMessageBox()) {
        QWidget *focusWidget = QApplication::focusWidget();
        QAbstractButton *button = nullptr;
        if (focusWidget && messageBox->isAncestorOf(focusWidget)) {
            button = qobject_cast<QAbstractButton *>(focusWidget);
        }
        if (!button) {
            button = messageBox->defaultButton();
        }
        if (!button) {
            button = messageBox->button(QMessageBox::Ok);
        }
        if (!button) {
            button = messageBox->button(QMessageBox::Yes);
        }
        if (!button || !button->isEnabled()) {
            return;
        }

        const QMessageBox::StandardButton standardButton = messageBox->standardButton(button);
        if (standardButton != QMessageBox::NoButton) {
            messageBox->done(standardButton);
        } else {
            button->click();
        }
        if (messageBox->isVisible()) {
            messageBox->close();
        }
        return;
    }

    QWidget *modalWidget = activeDialog();
    if (!modalWidget) {
        if (QMenu *menu = activeMenu()) {
            QAction *action = menu->activeAction();
            if (!action) {
                for (QAction *menuAction : menu->actions()) {
                    if (menuAction->isEnabled() && !menuAction->isSeparator()) {
                        action = menuAction;
                        menu->setActiveAction(action);
                        break;
                    }
                }
            }
            if (!action || !action->isEnabled()) {
                return;
            }
            if (action->menu()) {
                openSubmenu(menu, action);
                return;
            }
            menu->close();
            action->trigger();
            return;
        }
    }

    QWidget *focusWidget = QApplication::focusWidget();
    QAbstractButton *button = nullptr;
    if (modalWidget) {
        if (focusWidget && modalWidget->isAncestorOf(focusWidget)) {
            button = qobject_cast<QAbstractButton *>(focusWidget);
        }
        if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(modalWidget)) {
            if (!button) {
                button = messageBox->defaultButton();
            }
            if (!button) {
                button = messageBox->button(QMessageBox::Ok);
            }
            if (!button) {
                button = messageBox->button(QMessageBox::Yes);
            }
        }
        if (!button) {
            const QList<QAbstractButton *> buttons = modalWidget->findChildren<QAbstractButton *>();
            for (QAbstractButton *candidate : buttons) {
                if (candidate->isVisible() && candidate->isEnabled() &&
                    candidate->focusPolicy() != Qt::NoFocus) {
                    button = candidate;
                    break;
                }
            }
        }
    } else if (focusWidget) {
        for (QWidget *widget = focusWidget; widget && widget != m_window;
             widget = widget->parentWidget()) {
            button = qobject_cast<QAbstractButton *>(widget);
            if (button) {
                break;
            }
        }
    }

    if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(modalWidget)) {
        if (!button) {
            return;
        }
        const QMessageBox::StandardButton standardButton = messageBox->standardButton(button);
        if (standardButton != QMessageBox::NoButton) {
            messageBox->done(standardButton);
        } else if (button->isVisible() && button->isEnabled()) {
            button->click();
        }
        return;
    }

    if (button && button->isVisible() && button->isEnabled()) {
        button->click();
    }
}

void ControllerSupport::cancelCurrentInteraction() {
    if (QDialog *dialog = activeDialog()) {
        if (QMessageBox *messageBox = qobject_cast<QMessageBox *>(dialog)) {
            if (QAbstractButton *escapeButton = messageBox->escapeButton()) {
                const QMessageBox::StandardButton standardButton =
                    messageBox->standardButton(escapeButton);
                if (standardButton != QMessageBox::NoButton) {
                    messageBox->done(standardButton);
                } else {
                    escapeButton->click();
                }
                if (messageBox->isVisible()) {
                    messageBox->close();
                }
                return;
            }
        }
        dialog->reject();
        return;
    }

    if (QMenu *menu = activeMenu()) {
        QMenu *parentMenu = qobject_cast<QMenu *>(menu->parentWidget());
        if (parentMenu && parentMenu->isVisible()) {
            QAction *menuAction = menu->menuAction();
            menu->close();
            parentMenu->setActiveAction(menuAction);
            parentMenu->setFocus(Qt::PopupFocusReason);
            return;
        }
        menu->close();
        return;
    }

    focusNavigationButton();
}

void ControllerSupport::openSubmenu(QMenu *menu, QAction *action) {
    if (!menu || !action || !action->menu()) {
        return;
    }

    QMenu *submenu = action->menu();
    const QPoint position = menu->mapToGlobal(menu->actionGeometry(action).bottomRight());
    submenu->popup(position);
    submenu->setFocus(Qt::PopupFocusReason);
    for (QAction *submenuAction : submenu->actions()) {
        if (submenuAction->isEnabled() && !submenuAction->isSeparator()) {
            submenu->setActiveAction(submenuAction);
            return;
        }
    }
}

void ControllerSupport::registerMenu(QMenu *menu) {
    if (!menu) {
        return;
    }

    m_menuBarMenus.insert(menu);
    for (QAction *action : menu->actions()) {
        if (action->menu()) {
            registerMenu(action->menu());
        }
    }
}

void ControllerSupport::moveMenuSelection(int direction) {
    QMenu *menu = activeMenu();
    if (!menu || direction == 0) {
        return;
    }

    QAction *currentAction = menu->activeAction();
    if (direction > 0 && currentAction && currentAction->menu()) {
        openSubmenu(menu, currentAction);
        return;
    }

    const QList<QAction *> actions = menu->actions();
    if (actions.isEmpty()) {
        return;
    }

    int start = actions.indexOf(menu->activeAction());
    if (start < 0) {
        start = direction > 0 ? -1 : 0;
    }
    for (int step = 1; step <= actions.size(); ++step) {
        const int index = (start + direction * step + actions.size() * 2) % actions.size();
        QAction *action = actions[index];
        if (action->isEnabled() && !action->isSeparator()) {
            menu->setActiveAction(action);
            return;
        }
    }
}

void ControllerSupport::focusNavigationButton() {
    if (!m_window || !m_pageStack) {
        return;
    }

    const int pageIndex = m_pageStack->currentIndex();
    if (pageIndex >= 0 && pageIndex < static_cast<int>(std::size(navigationButtonNames))) {
        if (QPushButton *button = m_window->findChild<QPushButton *>(navigationButtonNames[pageIndex])) {
            button->setFocus(Qt::OtherFocusReason);
        }
    }
}

void ControllerSupport::showStatusMessage(const QString &message) {
    if (m_statusBar) {
        m_statusBar->setVisible(true);
        if (m_controllerStatusLabel) {
            m_controllerStatusLabel->setText(message);
        } else {
            m_statusBar->showMessage(message);
        }
    }
}

QMenu *ControllerSupport::activeMenu() const {
    if (menuBarMenuIsOpen()) {
        return nullptr;
    }

    QMenu *preferredMenu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
    if (m_menuBarMenus.contains(preferredMenu)) {
        preferredMenu = nullptr;
    }
    const QList<QWidget *> topLevelWidgets = QApplication::topLevelWidgets();
    for (auto it = topLevelWidgets.crbegin(); it != topLevelWidgets.crend(); ++it) {
        if (QMenu *menu = qobject_cast<QMenu *>(*it)) {
            if (!menu->isVisible() || m_menuBarMenus.contains(menu)) {
                continue;
            }
            preferredMenu = menu;
            break;
        }
    }

    if (!preferredMenu || !preferredMenu->isVisible()) {
        return nullptr;
    }

    while (QAction *action = preferredMenu->activeAction()) {
        QMenu *submenu = action->menu();
        if (!submenu || !submenu->isVisible()) {
            break;
        }
        preferredMenu = submenu;
    }
    return preferredMenu;
}

bool ControllerSupport::menuBarMenuIsOpen() const {
    for (QMenu *menu : m_menuBarMenus) {
        if (menu && menu->isVisible()) {
            return true;
        }
    }
    return false;
}

void ControllerSupport::changeLibraryPage(int direction) {
    if (!m_window || !m_pageStack || activeDialog() || activeMenu() || menuBarMenuIsOpen()) {
        return;
    }

    const int pageCount = m_pageStack->count();
    if (pageCount <= 0) {
        return;
    }

    const int nextPage = (m_pageStack->currentIndex() + direction + pageCount) % pageCount;
    m_pageStack->setCurrentIndex(nextPage);

    QWidget *page = m_pageStack->widget(nextPage);
    const QList<QPushButton *> gameCards = page->findChildren<QPushButton *>("gameCardWidget");
    if (!gameCards.isEmpty()) {
        gameCards.first()->setFocus(Qt::OtherFocusReason);
        return;
    }

    if (nextPage < static_cast<int>(std::size(navigationButtonNames))) {
        if (QPushButton *button = m_window->findChild<QPushButton *>(navigationButtonNames[nextPage])) {
            button->setFocus(Qt::OtherFocusReason);
        }
    }
}
