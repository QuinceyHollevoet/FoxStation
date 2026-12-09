#include "src/ui/mainWindow.h"
#include "src/ui/messageBox.h"

#include <QAction>
#include <QDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPixmap>
#include <QProcess>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

void mainWindow::showGameOptions(const GameData &game, QWidget *anchor) {
    auto *options = new QMenu(this);
    options->setObjectName("gameOptionsMenu");
    options->setTitle(game.fileInfo.baseName());
    QAction *launchAction = options->addAction(tr("Launch Game"));
    QAction *profileAction = options->addAction(tr("Game Profile"));
    connect(options, &QMenu::aboutToShow, options, [options]() {
        for (QAction *action : options->actions()) {
            if (action->isEnabled() && !action->isSeparator()) {
                options->setActiveAction(action);
                break;
            }
        }
    });
    connect(options, &QMenu::aboutToHide, options, &QObject::deleteLater);
    connect(launchAction, &QAction::triggered, this, [this, game, options]() {
        options->close();
        QTimer::singleShot(0, this, [this, game]() {
            launchGame(game);
        });
    });
    connect(profileAction, &QAction::triggered, this, [this, game, options]() {
        options->close();
        QTimer::singleShot(0, this, [this, game]() {
            showGameProfile(game);
        });
    });

    const QPoint menuPosition = anchor
        ? anchor->mapToGlobal(anchor->rect().center())
        : mapToGlobal(rect().center());
    options->popup(menuPosition, launchAction);
}

void mainWindow::launchGame(const GameData &game) {
    const QString emulatorPath = getDirFromJson("emulator_" + game.consoleType);
    if (emulatorPath.isEmpty()) {
        MsgBox::show(this, MsgBox::Warning, tr("Emulator Not Set"),
                     tr("Choose an emulator for %1 from System -> Set Emulator.").arg(game.consoleType));
        return;
    }

    const QFileInfo emulatorInfo(emulatorPath);
    if (!emulatorInfo.isFile()) {
        MsgBox::show(this, MsgBox::Error, tr("Emulator Not Found"),
                     tr("The configured emulator could not be found:\n%1").arg(emulatorPath));
        return;
    }

    const QStringList arguments{game.fileInfo.absoluteFilePath()};
    if (QProcess::startDetached(emulatorPath, arguments, emulatorInfo.absolutePath())) {
        showMinimized();
    } else {
        MsgBox::show(this, MsgBox::Error, tr("Launch Failed"),
                     tr("Could not start the emulator:\n%1").arg(emulatorPath));
    }
}

void mainWindow::showGameProfile(const GameData &game) {
    QDialog profile(this);
    profile.setObjectName("gameProfileDialog");
    profile.setWindowTitle(game.fileInfo.baseName());
    profile.setMinimumSize(820, 560);
    profile.resize(900, 620);

    QVBoxLayout *page = new QVBoxLayout(&profile);
    page->setContentsMargins(0, 0, 0, 0);
    page->setSpacing(0);

    QWidget *hero = new QWidget(&profile);
    hero->setObjectName("gameProfileHero");
    QHBoxLayout *heroLayout = new QHBoxLayout(hero);
    heroLayout->setContentsMargins(30, 28, 30, 28);
    heroLayout->setSpacing(28);

    QLabel *cover = new QLabel(hero);
    cover->setFixedSize(190, 270);
    cover->setAlignment(Qt::AlignCenter);
    if (!game.coverThumbnail.isNull()) {
        cover->setPixmap(QPixmap::fromImage(game.coverThumbnail).scaled(
            cover->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
    } else {
        cover->setObjectName("noImagePlaceholder");
        cover->setText(tr("NO COVER ART"));
    }
    heroLayout->addWidget(cover);

    QVBoxLayout *summary = new QVBoxLayout();
    QLabel *console = new QLabel(tr("LIBRARY  /  %1").arg(game.consoleType), hero);
    console->setObjectName("gameProfileConsole");
    summary->addWidget(console);

    QLabel *title = new QLabel(game.fileInfo.baseName(), hero);
    title->setObjectName("gameProfileTitle");
    title->setWordWrap(true);
    summary->addWidget(title);

    QLabel *playStatus = new QLabel(tr("Ready to play"), hero);
    playStatus->setObjectName("gameProfileMetadata");
    summary->addWidget(playStatus);
    summary->addStretch();

    QHBoxLayout *actions = new QHBoxLayout();
    QPushButton *play = new QPushButton(tr("Play"), hero);
    play->setObjectName("gameProfilePlayButton");
    QPushButton *close = new QPushButton(tr("Back"), hero);
    play->setDefault(true);
    play->setFocus(Qt::OtherFocusReason);
    actions->addWidget(play);
    actions->addWidget(close);
    summary->addLayout(actions);
    heroLayout->addLayout(summary, 1);
    page->addWidget(hero, 3);

    QWidget *detailsPanel = new QWidget(&profile);
    detailsPanel->setObjectName("gameProfileDetails");
    QVBoxLayout *details = new QVBoxLayout(detailsPanel);
    details->setContentsMargins(32, 24, 32, 28);
    details->setSpacing(14);

    QLabel *detailsTitle = new QLabel(tr("Game details"), detailsPanel);
    detailsTitle->setObjectName("gameProfileSectionTitle");
    details->addWidget(detailsTitle);

    QGridLayout *metadata = new QGridLayout();
    metadata->setHorizontalSpacing(18);
    metadata->setVerticalSpacing(10);
    const QString coverPath = game.coverImagePath.isEmpty()
        ? tr("Not set")
        : game.coverImagePath;
    const QStringList labels{tr("Platform"), tr("Game file"), tr("Cover art")};
    const QStringList values{game.consoleType, game.fileInfo.absoluteFilePath(), coverPath};
    for (int row = 0; row < labels.size(); ++row) {
        QLabel *key = new QLabel(labels[row], detailsPanel);
        key->setObjectName("gameProfileMetadata");
        QLabel *value = new QLabel(values[row], detailsPanel);
        value->setWordWrap(true);
        value->setTextInteractionFlags(Qt::TextSelectableByMouse);
        metadata->addWidget(key, row, 0, Qt::AlignTop);
        metadata->addWidget(value, row, 1);
    }
    metadata->setColumnStretch(1, 1);
    details->addLayout(metadata);
    details->addStretch();
    page->addWidget(detailsPanel, 2);

    connect(play, &QPushButton::clicked, this, [this, game]() {
        launchGame(game);
    });
    connect(close, &QPushButton::clicked, &profile, &QDialog::reject);

    profile.exec();
}
