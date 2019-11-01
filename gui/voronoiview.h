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



/*!
 \brief

*/
class Voronoiview :public QDockWidget
{
        Q_OBJECT

public:

    Voronoiview(unsigned int memID, core *core, QWidget *parent = nullptr);

    FramePrinterWidget *exportingwidget;
    graphViewer *view; /**< TODO */ /*!< TODO */
    SelectionTree *selectionTree; /**< TODO */ /*!< TODO */
    TreeCellModell *cellandTree; /**< TODO */ /*!< TODO */
    CriterionWidget *critmaker; /**< TODO */ /*!< TODO */
    int side; /**< TODO */ /*!< TODO */
    QList<QPair<QString,QColor> > RCList; /**< TODO */ /*!< TODO */
    QToolBar *toolbar; /**< TODO */ /*!< TODO */
    QToolButton *colorbutton, *imgexport, *gridsel, *drawleg, *exportFile; /**< TODO */ /*!< TODO */
    QLabel *coloringlabel; /**< TODO */ /*!< TODO */
    QComboBox *coloringmethod; /**< TODO */ /*!< TODO */
    QComboBox *leaflet_selection;

    QHash<QString, Critall> *criterias; /**< TODO */ /*!< TODO */

    viewPreferences *vp; /**< TODO */ /*!< TODO */
    Legend *leg; /**< TODO */ /*!< TODO */
    QList<int> numbers; /**< TODO */ /*!< TODO */
    bool needrecolor; /**< TODO */ /*!< TODO */
    bool useglobalminarea; /**< TODO */ /*!< TODO */
    bool useglobalmaxarea; /**< TODO */ /*!< TODO */
    bool useglobalminthick; /**< TODO */ /*!< TODO */
    bool useglobalmaxthick; /**< TODO */ /*!< TODO */

    double maxarea; /**< TODO */ /*!< TODO */
    double minarea; /**< TODO */ /*!< TODO */
    double globalmaxarea; /**< TODO */ /*!< TODO */
    double globalminarea; /**< TODO */ /*!< TODO */
    double maxthick; /**< TODO */ /*!< TODO */
    double minthick; /**< TODO */ /*!< TODO */
    double globalmaxthick; /**< TODO */ /*!< TODO */
    double globalminthick; /**< TODO */ /*!< TODO */
    Layer *actuallayer; /**< TODO */ /*!< TODO */
    int currentframe;


    void setCellColorsByType();

    void getTreeSelections();

    void FillFirst(core *c);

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

    unsigned int memID;

    void closeEvent(QCloseEvent *event);

    core *vcore;

    QString active_leaflet;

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
