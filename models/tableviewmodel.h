/////////////////////////////////////////////////////////////////////////////
// Name:        tableviewmodel.h
// Purpose:     Model for tableview
// Author:      Jan Buchholz
// Created:     2026-12-02
// Last update: 2026-12-06
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QAbstractItemModel>
#include "treeviewmodel.h"


class TableViewModel : public QAbstractItemModel {
    Q_OBJECT

public:
    explicit TableViewModel(const TreeViewModel::SetData* data, int iconsPerRow, QObject* parent = nullptr);
    int rowCount(const QModelIndex& = {}) const override;
    int columnCount(const QModelIndex& = {}) const override;
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    void updateData(const TreeViewModel::SetData* newData);

private:
    const TreeViewModel::SetData* m_data;
    int m_iconsPerRow;
};


