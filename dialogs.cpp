/////////////////////////////////////////////////////////////////////////////
// Name:        dialogs.cpp
// Purpose:     Open/Save dialogs
// Author:      Jan Buchholz
// Created:     2026-04-23
// Changed:     2026-12-07
/////////////////////////////////////////////////////////////////////////////

#include "dialogs.h"
#include <QFileDialog>
#include "constants.h"

Dialogs::Dialogs(QMainWindow *parent) : QObject(parent), m_mainWindow(parent) {}
Dialogs::~Dialogs() {};

QString Dialogs::showOpenFileDialog(QString folder) {
    QFileDialog openDialog;
    QString fileName = "";
    openDialog.setParent(m_mainWindow, Qt::Dialog|
                                           Qt::WindowSystemMenuHint|
                                           Qt::WindowCloseButtonHint|
                                           Qt::WindowTitleHint|
                                           Qt::CustomizeWindowHint);
    openDialog.setDirectory(folder);
    openDialog.setAcceptMode(QFileDialog::AcceptOpen);
    openDialog.setFileMode(QFileDialog::ExistingFile);
    openDialog.setOptions(QFileDialog::DontUseNativeDialog | QFileDialog::ReadOnly);
    openDialog.setNameFilter(FILE_FILTER_LOAD);
    openDialog.setViewMode(QFileDialog::Detail);
    if (openDialog.exec() == QDialog::Accepted) {
        QStringList files = openDialog.selectedFiles();
        if (!files.empty()) fileName = files.first();
        return fileName;
    }
    return QString();
}

QString Dialogs::showSaveFileDialog(QString folder, QString fileName) {
    QFileDialog saveDialog;
    saveDialog.setParent(m_mainWindow, Qt::Dialog|
                                       Qt::WindowSystemMenuHint|
                                       Qt::WindowCloseButtonHint|
                                       Qt::WindowTitleHint|
                                       Qt::CustomizeWindowHint);
    saveDialog.setDirectory(folder);
    saveDialog.setAcceptMode(QFileDialog::AcceptSave);
    saveDialog.setFileMode(QFileDialog::AnyFile);
    saveDialog.setNameFilter(FILE_FILTER_SAVE);
    saveDialog.setDefaultSuffix(DEFAULT_SUFFIX_SAVE);
    saveDialog.setOption(QFileDialog::DontUseNativeDialog, true);
    saveDialog.setViewMode(QFileDialog::Detail);
    saveDialog.selectFile(fileName);
    if (saveDialog.exec() == QDialog::Accepted) {
        QStringList files = saveDialog.selectedFiles();
        if (!files.empty()) fileName = files.first();
        return fileName;
    }
    return QString();
}

void Dialogs::displayErrorDialog(QString message) {
    QMessageBox msg;
    msg.setParent(m_mainWindow, Qt::Dialog|
                                    Qt::WindowSystemMenuHint|
                                    Qt::WindowCloseButtonHint|
                                    Qt::WindowTitleHint|
                                    Qt::CustomizeWindowHint|
                                    Qt::MSWindowsFixedSizeDialogHint);
    msg.setWindowModality(Qt::WindowModal);
    msg.setText(message);
    msg.setWindowTitle(APP_NAME);
    msg.setStandardButtons(QMessageBox::Ok);
    msg.setIcon(QMessageBox::Critical);
    msg.exec();
}

