/////////////////////////////////////////////////////////////////////////////
// Name:        treeviewmodel.cpp
// Purpose:     Model for treeview
// Author:      Jan Buchholz
// Created:     2026-12-02
// Last update: 2026-12-10
/////////////////////////////////////////////////////////////////////////////

#include "treeviewmodel.h"
#include "../conversions.h"

TreeViewModel::TreeViewModel(QObject *parent) : QAbstractItemModel{parent} {}

void TreeViewModel::setData(const SVGIconSet& data) {
    beginResetModel();
    deleteAllNodes();
    addSet(data, nullptr); // ---the first set has no parent---
    endResetModel();
}

QModelIndex TreeViewModel::index(int row, int column, const QModelIndex& parent) const {
    if (row < 0 || column < 0 || column >= ColumnCount) return QModelIndex();
    if (!parent.isValid()) {
        if (row >= (int)m_sets.size()) return QModelIndex();
        return createIndex(row, column, static_cast<Node*>(m_sets[row]));
    }
    Node *node = static_cast<Node*>(parent.internalPointer());
    auto *set = static_cast<SetNode*>(node);
    if (row >= (int)set->sets.size()) return QModelIndex();
    return createIndex(row, column, static_cast<Node*>(set->sets[row]));
}

QModelIndex TreeViewModel::parent(const QModelIndex& child) const {
    if (!child.isValid()) return QModelIndex();
    Node *node = static_cast<Node*>(child.internalPointer());
    if (!node->parent) return QModelIndex();
    Node *parentNode = node->parent;
    int row = 0;
    SetNode* parentSet = static_cast<SetNode*>(parentNode);
    auto it = std::find(parentSet->sets.begin(), parentSet->sets.end(), node);
    if (it != parentSet->sets.end()) {
        row = std::distance(parentSet->sets.begin(), it);
    }
    return createIndex(row, 0, parentNode);
}

int TreeViewModel::rowCount(const QModelIndex& parent) const {
    if (!parent.isValid()) return static_cast<int>(m_sets.size());
    Node *node = static_cast<Node*>(parent.internalPointer());
    auto *s = static_cast<SetNode*>(node);
    return static_cast<int>(s->sets.size());
}

int TreeViewModel::rowCountAbs() const {
    return totalSets;
}

int TreeViewModel::columnCount(const QModelIndex& parent) const {
    return ColumnCount;
}

QVariant TreeViewModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid()) return QVariant();
    if (role == Qt::DisplayRole) {
        Node *node = static_cast<Node*>(index.internalPointer());
        auto *set = static_cast<SetNode*>(node);
        switch (index.column()) {
            case Name: return set->data.name;
            default: return QVariant();
        }
    }
    return QVariant();
}

QVariant TreeViewModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole) return QVariant();
    if (section == Name) return "Name:";
    return QVariant();
}

TreeViewModel::SetNode* TreeViewModel::itemAt(const QModelIndex& index) const {
    if (!index.isValid()) return nullptr;
    return static_cast<SetNode*>(index.internalPointer());
}

const std::vector<TreeViewModel::SetNode*>* TreeViewModel::rootNodes() const {
    return &m_sets;
}

const TreeViewModel::SetData* TreeViewModel::iconSetData(const Node* node) const {
    return &static_cast<const TreeViewModel::SetNode*>(node)->data;
}

void TreeViewModel::clearModel() {
    beginResetModel();
    deleteAllNodes();
    endResetModel();
}

void TreeViewModel::deleteNodeRecursively(Node* node) {
    if (!node) return;
    SetNode* setNode = static_cast<SetNode*>(node);
    for (SetNode* child : setNode->sets) {
        deleteNodeRecursively(child);
    }
    delete node;
}

void TreeViewModel::deleteAllNodes() {
    for (auto* rootNode : m_sets) {
        deleteNodeRecursively(rootNode);
    }
    m_sets.clear();
    totalSets = 0;
}

void TreeViewModel::addSet(const SVGIconSet& set, SetNode* parent) {
    QString t = toQString(set.type);
    auto *node = new SetNode(t);
    node->data.name = toQString(set.name);
    node->data.designer = toQString(set.designer);
    node->data.id = toQString(set.id);
    node->data.version = toQString(set.version);
    node->data.type = toQString(set.type);
    node->parent = parent;
    totalSets++;
    // ---icon data---
    for (const auto &i : set.icons) {
        Icon icon;
        icon.file = toQString(i.file);
        icon.height = i.height;
        icon.width = i.width;
        for (const auto &g : i.tags) {
            icon.tags.append(toQString(g));
        }
        icon.data = toQByteArray(i.data);
        node->data.icons.push_back(icon);
    }
    // ---recursively add child sets---
    for (const auto &s : set.sets) {
        addSet(*s, node);
    }
    if (parent) {
        // ---apend to parent's sets---
        parent->sets.push_back(node);
    } else {
        // ---root element---
        m_sets.push_back(node);
    }
}
