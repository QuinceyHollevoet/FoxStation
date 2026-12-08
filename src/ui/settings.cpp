#include "src/ui/mainWindow.h"
#include "src/ui/messageBox.h"

#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>
#include <QStatusBar>

void mainWindow::dirButton() {
    QObject *senderObject = sender();
    if (!senderObject) return;

    QString buttonName = senderObject->objectName();
    QString path;
    QString configKey;

    if (buttonName == "gameDir") {
        path = QFileDialog::getExistingDirectory(this, tr("Select game folder"), QDir::homePath());
        configKey = "gameDir";
    }
    else if (buttonName == "coverArtDir") {
        path = QFileDialog::getExistingDirectory(this, tr("Select valid images folder"), QDir::homePath());
        configKey = "coverArtDir";
    }

    if (!path.isEmpty()) {
        if (saveConfigValue(configKey, QDir::toNativeSeparators(path)) && configKey == "gameDir") {
            reload();
        }
    }
}

void mainWindow::setEmulator(const QString &consoleType) {
#ifdef Q_OS_WIN
    const QString filter = tr("Applications (*.exe);;All files (*)");
#else
    const QString filter = tr("Applications (*)");
#endif
    const QString path = QFileDialog::getOpenFileName(
        this, tr("Select %1 emulator executable").arg(consoleType), QDir::homePath(), filter);
    if (path.isEmpty()) {
        return;
    }

    if (saveConfigValue("emulator_" + consoleType, QDir::toNativeSeparators(path))) {
        statusBar()->showMessage(
            tr("%1 emulator saved: %2").arg(consoleType, QFileInfo(path).fileName()), 5000);
    }
}

bool mainWindow::saveConfigValue(const QString &configKey, const QString &value) {
    const QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appDataDir.isEmpty() || !QDir().mkpath(appDataDir)) {
        MsgBox::show(this, MsgBox::Error, tr("Settings Error"), tr("Could not create the application settings folder."));
        return false;
    }

    const QString jsonFilePath = QDir(appDataDir).filePath("config.json");
    QJsonObject configObject;
    QFile loadFile(jsonFilePath);
    if (loadFile.exists()) {
        if (!loadFile.open(QIODevice::ReadOnly)) {
            MsgBox::show(this, MsgBox::Error, tr("Settings Error"), loadFile.errorString());
            return false;
        }

        QJsonParseError parseError;
        const QByteArray existingConfig = loadFile.readAll();
        loadFile.close();
        const QJsonDocument loadDoc = QJsonDocument::fromJson(existingConfig, &parseError);
        if (parseError.error != QJsonParseError::NoError || !loadDoc.isObject()) {
            MsgBox::show(this, MsgBox::Error, tr("Settings Error"), tr("The settings file is invalid and could not be updated."));
            return false;
        }
        configObject = loadDoc.object();
    }

    configObject[configKey] = value;
    QSaveFile saveFile(jsonFilePath);
    if (!saveFile.open(QIODevice::WriteOnly)) {
        MsgBox::show(this, MsgBox::Error, tr("Settings Error"), saveFile.errorString());
        return false;
    }

    const QByteArray json = QJsonDocument(configObject).toJson(QJsonDocument::Indented);
    if (saveFile.write(json) != json.size() || !saveFile.commit()) {
        MsgBox::show(this, MsgBox::Error, tr("Settings Error"), saveFile.errorString());
        return false;
    }
    return true;
}

QString mainWindow::getDirFromJson(const QString &configKey) {
    QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString jsonFilePath = QDir(appDataDir).filePath("config.json");

    QFile loadFile(jsonFilePath);
    if (!loadFile.open(QIODevice::ReadOnly)) {
        return ""; 
    }

    const QByteArray docData = loadFile.readAll();
    loadFile.close();

    QJsonParseError parseError;
    const QJsonDocument loadDoc = QJsonDocument::fromJson(docData, &parseError);
    if (parseError.error != QJsonParseError::NoError || !loadDoc.isObject()) {
        MsgBox::show(this, MsgBox::Error, tr("Settings Error"), tr("The settings file contains invalid JSON."));
        return "";
    }

    const QJsonObject configObject = loadDoc.object();
    const auto value = configObject.constFind(configKey);
    if (value != configObject.constEnd() && value->isString()) {
        return QDir::toNativeSeparators(value->toString());
    }

    return "";
}
