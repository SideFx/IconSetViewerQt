/////////////////////////////////////////////////////////////////////////////
// Name:        aboutdialog.h
// Purpose:     About dialog
// Author:      Jan Buchholz
// Created:     2026-12-06
// Changed:     2026-12-06
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QDialog>
#include <QString>
#include "constants.h"

namespace Ui {
class AboutDialog;
}

class AboutDialog : public QDialog {
    Q_OBJECT

public:
    explicit AboutDialog(QWidget *parent = nullptr);
    ~AboutDialog();

private:
    Ui::AboutDialog *ui;
    QString TxtAbout =
        "<b>" + QString(APP_NAME) + " v" + APP_VERSION + "</b><br>" +
        " (w) 2026 Jan Buchholz<br>\u2022\u2022\u2022<br>" +
        "Created with Qt Community Edition v" + qVersion() + "<br>" +
        " (https://www.qt.io).";
        
};


