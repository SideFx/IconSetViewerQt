/////////////////////////////////////////////////////////////////////////////
// Name:        mainwindow.cpp
// Purpose:     The main window
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-10
/////////////////////////////////////////////////////////////////////////////

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileInfo>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QGuiApplication>
#include <QLabel>
#include <QSvgRenderer>
#include <QStandardPaths>
#include <QTimer>
#include "jbpreferences.h"
#include "conversions.h"
#include "constants.h"
#include "layout.h"
#include "aboutdialog.h"
#include "thememanager.hpp"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    if (!m_goLib.load()) {
        QApplication::quit();
    }
    ui->setupUi(this);
    setMinimumSize(800, 600);
    setWindowTitle(QString(APP_NAME) + " v" + APP_VERSION);
    m_font = loadCustomFont(":/font/assets/Akt.ttf");
    ThemeManager::applyTheme(ThemeManager::Theme::Light);
    createLayout();
    setCentralWidget(m_mainSplitter);
    ui->menuFile->addAction(ui->actionFileOpen);
    ui->menuFile->addSeparator();
    ui->menuFile->addAction(ui->actionFileQuit);
    ui->menuHelp->addAction(ui->actionHelpAbout);
    connect(ui->actionFileOpen, &QAction::triggered, this, &MainWindow::onOpenFile);
    connect(ui->actionFileQuit, &QAction::triggered, this, &MainWindow::onAppQuit);
    connect(ui->actionExpand, &QAction::triggered, this, &MainWindow::onTreeExpand);
    connect(ui->actionCollapse, &QAction::triggered, this, &MainWindow::onTreeCollapse);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onSave);
    connect(ui->actionCopy, &QAction::triggered, this, &MainWindow::onCopy);
    connect(ui->actionHelpAbout, &QAction::triggered, this, &MainWindow::onAbout);
    connect(m_treeView->selectionModel(), &QItemSelectionModel::currentChanged, this,
            &MainWindow::onSelectionChanged);
    connect(m_tableView, &QTableView::clicked, this, &MainWindow::onItemSelected);
    loadSettings();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::createLayout() {
    ui->actionCollapse->setIcon(QIcon(":/tb/assets/TB_Collapse.svg"));
    ui->actionCopy->setIcon(QIcon(":/tb/assets/TB_Copy.svg"));
    ui->actionExpand->setIcon(QIcon(":/tb/assets/TB_Expand.svg"));
    ui->actionFileOpen->setIcon(QIcon(":/tb/assets/TB_Open.svg"));
    ui->actionSave->setIcon(QIcon(":/tb/assets/TB_Save.svg"));
    m_mainSplitter = new QSplitter(this);
    m_mainSplitter->setObjectName("mainSplitter");
    m_mainSplitter->setOrientation(Qt::Horizontal);
    m_mainSplitter->setAutoFillBackground(true);
    m_leftContainer = new QFrame(m_mainSplitter);
    m_leftContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_centerContainer = new QFrame(m_mainSplitter);
    m_rightContainer = new QFrame(m_mainSplitter);
    m_rightContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    QVBoxLayout *leftLayout = new QVBoxLayout(m_leftContainer);
    m_leftToolBar = new QToolBar(m_leftContainer);
    m_leftToolBar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_leftToolBar->setIconSize(QSize(DEF_TB_ICONSIZE, DEF_TB_ICONSIZE));
    m_leftToolBar->setFixedHeight(DEF_TB_HEIGHT);
    m_leftToolBar->setStyleSheet("QToolBar { border: none; background: transparent; }");
    m_leftToolBar->addAction(ui->actionFileOpen);
    m_leftToolBar->addSeparator();
    m_leftToolBar->addAction(ui->actionExpand);
    m_leftToolBar->addAction(ui->actionCollapse);
    m_rightToolBar = new QToolBar(m_rightContainer);
    m_rightToolBar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_rightToolBar->setIconSize(QSize(DEF_TB_ICONSIZE, DEF_TB_ICONSIZE));
    m_rightToolBar->setFixedHeight(DEF_TB_HEIGHT);
    m_rightToolBar->setStyleSheet("QToolBar { border: none; background: transparent; }");
    m_rightToolBar->addAction(ui->actionCopy);
    m_rightToolBar->addSeparator();
    m_rightToolBar->addAction(ui->actionSave);
    m_treeView = new QTreeView(m_leftContainer);
    m_treeView->setRootIsDecorated(true);
    QFont f = m_font;
    f.setWeight(QFont::Light);
    f.setPointSize(DEF_POINTSIZE);
    m_treeView->setFont(f);
    m_treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_treeModel = new TreeViewModel(this);
    m_treeView->setModel(m_treeModel);
    m_treeView->setItemDelegate(new SpacingDelegate(m_treeView));
    leftLayout->addWidget(m_leftToolBar);
    leftLayout->addWidget(m_treeView);
    QVBoxLayout *rightLayout = new QVBoxLayout(m_rightContainer);
    rightLayout->addWidget(m_rightToolBar);
    m_sheets = new QStackedWidget(m_rightContainer);
    rightLayout->addWidget(m_sheets);
    m_detailsSheet = new DetailsSheet(m_font, m_sheets);
    m_sheets->addWidget(m_detailsSheet);
    m_sheets->setCurrentWidget(m_detailsSheet);
    m_leftContainer->setLayout(leftLayout);
    m_rightContainer->setLayout(rightLayout);
    QVBoxLayout *centerLayout = new QVBoxLayout(m_centerContainer);
    m_centerContainer->setLayout(centerLayout);
    m_centerToolBar = new QToolBar(m_centerContainer);
    m_centerToolBar->setStyleSheet("QToolBar { border: none; background: transparent; }");
    m_centerToolBar->setFixedHeight(DEF_TB_HEIGHT);
    QLabel *lblType = new QLabel(m_centerToolBar);
    lblType->setFont(f);
    lblType->setText("Type of set: ");
    m_centerToolBar->addWidget(lblType);
    m_lblType = new QLabel(m_centerToolBar);
    m_lblType->setFont(f);
    m_lblType->setMinimumWidth(80);
    m_centerToolBar->addWidget(m_lblType);
    QWidget* spacer1 = new QWidget(m_centerToolBar);
    spacer1->setMinimumWidth(10);
    m_centerToolBar->addWidget(spacer1);
    QLabel *lblSets = new QLabel(m_centerToolBar);
    lblSets->setFont(f);
    lblSets->setText("Number of child iconsets: ");
    m_centerToolBar->addWidget(lblSets);
    m_lblSets = new QLabel(m_centerToolBar);
    m_lblSets->setFont(f);
    m_lblSets->setMinimumWidth(50);
    m_centerToolBar->addWidget(m_lblSets);
    QWidget* spacer2 = new QWidget(m_centerToolBar);
    spacer2->setMinimumWidth(10);
    m_centerToolBar->addWidget(spacer2);
    QLabel *lblNumber = new QLabel(m_centerToolBar);
    lblNumber->setFont(f);
    lblNumber->setText("Number of icons: ");
    m_centerToolBar->addWidget(lblNumber);
    m_lblNumber = new QLabel(m_centerToolBar);
    m_lblNumber->setFont(f);
    m_centerToolBar->addWidget(m_lblNumber);
    centerLayout->addWidget(m_centerToolBar);
    m_tableView = new QTableView(m_centerContainer);
    m_tableView->verticalHeader()->hide();
    m_tableView->horizontalHeader()->hide();
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_tableView->setMouseTracking(true);
    m_tableModel = new TableViewModel(nullptr, DEF_ICONS_PER_ROW, this);
    m_tableView->setModel(m_tableModel);
    m_tableView->setItemDelegate(new IconDelegate(m_tableView));
    m_tableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    m_tableView->verticalHeader()->setDefaultSectionSize(64);
    m_tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    m_tableView->horizontalHeader()->setDefaultSectionSize(64);
    m_tableView->setShowGrid(true);
    centerLayout->addWidget(m_tableView);
    m_mainSplitter->addWidget(m_leftContainer);
    m_mainSplitter->addWidget(m_centerContainer);
    m_mainSplitter->addWidget(m_rightContainer);
    m_mainSplitter->setHandleWidth(3);
    m_mainSplitter->setStretchFactor(0, 1); // left
    m_mainSplitter->setStretchFactor(1, 2); // center
    m_mainSplitter->setStretchFactor(2, 1); // right
    m_mainSplitter->setChildrenCollapsible(false);
    m_statusBar = new QStatusBar(this);
    m_statusBar->setAutoFillBackground(true);
    setStatusBar(m_statusBar);
}

void MainWindow::openFile(const QString &filePath) {
    bringToFront();
    if (m_handleFileOpen) return;
    m_handleFileOpen = true;
    std::string raw = m_goLib.ImportIconSet(toStandardString(filePath));
    m_svglib = parseSvgIconLib(raw);
    m_handleFileOpen = false;
    if (checkStatus()) {
        setData();
    }
}

void MainWindow::onOpenFile() {
    QString fName = mc_dialogs.showOpenFileDialog(m_lastFolder);
    if (!fName.isEmpty()) {
        QFileInfo fileInfo(fName);
        m_lastFolder = fileInfo.path();
        m_fileName = fileInfo.fileName();
        std::string raw = m_goLib.ImportIconSet(toStandardString(fName));
        m_svglib = parseSvgIconLib(raw);
        if (checkStatus()) {
            setData();
        }
    }
}

bool MainWindow::checkStatus() {
    if (m_svglib.message.code == NoError) return true;
    QString message = toQString(m_svglib.message.message);
    QString error = toQString(m_svglib.message.error);
    if (!error.isEmpty()) message = message + "\n" + error;
    Dialogs dlg;
    dlg.displayErrorDialog(message);
    return false;
}

void MainWindow::onTreeCollapse() {
    if (m_treeModel->rowCountAbs() > 1) {
        m_treeView->collapseAll();
        setFirstRow();
    }
}

void MainWindow::onTreeExpand() {
    if (m_treeModel->rowCountAbs() > 1) {
        m_treeView->expandAll();
        setFirstRow();
    }
}

void MainWindow::onSelectionChanged(const QModelIndex& current, const QModelIndex& previous) {
    if (!current.isValid()) return;
    m_detailsSheet->clearData();
    loadIconsForItem(current);
}

void MainWindow::onItemSelected(const QModelIndex& index) {
    selectItem(index);
}

void MainWindow::onSave() {
    if (m_detailsSheet->saveIcon()) {
        m_statusBar->showMessage("\tIcon saved.", DEF_MESSAGE_DURATION);
    }
}

void MainWindow::onCopy() {
    if (m_detailsSheet->copyIcon()) {
        m_statusBar->showMessage("\tIcon data copied to clipboard.", DEF_MESSAGE_DURATION);
    }
}

void MainWindow::onAppQuit() {
    QApplication::quit();
}

void MainWindow::onAbout() {
    AboutDialog dlg;
    dlg.setParent(this);
    int pw = width();
    int ph = height() + DEF_TB_HEIGHT;
    int mw = dlg.width();
    int mh = dlg.height();
    if (pw >= mw && ph >= mh) {
        dlg.move((pw - mw) / 2, (ph - mh) / 2);
    }
    dlg.exec();
}

void MainWindow::setData() {
    auto* sel = m_treeView->selectionModel();
    if (!sel) { return; }
    m_treeView->selectionModel()->blockSignals(true);
    m_treeModel->setData(m_svglib.svgiconset);
    if (m_treeModel->rowCount() > 0) {
        m_treeView->expandAll();
        setFirstRow();
    }
    m_treeView->selectionModel()->blockSignals(false);
    m_treeView->setFocus();
}

void MainWindow::setFirstRow() {
    QModelIndex first = m_treeModel->index(0, 0, m_treeView->rootIndex());
    if (first.isValid()) {
        m_treeView->selectionModel()->select(
            first,
            QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows
            );
        m_treeView->setCurrentIndex(first);
        m_treeView->scrollTo(first);
        loadIconsForItem(first);
        m_tableView->clearSelection();
        m_detailsSheet->clearData();
    }
}

void MainWindow::saveSettings() {
    JBPreferences prefs{};
    prefs.PushArray(SET_WGEOMETRY, saveGeometry());
    prefs.PushArray(SET_WSTATE, saveState(0));
    prefs.PushString(SET_LASTFOLDER, m_lastFolder);
    prefs.PushArray(SET_SASH_STATE, m_mainSplitter->saveState());
    prefs.SavePreferencesToDefaultLocation(SET_COMPANY, APP_NAME);
}

void MainWindow::loadSettings() {
    JBPreferences prefs;
    if (prefs.LoadPreferencesFromDefaultLocation(SET_COMPANY, APP_NAME)) {
        try {
            restoreGeometry(prefs.PopArray(SET_WGEOMETRY));
            restoreState(prefs.PopArray(SET_WSTATE));
            m_lastFolder = prefs.PopString(SET_LASTFOLDER);
            m_mainSplitter->restoreState(prefs.PopArray(SET_SASH_STATE));
        } catch (...) {}
    }
    if (m_lastFolder.isEmpty())
        m_lastFolder = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
}

void MainWindow::bringToFront() {
    if (isMinimized()) showNormal();
    raise();
    activateWindow();
#ifdef Q_OS_WIN
    HWND hwnd = reinterpret_cast<HWND>(winId());
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    SetForegroundWindow(hwnd);
#endif
}

void MainWindow::closeEvent(QCloseEvent *e) {
    saveSettings();
    e->accept();
}

void MainWindow::selectItem(const QModelIndex& index) {
    QVariant var = index.data(Qt::UserRole);
    if (var.isValid() && var.canConvert<Icon>()) {
        Icon icon = var.value<Icon>();
        m_detailsSheet->setData(&icon);
    }
}

void MainWindow::loadIconsForItem(const QModelIndex &sourceIndex) {
    m_lblType->clear();
    m_lblNumber->clear();
    m_lblSets->clear();
    TreeViewModel::SetNode* node = m_treeModel->itemAt(sourceIndex);
    if (!node) return;
    const TreeViewModel::SetData *set = m_treeModel->iconSetData(node);
    if (!set) return;
    m_lblType->setText(set->type);
    m_lblNumber->setText(QString::number(set->icons.size()));
    m_lblSets->setText(QString::number(node->sets.size()));
    m_tableModel->updateData(set);
    m_tableView->resizeRowsToContents();
    QModelIndex idx = m_tableModel->index(0, 0, m_tableView->rootIndex());
    if (idx.isValid()) {
        m_tableView->selectionModel()->select(idx, QItemSelectionModel::ClearAndSelect);
        selectItem(idx);
    }
}
