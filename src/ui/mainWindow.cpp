#include "src/ui/mainWindow.h"
#include "src/utils/controller/controllerSupport.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QCoreApplication>
#include <QDir>
#include <QHBoxLayout>
#include <QIcon>
#include <QPushButton>
#include <QSize>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

mainWindow::mainWindow(QWidget *parent) : QMainWindow(parent) {
    qRegisterMetaType<GameData>("GameData");
    this->setObjectName("myMainWindow");

    const QString iconDirectory = QDir(QCoreApplication::applicationDirPath()).filePath("assets/app");
    setWindowTitle("FOXStation V.1.0.0");
    setWindowIcon(QIcon(QDir(iconDirectory).filePath("home.svg")));
    resize(800, 600);

    menubar();
    toolbar();

    QWidget *rootContainer = new QWidget(this);
    QHBoxLayout *rootLayout = new QHBoxLayout(rootContainer);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    QWidget *sidebarContainer = new QWidget(rootContainer);
    sidebarContainer->setObjectName("panel");
    sidebarContainer->setFixedWidth(100);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebarContainer);
    sidebarLayout->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    sidebarLayout->setContentsMargins(10, 10, 10, 10);
    sidebarLayout->setSpacing(10);

    QPushButton *home        = new QPushButton(sidebarContainer);
    QPushButton *playstation = new QPushButton(sidebarContainer);
    QPushButton *xbox        = new QPushButton(sidebarContainer);
    QPushButton *nintendo    = new QPushButton(sidebarContainer);

    home       ->setObjectName("homeNavigationButton");
    playstation->setObjectName("playstationNavigationButton");
    xbox       ->setObjectName("xboxNavigationButton");
    nintendo   ->setObjectName("nintendoNavigationButton");

    home        ->setIcon(QIcon(QDir(iconDirectory).filePath("home.svg")));
    playstation ->setIcon(QIcon(QDir(iconDirectory).filePath("sony.svg")));
    xbox        ->setIcon(QIcon(QDir(iconDirectory).filePath("xbox.svg")));
    nintendo    ->setIcon(QIcon(QDir(iconDirectory).filePath("nintendo-switch.svg")));

    QSize iconSize(32, 32);

    home        ->setIconSize(iconSize);
    playstation ->setIconSize(iconSize);
    xbox        ->setIconSize(iconSize);
    nintendo    ->setIconSize(iconSize);

    sidebarLayout->addWidget(home);
    sidebarLayout->addWidget(playstation);
    sidebarLayout->addWidget(xbox);
    sidebarLayout->addWidget(nintendo);

    mainStackedWidget = new QStackedWidget(rootContainer);
    mainStackedWidget->setObjectName("tabs");

    mainStackedWidget->addWidget(homePage());
    mainStackedWidget->addWidget(playstationPage());
    mainStackedWidget->addWidget(xboxPage());
    mainStackedWidget->addWidget(nintendoPage());

    QButtonGroup *navigationGroup = new QButtonGroup(this);
    navigationGroup->setExclusive(true);
    const QList<QPushButton *> navigationButtons{home, playstation, xbox, nintendo};
    for (int i = 0; i < navigationButtons.size(); ++i) {
        navigationButtons[i]->setCheckable(true);
        navigationGroup->addButton(navigationButtons[i], i);
    }
    home->setChecked(true);
    connect(navigationGroup, &QButtonGroup::idClicked, mainStackedWidget, &QStackedWidget::setCurrentIndex);
    connect(mainStackedWidget, &QStackedWidget::currentChanged, this, [navigationGroup](int index) {
        if (QAbstractButton *button = navigationGroup->button(index)) {
            button->setChecked(true);
        }
    });

    rootLayout->addWidget(sidebarContainer);
    rootLayout->addWidget(mainStackedWidget, 1);

    this->setCentralWidget(rootContainer);
    home->setFocus(Qt::OtherFocusReason);
    new ControllerSupport(this, mainStackedWidget, menuBar(), statusBar(), this);

        QString savedPath = getDirFromJson("gameDir");
    if (!savedPath.isEmpty()) {
        this->startGameScanner();
    }
}
