#include "src/ui/mainWindow.h"
#include "src/ui/messageBox.h"
#include "src/ui/toggleTheme.h"

#include <QAction>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QIcon>
#include <QMenu>
#include <QMenuBar>
#include <QProcess>
#include <QSignalBlocker>
#include <QStringList>
#include <QWidget>

#include <cstdint>

#ifdef Q_OS_WIN
#include <windows.h>
#include <shellapi.h>
#endif

void mainWindow::menubar() {
    QMenuBar *menuBar = new QMenuBar(this);
    this->setMenuBar(menuBar);

    QMenu *system = new QMenu(tr("System"), this);
    QMenu *help   = new QMenu(tr("Help"),   this);
    system->menuAction()->setObjectName("systemMenuAction");

    help  ->setIcon(QIcon(""));

    QAction *gameDirectory = new QAction(tr("Game Directory"), this);
    QAction *boxArt        = new QAction(tr("Box Art"),        this);
    QAction *boxArtHelp    = new QAction(tr("Box Art Guide"),  this);
    QAction *reload        = new QAction(tr("reload"),         this);
    QAction *update        = new QAction(tr("Update"),         this);
    QAction *uninstall     = new QAction(tr("Uninstall"),      this);
    QAction *licenses      = new QAction(tr("Licenses"),       this);

    reload->setIcon(QIcon(""));
    update->setIcon(QIcon(""));

    gameDirectory->setObjectName("gameDir");
    boxArt       ->setObjectName("coverArtDir");
    boxArtHelp   ->setObjectName("boxArtHelp");
    update       ->setObjectName("updateBtn");
    uninstall    ->setObjectName("uninstallBtn");

    connect(gameDirectory, &QAction::triggered, this, &mainWindow::dirButton);
    connect(boxArt,        &QAction::triggered, this, &mainWindow::dirButton);
    connect(boxArtHelp,    &QAction::triggered, this, [this]() { MsgBox::show(this, MsgBox::Info, "Help", "Put your images inside the Box Art folder."); });
    connect(reload,        &QAction::triggered, this, &mainWindow::reload);
    connect(update,        &QAction::triggered, this, [this]() {
        #ifdef Q_OS_WIN
            QString updaterName = "Updater.exe";
        #else
            QString updaterName = "Updater";
        #endif

            QString updaterPath = QDir(QCoreApplication::applicationDirPath()).filePath(updaterName);

            if (!QFileInfo::exists(updaterPath)) {
                MsgBox::show(this, MsgBox::Error, "Error", "Updater executable was not found.");
                return;
            }

        #ifdef Q_OS_WIN
            std::wstring wPath = QDir::toNativeSeparators(updaterPath).toStdWString();
            HINSTANCE res = ShellExecuteW(nullptr, L"runas", wPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            if (reinterpret_cast<intptr_t>(res) > 32) {
                QCoreApplication::quit();
            }
        #else
            if (QProcess::startDetached(updaterPath, {})) {
                QCoreApplication::quit();
            } else {
                MsgBox::show(this, MsgBox::Error, "Error", "Failed to launch updater.");
            }
        #endif
        });
    connect(uninstall, &QAction::triggered, this, [this]() {
        #ifdef Q_OS_WIN
                QString uninstallerName = "Uninstaller.exe";
        #else
                QString uninstallerName = "Uninstaller";
        #endif

                QString uninstallerPath = QDir(QCoreApplication::applicationDirPath()).filePath(uninstallerName);

                if (!QFileInfo::exists(uninstallerPath)) {
                    MsgBox::show(this, MsgBox::Error, "Error", "Uninstaller executable was not found.");
                    return;
                }

        #ifdef Q_OS_WIN
                std::wstring wPath = QDir::toNativeSeparators(uninstallerPath).toStdWString();
                HINSTANCE res = ShellExecuteW(nullptr, L"runas", wPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                if (reinterpret_cast<intptr_t>(res) > 32) {
                    QCoreApplication::quit();
                }
        #else
                if (QProcess::startDetached(uninstallerPath, {})) {
                    QCoreApplication::quit();
                } else {
                    MsgBox::show(this, MsgBox::Error, "Error", "Failed to launch uninstaller.");
                }
        #endif
        });
    connect(licenses, &QAction::triggered, this, [this]() {
        const QString text =
            "FOX Game Library uses Qt 6 under LGPLv3/GPLv2+. "
            "Qt is dynamically linked and deployed as separate shared libraries "
            "so it can be replaced with a compatible Qt build.\n\n"
            "Qt source archive:\n"
            "https://download.qt.io/official_releases/qt/6.12/6.12.1/single/qt-everywhere-src-6.12.1.tar.xz\n\n"
            "Full third-party notices are shipped in "
            "\"share/licenses/FoxGameLibrary\".";
        MsgBox::show(this, MsgBox::Info, "Licenses", text);
    });

    system->addAction(gameDirectory);
    system->addAction(boxArt);

    QMenu *emulatorMenu = system->addMenu(tr("Set Emulator"));
    const QStringList consoleTypes{
        "PSP", "PSV", "PS1", "PS2", "PS3", "PS4", "PS5",
        "XBOX", "XBOX 360", "GBA", "N3DS", "N64", "NDS", "NES",
        "SNES", "NS", "Wii", "WiiU"
    };
    for (const QString &consoleType : consoleTypes) {
        QAction *emulatorAction = emulatorMenu->addAction(consoleType);
        connect(emulatorAction, &QAction::triggered, this, [this, consoleType]() {
            setEmulator(consoleType);
        });
    }

    help->addAction(boxArtHelp);
    help->addAction(licenses);

    menuBar->addMenu(system);
    menuBar->addMenu(help);
    menuBar->addAction(reload);
    menuBar->addAction(update);
    menuBar->addAction(uninstall);

    QWidget* toggleThemeContainer = new QWidget(menuBar);
    toggleThemeContainer->setFixedSize(50, 20);
    toggleThemeContainer->setAttribute(Qt::WA_TranslucentBackground);

    QHBoxLayout* toggleThemeLayout = new QHBoxLayout(toggleThemeContainer);
    toggleThemeLayout->setContentsMargins(0, 2, 10, 2);
    toggleThemeLayout->setSpacing(0);
    toggleThemeLayout->setAlignment(Qt::AlignCenter);

    SwitchButton* toggleThemeSwitch = new SwitchButton(toggleThemeContainer);
    toggleThemeSwitch->setFixedSize(40, 20); 
    toggleThemeSwitch->setChecked(true);

    toggleThemeLayout   ->addWidget(toggleThemeSwitch);
    toggleThemeContainer->setLayout(toggleThemeLayout);
    menuBar             ->setCornerWidget(toggleThemeContainer, Qt::TopRightCorner);
    toggleThemeContainer->installEventFilter(this);
    toggleThemeSwitch   ->setObjectName("themeSwitch");

    {
        QSignalBlocker blocker(toggleThemeSwitch);
        toggleThemeSwitch->setChecked(true);
    }

    this->styleSheetDark(true);

    connect(toggleThemeSwitch, &SwitchButton::toggled, this, [this](bool isDarkMode) {
        if (isDarkMode) {
            this->styleSheetDark(true);
        } else {
            this->styleSheetLight(false);
        } 
    });
}
