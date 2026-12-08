#include "src/ui/mainWindow.h"

#include <QGridLayout>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QWidget>

QWidget* mainWindow::createLibraryPage(const QString &pageTitleText, QGridLayout *&outGrid) {
    QWidget *page = new QWidget();
    page->setObjectName("libraryPage");
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setAlignment(Qt::AlignTop);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel *title = new QLabel(pageTitleText, page);
    title->setObjectName("pageTitle");
    title->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    layout->addWidget(title);

    QScrollArea *scrollArea = new QScrollArea(page);
    scrollArea->setObjectName("libraryScrollArea");
    scrollArea->setWidgetResizable(true);
    scrollArea->horizontalScrollBar()->setSingleStep(15); 
    scrollArea->verticalScrollBar()->setSingleStep(15);
    
    QWidget *scrollContent = new QWidget();
    scrollContent->setObjectName("libraryScrollContent");
    
    outGrid = new QGridLayout(scrollContent);
    outGrid->setSpacing(20);
    outGrid->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
    outGrid->setColumnStretch(0, 1);
    outGrid->setColumnStretch(columnCount + 1, 1);

    scrollArea->setWidget(scrollContent);
    layout->addWidget(scrollArea);
    return page;
}

QWidget* mainWindow::homePage() {
    return createLibraryPage(tr("Welcome Home Dashboard"), homeGrid);
}

QWidget* mainWindow::nintendoPage() {
    return createLibraryPage(tr("Nintendo Game Library"), nintendoGrid);
}

QWidget* mainWindow::playstationPage() {
    return createLibraryPage(tr("PlayStation Game Library"), psGrid);
}

QWidget* mainWindow::xboxPage() {
    return createLibraryPage(tr("Xbox Game Library"), xboxGrid);
}