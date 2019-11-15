#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QtWidgets>

#include <QDataStream>
#include <QDesktopServices>
#include <iostream>
#include <omp.h>
#include "coredata/core.h"
#include "gui/plot2d/plottingmenuewindow.h"
#include "gui/plot2d/plottingwidget2d.h"
#include "gui/plot3d/plotwindow3d.h"
#include "gui/plottingexporter.h"
#include "gui/tableviewer.h"
#include "gui/treeviewer.h"
#include "gui/propertywindow.h"

#include "gui/projectwidget.h"
#include "gui/preferences.h"
#include "gui/selectiontree.h"

#include "gui/datamodels/averageareasmodelldown.h"
#include "gui/datamodels/averageareasmodellup.h"
#include "gui/datamodels/allviewproptablesmodell.h"
#include "gui/datamodels/selectedpropsmodell.h"

#include "gui/customtree.h"
#include "gui/voronoiview.h"
#include "gui/controllerwidget.h"
#include "data/setup_parameters.hpp"

#include "io/xml/writesavexml.h"
#include "gui/indextree.h"
#include "gui/membranehandlerwidget.hpp"

QT_FORWARD_DECLARE_CLASS(QGraphicsView)
QT_FORWARD_DECLARE_CLASS(QGraphicsScene)
QT_FORWARD_DECLARE_CLASS(QSplitter)
QT_FORWARD_DECLARE_CLASS(QMenuBar)
QT_FORWARD_DECLARE_CLASS(QMenu)
QT_FORWARD_DECLARE_CLASS(QAction)
QT_FORWARD_DECLARE_CLASS(QPushButton)
QT_FORWARD_DECLARE_CLASS(QSlider)
QT_FORWARD_DECLARE_CLASS(QComboBox)
QT_FORWARD_DECLARE_CLASS(QTreeWidgetItem)


class MainWindow : public QMainWindow
{
    Q_OBJECT
public:

    MainWindow();

    void addcore(core &c);

    QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*>>
        d_curvesAreaUPSIDE,
        d_curvesThickUPSIDE,
        d_curvesNBUPSIDE,
        d_curvesSumAreaUPSIDE,
        d_curvesAreaDOWNSIDE,
        d_curvesThickDOWNSIDE,
        d_curvesNBDOWNSIDE,
        d_curvesSumAreaDOWNSIDE;
    QHash<QString, Critall> upcriterias;
    QHash<QString, Critall> downcriterias;




private:
    void filltables(QVector<Membran> framemems);
    void tableSelectSave();
    void add_widget_to_list();
    void closeEvent(QCloseEvent *event);
    bool maybeSave();
    int doprecalculate;
    int choose;

    QWidget *mytable, *mytree, *resultTreewidget;
    QMenuBar *menuBar;
    QMenu *filemenu,
          *optionmenu,
          *helpmenu,
          *windowmenu,
          *plottingMenu,
          *ImportMenu;
    QAction  *openAct,
             *quit,
             *read_selection,
             *about,
             *propertiesAct,
             *manualhelp,
             *show2dPlot,
             *show3dPlot;

    QList<int> Upsidenumbers, Downsidenumbers;
    PlottingMenueWindow *pw;
    Plotwindow3D *plot3dwindow;

    // A list view containing an overview of opened membranes.
    QListWidget *openMembranesList;
    QMainWindow *central_dock_area;

    core *mycore;
    QHash<unsigned int, core*> coreHashList;

    QList<Voronoiview*> VoronoiList; // List handling all voronoi views.
    QList<Tableviewer*> TableList;
    QList<Plot2DWindow*> PlotList;
    QList<PropertyWindow*> properties_list;

    controllerWidget *controller; // Play the simulation or select specific frames
    int framenum;
    // ID for each loaded membrane. Increases every time a new membrane is loaded.
    unsigned int next_memID;

    void clear();
    void setupMenue();
    void setupConnections();
    void setCellColorsByType();
    void setCellColorsByArea(Membran *a, double offset);
    void setCellColorsByThickness(Membran *a,double offset);
    bool eventFilter(QObject *obj, QEvent *event);

     /*
      * Updates data within averages tables
      */
     void update_table_data();

     /*
      * Update one voronoi view.
      */
     void update_voronoi(Voronoiview *v);

private slots:
    void show_voronoi_view(unsigned int memID);
    void show_averages_table(unsigned int memID);
    void show_2d_plot();
    void show_properties(unsigned int memID);

    void read_selection_file();
    void aboutdialog();
    void setupProject();
    void create_project(setup_parameters setup_params);
    void setPWSelection(int a);
    void addPlot(int x, unsigned int memID);
    void LoadSaved();
    void SaveitAs();
    void showManual();
    void propertiesclosed();
    void setColoringMethod();
    void show_2D_plottingWindow(bool a);
    void update2dplottingwindow(int side);
    void showPlot3dWindow(bool a, unsigned int memID);
    void plot3dclosed();
    void plot2dclosed();
    void updatePlot3dWindow(int a);
    void updatecrit(int side);
};
#endif
