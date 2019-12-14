#ifndef VORONOIVIEW_H
#define VORONOIVIEW_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGLWidget>
#include "coredata/core.h"
#include "graphviewer.h"
#include "selectiontree.h"
#include "viewpreferences.h"
#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "gui/criterionwidget.h"
#include "io/xml/writesavexml.h"
#include "frameprinterwidget.h"


class Voronoiview :public QDockWidget
{
        Q_OBJECT

public:
    Voronoiview(unsigned int memID,
                core *core,
                QString window_title,
                int controller_frame,
                int max_frame,
                QWidget *parent = nullptr);
    void update(int controller_frame, int max_frame);
    void setCellColorsByType();
    void getTreeSelections();
    void FillFirst();
    void UpdateTreeandView();
    void getSelectedNumbers(QList<int> &nums);
    void SelectmatchCriterion_List(QList<Criterion> critlist, bool and_or);
    void setValues(double _maxarea,
                   double _minarea,
                   double _globalmaxarea,
                   double _globalminarea,
                   double _maxthick,
                   double _minthick,
                   double _globalmaxthick,
                   double _globalminthick);

    void set_core(core *c);
    unsigned int getID();
    void set_leaflet_names(QStringList leaflet_names);

    SelectionTree *selectionTree;
    graphViewer *view;
    int currentframe;

public slots:
    void addCriteria(QString a);
    void showCriteriamaker();
    void selectCriteria();
    void setcoloringMethod();
    void set_leaflet();
    void UpdateView();
    void showlegend();
    void settingglobals(int minareabool,
                        int maxareabool,
                        int minthickbool,
                        int maxthickbool);

private:
    int side;
    unsigned int memID;
    void closeEvent(QCloseEvent *event);
    core *vcore;
    QString active_leaflet;
    TreeCellModell *cellandTree;
    QList<QPair<QString,QColor> > RCList;
    QToolButton *gridsel, *drawleg;
    QComboBox *coloringmethod;
    QComboBox *leaflet_selection;
    QHash<QString, Critall> *criterias;
    viewPreferences *vp;
    QList<int> numbers;
    bool needrecolor;
    bool useglobalminarea;
    bool useglobalmaxarea;
    bool useglobalminthick;
    bool useglobalmaxthick;
    double maxarea;
    double minarea;
    double globalmaxarea;
    double globalminarea;
    double maxthick;
    double minthick;
    double globalmaxthick;
    double globalminthick;
    Layer *actuallayer;

private slots:
    void setCheck();
    void TreeSelectionsUpdate(QTreeWidgetItem *item);
    void setViewSelect();
    void exportImage();
    void setColors();
    void toggleGrid();
    void setItemcolor();
    void exportDat();

signals:
    void needredraw();
    void closing();
    void critcreate(int);
};

#endif // VORONOIVIEW_H
