/////////////////////////////////////////////////////////////////////////////
// Name:        treeviewmodel.h
// Purpose:     Model for treeview
// Author:      Jan Buchholz
// Created:     2026-12-02
// Last update: 2026-12-10
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QAbstractItemModel>
#include "../libiconset/cpp-client/jbparser.hpp"

struct Icon {
    QString file;
    int height = 0;
    QStringList tags;
    int width = 0;
    QByteArray data;
};
Q_DECLARE_METATYPE(Icon)

class TreeViewModel : public QAbstractItemModel {
    Q_OBJECT

public:
    explicit TreeViewModel(QObject *parent = nullptr);

    enum Column {
        Name = 0,
        ColumnCount
    };

    struct Node {
        QString type;
        Node *parent = nullptr;
        virtual ~Node() = default;
    };

    struct SetData {
        QString designer;
        QString id;
        QString name;
        QString type;
        QString version;
        QVector<Icon> icons;
    };

    struct SetNode : Node {
        SetData data;
        std::vector<SetNode*> sets;
        SetNode(QString t) {
            type = t;
        }
    };

    void setData(const SVGIconSet& data);
    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    SetNode* itemAt(const QModelIndex& index = QModelIndex()) const;
    const std::vector<TreeViewModel::SetNode*>* rootNodes() const;
    const TreeViewModel::SetData* iconSetData(const Node* node) const;
    int rowCountAbs() const;
    void clearModel();

private:
    std::vector<SetNode*> m_sets;
    void deleteNodeRecursively(Node* node);
    void deleteAllNodes();
    void addSet(const SVGIconSet& set, SetNode* parent);
    int totalSets = 0;
};

