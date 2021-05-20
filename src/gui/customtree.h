#ifndef CUSTOMTREE_H
#define CUSTOMTREE_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QTreeWidget>
#include <QColorDialog>


class customtree : public QTreeWidget
{
     Q_OBJECT

public:
    customtree(QWidget*);
    QMenu *menu;
    QAction *coloract;
    void mousePressEvent(QMouseEvent *event);
    void mouseDoubleClickEvent(QMouseEvent *event);
    QList<QTreeWidgetItem*> allitems();
    QStringList residues;

private:
    bool ctrl, shift;
    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);

signals:
    void showItemMenu();
};

#endif // CUSTOMTREE_H
