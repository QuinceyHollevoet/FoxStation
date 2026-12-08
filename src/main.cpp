#include "src/ui/mainWindow.h"
#include <QApplication>
#include <QPixmapCache>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QPixmapCache::setCacheLimit(512 * 1024);
    mainWindow window;
    window.show();

    return app.exec();
}
