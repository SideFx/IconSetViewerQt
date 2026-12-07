/////////////////////////////////////////////////////////////////////////////
// Name:        layout.h
// Purpose:     Font loader && Delegates
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-05
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QFontDatabase>
#include <QFont>
#include <QString>
#include <QStringList>
#include <QApplication>
#include <QStyledItemDelegate>
#include <QStyleOptionViewItem>
#include <QPainter>
#include <QSvgRenderer>
#include "models/treeviewmodel.h"
#include "constants.h"

inline QFont loadCustomFont(const QString& fontResourcePath) {
    int fontId = QFontDatabase::addApplicationFont(fontResourcePath);
    if (fontId != -1) {
        QStringList families = QFontDatabase::applicationFontFamilies(fontId);
        if (!families.isEmpty()) {
            QFont font = QFont(families.at(0));
            return font;
        }
    }
    return QApplication::font();
}

class SpacingDelegate : public QStyledItemDelegate {
public:
    explicit SpacingDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}
    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        // ---default height---
        QSize size = QStyledItemDelegate::sizeHint(option, index);
        // ---padding 10---
        int extraPadding = 10;
        size.setHeight(size.height() + extraPadding);
        return size;
    }
};

class IconDelegate : public QStyledItemDelegate {
public:
    explicit IconDelegate(QObject* parent = nullptr) : QStyledItemDelegate(parent) {}

    void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        // ---get Icon struct---
        QVariant var = index.data(Qt::UserRole);
        if (!var.isValid() || !var.canConvert<Icon>()) {
            return;
        }
        Icon icon = var.value<Icon>();
        painter->save();
        // ---backgroud-color for selection (mouse click)---
        if (option.state & QStyle::State_Selected) {
            QColor selectionColor = QColor(0x989898);
            painter->fillRect(option.rect, selectionColor);
        }
        // ---backgound-color for mouse hover---
        else if (option.state & QStyle::State_MouseOver) {
            QColor hoverColor = QColor(0xDCDCDC);
            painter->fillRect(option.rect, hoverColor);
        }
        QSvgRenderer renderer(icon.data);
        // ---padding---
        QRect targetRect = option.rect.adjusted(5, 5, -5, -5);
        renderer.render(painter, targetRect);
        painter->restore();
    }

    QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override {
        return QSize(DEF_GRIDSIZE, DEF_GRIDSIZE);
    }
};