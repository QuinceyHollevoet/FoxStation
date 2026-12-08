#include "src/ui/mainWindow.h"

#include <QToolBar>
#include <QAction>
#include <QIcon>
#include <QDir>
#include <QCoreApplication>

const QString iconDirectory = QDir(QCoreApplication::applicationDirPath()).filePath("assets/app");

void mainWindow::toolbar() {
    QToolBar *toolbar = addToolBar("Main Toolbar");
    toolbar->setMovable(false);
    toolbar->setIconSize(QSize(24, 24));

    QAction *romDumper = new QAction(QIcon(QDir(iconDirectory).filePath("home.svg")), tr("Dumper"), this);

    toolbar->addAction(romDumper);
    toolbar->addSeparator();
}