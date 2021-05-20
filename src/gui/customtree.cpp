#include "customtree.h"

customtree::customtree(QWidget *parent) : QTreeWidget(parent)
{
    ctrl = false;
    shift = false;
}


void customtree::mousePressEvent(QMouseEvent *event)
{
    if (event->button()== Qt::RightButton)
    {
        QTreeWidgetItem *item = itemAt(event->pos());
        if(item && item->parent() && ((item->parent()->text(0).compare("Lipids")==0) ||item->parent()->text(0).compare("Proteins")==0))
        {
            QList<QTreeWidgetItem*> items = selectedItems();
            QColor mycolor = Qt::white;
            mycolor = QColorDialog::getColor(Qt::white, this);
            item->setBackground(0,mycolor);

            emit showItemMenu();
            foreach(QTreeWidgetItem *it, items)
            {
                it->setSelected(true);
                it->setCheckState(2,Qt::Checked);
            }
        }
    }
    else if (event->button()== Qt::LeftButton)
    {
        if (!ctrl && !shift)
        {
            clearSelection();
            QTreeWidget::mousePressEvent(event);
        }
        else if (shift)
        {
            QTreeWidgetItem *current_selected = currentItem();
            QTreeWidgetItem *new_selected = itemAt(event->pos());
            // Check if both items are bottom level and if the two selections are distinct.
            if (current_selected->childCount() == 0 && new_selected->childCount() == 0 && current_selected != new_selected)
            {
                QTreeWidgetItemIterator it(this);
                bool select = false;
                while (*it)
                {
                    if (*it == current_selected || *it == new_selected)
                    {
                        select = !select;
                    }
                    if (select && (*it)->childCount() == 0)
                        (*it)->setSelected(true);
                    it++;
                }
            }
        }
        else
            QTreeWidget::mousePressEvent(event);
    }

    else
        QTreeWidget::mousePressEvent(event);
}

void customtree::mouseDoubleClickEvent(QMouseEvent*)
{
    return;
}


void customtree::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Control)
        ctrl = true;
    else if (event->key() == Qt::Key_Shift)
        shift = true;
}


void customtree::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Control)
        ctrl = false;
    else if (event->key() == Qt::Key_Shift)
        shift = false;
}


QList<QTreeWidgetItem*> customtree::allitems()
{
    QList<QTreeWidgetItem*> list;
    QTreeWidgetItemIterator it(this);
    while (*it)
    {
        list.push_back(*it);
        it++;
    }

    return list;
}
