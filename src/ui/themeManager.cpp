#include "src/ui/mainWindow.h"
#include "src/ui/toggleTheme.h"

#include <QEvent>

bool mainWindow::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonDblClick) {
        SwitchButton *toggleThemeSwitch = watched->findChild<SwitchButton *>("themeSwitch");
        if (toggleThemeSwitch) {
            toggleThemeSwitch->setChecked(!toggleThemeSwitch->isChecked());
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}
