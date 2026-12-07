/////////////////////////////////////////////////////////////////////////////
// Name:        iconsetapplication.h
// Purpose:     App
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-01
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QApplication>
#include <QLocalServer>

class MainWindow;

class IconSetApplication : public QApplication {
    Q_OBJECT

public:
    IconSetApplication(int &argc, char **argv) : QApplication(argc, argv) {}
    void setMainWindow(MainWindow *window);
    bool sendFileToRunningInstance(const QString& fileName);
    void startLocalServer(MainWindow *window);

protected:
    bool event(QEvent *event) override;

private:
    MainWindow* m_mainWindow = nullptr;
    QString m_pendingFilePath;
    QLocalServer* m_localServer = nullptr;
    const QString m_serverName = "org.janbuchholz.iconsetviewer.lock";
};

