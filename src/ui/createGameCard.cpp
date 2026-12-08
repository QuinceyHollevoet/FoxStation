#include "src/ui/mainWindow.h"

#include <QGridLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QPixmapCache>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QThread>
#include <QVBoxLayout>
#include <QWidget>

void mainWindow::startGameScanner() {
    QString savedPath = getDirFromJson("gameDir");
    QString globalCoversPath = getDirFromJson("coverArtDir");
    QThread *workerThread = new QThread(this);
    GameScanner *scanner = new GameScanner(savedPath, globalCoversPath);
    scanner->moveToThread(workerThread);

    connect(workerThread, &QThread    ::started,   scanner,      &GameScanner::startScan);
    connect(scanner,      &GameScanner::gameFound, this,         &mainWindow ::processDiscoveredGame);
    connect(scanner,      &GameScanner::finished,  workerThread, &QThread    ::quit);
    connect(scanner,      &GameScanner::finished,  scanner,      &QObject    ::deleteLater);
    connect(workerThread, &QThread    ::finished,  workerThread, &QObject    ::deleteLater);

    workerThread->start();
}

void mainWindow::reload() {
    auto clearGridLayout = [](QGridLayout* grid) {
        if (!grid) return;
        
        QLayoutItem* item;
        while ((item = grid->takeAt(0)) != nullptr) {
            if (QWidget* widget = item->widget()) {
                widget->deleteLater();
            }

            delete item;
        }
    };

    clearGridLayout(this->homeGrid);
    clearGridLayout(this->psGrid);
    clearGridLayout(this->xboxGrid);
    clearGridLayout(this->nintendoGrid);

    this->homeRow      = 0; this->homeCol      = 0;
    this->psRow        = 0; this->psCol        = 0;
    this->xboxRow      = 0; this->xboxCol      = 0;
    this->nintendoRow  = 0; this->nintendoCol  = 0;

    this->scannedGamePaths.clear(); 

    this->startGameScanner();
}

void mainWindow::processDiscoveredGame(const GameData &game) {
    
    QString gamePath = game.fileInfo.absoluteFilePath();

    if (this->scannedGamePaths.contains(gamePath)) {
        return; 
    }
    this->scannedGamePaths.insert(gamePath);

    QString cacheKey = "masked_thumb_" + gamePath;
    QPixmap optimizedThumb;

    if (!QPixmapCache::find(cacheKey, &optimizedThumb)) {
        if (!game.coverThumbnail.isNull()) {
            optimizedThumb = QPixmap::fromImage(game.coverThumbnail);
            QPixmapCache::insert(cacheKey, optimizedThumb);
        }
    }

    createGameCard(homeGrid, homeRow, homeCol, game, optimizedThumb);

    if (game.consoleType.startsWith("PS")) {
        createGameCard(psGrid, psRow, psCol, game, optimizedThumb);
    } else if (game.consoleType.startsWith("XBOX")) {
        createGameCard(xboxGrid, xboxRow, xboxCol, game, optimizedThumb);
    } else {
        createGameCard(nintendoGrid, nintendoRow, nintendoCol, game, optimizedThumb);
    }
}

void mainWindow::createGameCard(QGridLayout *targetGrid, int &row, int &col, const GameData &game, const QPixmap &preBakedThumb) {

    if (!targetGrid) return;
         
    QWidget *scrollContent = targetGrid->parentWidget();
    QPushButton *gameCard = new QPushButton(scrollContent);
    gameCard->setFixedSize(200, 300);
    gameCard->setObjectName("gameCardWidget");

    QLabel *coverLabel = new QLabel(gameCard);
    coverLabel->setGeometry(1, 1, gameCard->width() - 2, gameCard->height() - 2);
    coverLabel->setAlignment(Qt::AlignCenter);

    if (preBakedThumb.width() > 0 && preBakedThumb.height() > 0) {
        coverLabel->setPixmap(preBakedThumb.scaled(coverLabel->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        coverLabel->setText("");
        coverLabel->setObjectName("gameCardCover");
    } else {
        coverLabel->setPixmap(QPixmap());
        coverLabel->setText("NO IMAGE");
        coverLabel->setObjectName("noImagePlaceholder");
    }
    coverLabel->lower();

    QVBoxLayout *cardLayout = new QVBoxLayout(gameCard);
    cardLayout->setContentsMargins(12, 12, 12, 12);
    cardLayout->addStretch(); 

    QLabel *gameTitle = new QLabel(game.fileInfo.baseName(), gameCard);
    gameTitle->setWordWrap(true);
    gameTitle->setAlignment(Qt::AlignCenter);
    gameTitle->setObjectName("gameCardTitle");
    cardLayout->addWidget(gameTitle);

    connect(gameCard, &QPushButton::clicked, this, [this, game, gameCard]() {
        showGameOptions(game, gameCard);
    });

    targetGrid->addWidget(gameCard, row, col + 1);

    col++;
    if (col >= columnCount) {
        col = 0;
        row++;
    }
}
