/////////////////////////////////////////////////////////////////////////////
// Name:        mainwindow.h
// Purpose:     The main window
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-10
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QMainWindow>
#include <QSplitter>
#include <QToolBar>
#include <QTreeView>
#include <QTableView>
#include <QCloseEvent>
#include <qsvgwidget.h>
#include <QStackedWidget>
#include "dialogs.h"
#include "sheets.h"
#include "libiconset/cpp-client/jbparser.hpp"
#include "libiconset/cpp-client/jbgolib.hpp"
#include "models/treeviewmodel.h"
#include "models/tableviewmodel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void openFile(const QString &filePath);
    bool m_handleFileOpen;

private:
    Ui::MainWindow *ui;
    void closeEvent(QCloseEvent *e) override;
    void createLayout();
    void setData();
    void bringToFront();
    void saveSettings();
    void loadSettings();
    void setFirstRow();
    bool checkStatus();
    void selectItem(const QModelIndex& index);

    QString m_lastFolder;
    QString m_fileName;
    Dialogs mc_dialogs;
    GoLib m_goLib;
    SVGIconLibrary m_svglib;
    QSplitter *m_mainSplitter;
    QToolBar *m_leftToolBar, *m_rightToolBar, *m_centerToolBar;
    QFrame *m_centerContainer, *m_leftContainer, *m_rightContainer;
    QTreeView *m_treeView;
    QTableView *m_tableView;
    TreeViewModel *m_treeModel;
    TableViewModel *m_tableModel;
    QLabel *m_lblType, *m_lblNumber, *m_lblSets;
    QStackedWidget *m_sheets;
    DetailsSheet* m_detailsSheet;
    QFont m_font;
    QStatusBar* m_statusBar;

private slots:
    void onOpenFile();
    void onTreeCollapse();
    void onTreeExpand();
    void onSave();
    void onCopy();
    void onAppQuit();
    void onAbout();
    void onSelectionChanged(const QModelIndex& current, const QModelIndex& previous);
    void onItemSelected(const QModelIndex& index);
    void loadIconsForItem(const QModelIndex& sourceIndex);
};

