/////////////////////////////////////////////////////////////////////////////
// Name:        tableviewmodel.cpp
// Purpose:     Model for tableview
// Author:      Jan Buchholz
// Created:     2026-12-02
// Last update: 2026-12-06
/////////////////////////////////////////////////////////////////////////////

#include "tableviewmodel.h"

TableViewModel::TableViewModel(const TreeViewModel::SetData* data, int iconsPerRow, QObject* parent)
    : m_data(data), m_iconsPerRow(iconsPerRow) {}

int TableViewModel::rowCount(const QModelIndex&) const {
    if (!m_data || m_iconsPerRow <= 0) return 0;
    // ---compute number of rows---
    int totalIcons = static_cast<int>(m_data->icons.size());
    return (totalIcons + m_iconsPerRow - 1) / m_iconsPerRow;
}

int TableViewModel::columnCount(const QModelIndex&) const {
    return m_iconsPerRow;
}

QVariant TableViewModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || !m_data) return QVariant();
    // ---compute index---
    int row = index.row();
    int col = index.column();
    int iconIndex = (row * m_iconsPerRow) + col;
    // ---bounds check---
    if (iconIndex >= static_cast<int>(m_data->icons.size())) {
        return QVariant();
    }
    const auto& icon = m_data->icons[iconIndex];
    if (role == Qt::UserRole) {
        return QVariant::fromValue(icon);
    }
    return QVariant();
}

QModelIndex TableViewModel::index(int row, int column, const QModelIndex& parent) const {
    if (row < 0 || row >= rowCount() || column < 0 || column >= columnCount() || parent.isValid()) {
        return QModelIndex();
    }
    return createIndex(row, column);
}

QModelIndex TableViewModel::parent(const QModelIndex& child) const {
    return QModelIndex();
}

Qt::ItemFlags TableViewModel::flags(const QModelIndex &index) const {
    // ---enabled && selectable---
    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable;
    if (!index.isValid()) {
        return flags;
    }
    // ---any icon?---
    QVariant var = index.data(Qt::UserRole);
    if (!var.isValid() || !var.canConvert<Icon>()) {
        // ---empty cell -> remove flags---
        flags &= ~Qt::ItemIsSelectable;
        flags &= ~Qt::ItemIsEnabled;
    }
    return flags;
}

void TableViewModel::updateData(const TreeViewModel::SetData* newData) {
    if (m_data == newData) return; // ---nothing to do---
    // ---set new data---
    beginResetModel();
    m_data = newData;
    endResetModel();
}
