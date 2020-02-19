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
                unsigned int view_id,
                QHash<unsigned int, core*> *cores,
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

    unsigned int mem_id(){return memID;}
    void set_leaflet_names(QStringList leaflet_names);

    SelectionTree *selectionTree;
    graphViewer *view;
    int currentframe;
    unsigned int view_id(){return view_id_;}
    QString active_leaflet(){return active_leaflet_;}
    void update_globals(double glob_min_thick,
                        double glob_max_thick,
                        double glob_min_area,
                        double glob_max_area);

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
    unsigned int view_id_;
    void closeEvent(QCloseEvent *event);
    QHash<unsigned int, core*> *vcores;
    QString active_leaflet_;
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
    void selection_changed(unsigned int view_id);
};

#endif // VORONOIVIEW_H
