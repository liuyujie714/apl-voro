#include "customtree.h"

customtree::customtree(QWidget *parent) : QTreeWidget(parent)
{

}
void customtree::mousePressEvent(QMouseEvent *event)
        {
                if (event->button()== Qt::RightButton)
                {
                    //QPoint globalPos = viewport()->mapToGlobal(event->pos());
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

                else
                        QTreeWidget::mousePressEvent(event);
        }

void customtree::mouseDoubleClickEvent(QMouseEvent *event)
{
    return;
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
