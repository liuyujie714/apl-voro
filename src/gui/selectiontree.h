#ifndef SELECTIONTREE_H
#define SELECTIONTREE_H
#include <QWidget>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QComboBox>
#include <QPushButton>
#include "coredata/atom.h"
#include "customtree.h"
#include "gui/datamodels/treecellmodell.h"
#include "coredata/core.h"


QT_FORWARD_DECLARE_CLASS(QTreeWidget)
QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QTreeWidgetItem)



class SelectionTree : public QWidget
{
    Q_OBJECT
public:
    SelectionTree(core *simulation, QWidget *parent = nullptr);
    void showLayers(QHash<int,Atom> *atomlist);
    void makeParents(QStringList *Lipidlist, QStringList *chainnames);
    void fill_averages();
    TreeCellModell *treeandCell;
    QComboBox *criteriaselection;
    QPushButton *makeCriteria;
    void clear();
    QStringList residues;
    void setColors(int method);
    customtree *moleculeTree;
    QLabel *label;
    QList<QTreeWidgetItem*> toplist;
    QHash<int,QTreeWidgetItem*> childlist;

private:
    QTableWidget *averages_table;
    core *simulation;
};

#endif

