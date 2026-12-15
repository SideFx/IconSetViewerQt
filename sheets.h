/////////////////////////////////////////////////////////////////////////////
// Name:        sheets.h
// Purpose:     Details/Empty sheet
// Author:      Jan Buchholz
// Created:     2026-12-05
// Changed:     2026-12-15
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QWidget>
#include <QSvgWidget>
#include <QVBoxLayout>
#include <QListView>
#include <QLabel>
#include <QFont>
#include <QTextBrowser>
#include <QStringListModel>
#include <QApplication>
#include <QClipboard>
#include <QStandardPaths>
#include <QFile>
#include <QPainter>
#include <QFileInfo>
#include "models/treeviewmodel.h"
#include "dialogs.h"
#include "constants.h"

class BorderedSvgWidget : public QSvgWidget {
public:
    using QSvgWidget::QSvgWidget;

protected:
    void paintEvent(QPaintEvent *event) override {
        QSvgWidget::paintEvent(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, false);
        painter.setPen(QPen(QColor(0xCCCCCC), 1));
        painter.drawRect(rect().adjusted(1, 1, -1, -1));
    }
};

class DetailsSheet : public QWidget {
    Q_OBJECT

public:
    explicit DetailsSheet(QFont font, QWidget* parent = nullptr) : m_font(font) {
        createLayout();
        if (m_lastFolder.isEmpty())
            m_lastFolder = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
    }

    void setData(const Icon* data) {
        m_iconSvgData = data->data;
        m_svgDisplay->load(data->data);
        m_fileData->setText(data->file);
        m_fileName = data->file;
        if (data->height > 0 && data->width > 0) {
            m_sizeData->setText(QString::number(data->width) + "x" + QString::number(data->height));
        }
        m_tagModel->setStringList(data->tags);
        listViewSetVisibleRows(m_tagView, 3);
        m_svgData->setText(data->data);
    }

    void clearData() {
        m_svgDisplay->load(QByteArray("<svg xmlns=\"http://www.w3.org/2000/svg\" />"));
        m_fileData->clear();
        m_sizeData->clear();
        m_tagModel->setStringList({});
        m_svgData->clear();
        m_iconSvgData.clear();
        m_fileName.clear();
    }

    bool saveIcon() {
        if (!m_iconSvgData.isEmpty() > 0) {
            Dialogs dlg;
            QString dest = dlg.showSaveFileDialog(m_lastFolder, m_fileName);
            if (!dest.isEmpty()) {
                QFileInfo fileInfo(dest);
                m_lastFolder = fileInfo.path();
                QFile file(dest);
                if (!file.open(QIODevice::WriteOnly)) return false;
                file.write(m_iconSvgData);
                file.close();
                return true;
            }
        }
        return false;
    }

    bool copyIcon() {
        if (!m_iconSvgData.isEmpty() > 0) {
            QClipboard *clipboard = QApplication::clipboard();
            if (clipboard) {
                clipboard->setText(m_iconSvgData);
                return true;
            }
        }
        return false;
    }

private:
    QByteArray m_iconSvgData;
    QFont m_font;
    BorderedSvgWidget* m_svgDisplay;
    QListView* m_tagView;
    QLabel *m_file, *m_size, *m_tags, *m_data, *m_fileData, *m_sizeData, *m_preview;
    QStringListModel* m_tagModel;
    QTextBrowser* m_svgData;
    QString m_lastFolder;
    QString m_fileName;

    void createLayout() {
        setAutoFillBackground(true);
        m_tagModel = new QStringListModel(this);
        m_font.setWeight(QFont::Light);
        m_font.setPointSize(DEF_POINTSIZE);
        auto* layout = new QVBoxLayout(this);
        m_preview = new QLabel(this);
        m_preview->setFont(m_font);
        m_preview->setText("Preview:");
        layout->addWidget(m_preview);
        m_svgDisplay = new BorderedSvgWidget(this);
        m_svgDisplay->setMinimumSize(128, 128);
        m_svgDisplay->setMaximumSize(128, 128);
        layout->addWidget(m_svgDisplay);
        layout->addWidget(makeSpacer());
        m_file = new QLabel(this);
        m_file->setFont(m_font);
        m_file->setText("Filename:");
        layout->addWidget(m_file);
        m_fileData = new QLabel(this);
        m_fileData->setFont(m_font);
        layout->addWidget(m_fileData);
        layout->addWidget(makeSpacer());
        m_size = new QLabel(this);
        m_size->setFont(m_font);
        m_size->setText("Default size:");
        layout->addWidget(m_size);
        m_sizeData = new QLabel(this);
        m_sizeData->setFont(m_font);
        layout->addWidget(m_sizeData);
        layout->addWidget(makeSpacer());
        m_tags = new QLabel(this);
        m_tags->setFont(m_font);
        m_tags->setText("Tags:");
        layout->addWidget(m_tags);
        m_tagView  = new QListView(this);
        m_tagView->setFont(m_font);
        m_tagView->setModel(m_tagModel);
        layout->addWidget(m_tagView);
        layout->addWidget(makeSpacer());
        m_data = new QLabel(this);
        m_data->setFont(m_font);
        m_data->setText("SVG data:");
        layout->addWidget(m_data);
        m_svgData = new QTextBrowser(this);
        m_svgData->setAcceptRichText(false);
        m_svgData->setFont(m_font);
        layout->addWidget(m_svgData);
        layout->addStretch();
    }

    void listViewSetVisibleRows(QListView* lv, int rows) {
        lv->setUniformItemSizes(true);
        int rowHeight = lv->sizeHintForRow(0);
        if (rowHeight <= 0) rowHeight = lv->fontMetrics().height() + 1;
        int rowCount = lv->model()->rowCount();
        int r = (rowCount < rows) ? rowCount : rows;
        if (r <= 0) r = 1;
        lv->setFixedHeight(r * rowHeight + 4);
    }

    QWidget* makeSpacer() {
        QWidget *spacer = new QWidget(this);
        spacer->setMinimumHeight(5);
        spacer->setMaximumHeight(5);
        return spacer;
    }
};
