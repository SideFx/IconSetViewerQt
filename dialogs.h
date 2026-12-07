/////////////////////////////////////////////////////////////////////////////
// Name:        dialogs.h
// Purpose:     Open/Save dialogs
// Author:      Jan Buchholz
// Created:     2026-04-23
// Changed:     2026-12-07
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QObject>
#include <QDialog>
#include <QMessageBox>
#include <QMainWindow>

class Dialogs : public QObject {
    Q_OBJECT

public:
    explicit Dialogs(QMainWindow *parent = nullptr);
    ~Dialogs();

    QString showOpenFileDialog(QString folder);
    QString showSaveFileDialog(QString folder, QString fileName);
    void displayErrorDialog(QString message);

    QString const FILE_FILTER_LOAD = QObject::tr("IconSet Library (*.set)");
    QString const FILE_FILTER_SAVE = QObject::tr("SVG graphics (*.svg)");
    QString const DEFAULT_SUFFIX_SAVE = ".svg";

private:
    QMainWindow* m_mainWindow;

};


