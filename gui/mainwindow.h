#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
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
    void display_fromTerminal(std::vector<Atom> &atomlist,float box_x,float box_y,float box_z, int val);
    QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> > d_curvesAreaUPSIDE,d_curvesThickUPSIDE, d_curvesNBUPSIDE,d_curvesSumAreaUPSIDE,d_curvesAreaDOWNSIDE,d_curvesThickDOWNSIDE, d_curvesNBDOWNSIDE,d_curvesSumAreaDOWNSIDE; /*!< TODO */
    int choose;  /*!< TODO */
    QHash<QString,Critall > upcriterias; /*!< TODO */
    QHash<QString,Critall > downcriterias;  /*!< TODO */


public slots:

    void startover(unsigned int memID);

private slots:

    void show_voronoi_view(unsigned int memID);
    void show_averages_table(unsigned int memID);
    void show_2d_plot();
    void read_selection_file();
    void aboutdialog();
    void setupProject();
    void projectcreated(QString pdb,
                        QString xtc,
                        QString index,
                        int off,
                        int modus,
                        double x,
                        double y,
                        double z,
                        int firstFrame,
                        int stride,
                        int lastFrame);
    void setPWSelection(int a);
    void addPlot(int x, unsigned int memID);
    void toggleAntialiasing();
    void getSites();
    void showtable();
    void selectionMade();
    void LoadSaved();
    void SaveitAs();
    void showProperties(bool checked);
    void showActualFrameProps();
    void showSelectedFrameProps();
    void showManual();
    void tableclosed();
    void propertiesclosed();
    void setColoringMethod();
    void show_2D_plottingWindow(bool a);
    void update2dplottingwindow(int side);
    void showPlot3dWindow(bool a, unsigned int memID);
    void plot3dclosed();
    void plot2dclosed();
    void updatePlot3dWindow(int a);
    void downvoroclosed();
    void  updatecrit(int side);
    void setProteinoptions(int vdw, double upright, double downright);


private:
    void populateScene(QHash<int, Membran> frames);
    void filltables(QVector<Membran> framemems);
    void tableSelectSave();
    void add_widget_to_list();
    void closeEvent(QCloseEvent *event);
    bool maybeSave();
    int doprecalculate;

    QWidget *mytable, *mytree, *resultTreewidget;
    QMenuBar *menuBar;
    QMenu *filemenu,*optionmenu, *helpmenu,*windowmenu,*plottingMenu, *ImportMenu; /*!< TODO */
    QAction  *openAct,
             *quit,
             *read_selection,
             *antialiasingAct,
             *showtableAct,
             *about,
             *propertiesAct,
             *manualhelp,
             *show2dPlot,
             *show3dPlot,
             *showDownside;

    QList<int> Upsidenumbers, Downsidenumbers;
    PlottingWidget2d *plotwindow;
    PlottingMenueWindow *pw;
    Plotwindow3D *plot3dwindow;

    QListWidget *openMembranesList; // A list view containing an overview of opened membranes.
    QMainWindow *central_dock_area;

    core *mycore;
    QHash<unsigned int, core*> coreHashList;
    Indextree *indextree;
    QList<Voronoiview*> VoronoiList; // List handling all voronoi views.
    QList<Tableviewer*> TableList;
    QList<Plot2DWindow*> PlotList;
    controllerWidget *controller; // Play the simulation or select specific frames
    Treeviewer *moleculeTree;
    PropertyWindow *PropertiesTables;
    Tableviewer *tables;
    Projectwindow *startProject;
    QPushButton *run;
    int framenum;
    double BoxX, BoxY,BoxZ;
    unsigned int next_memID; //ID for each loaded membrane. Increases every time a new membrane is loaded.
    QString path;
    QList<QString> names;
    QVBoxLayout *view1Layout, *viewslayout ,*view2Layout,*treelayout;
    QHBoxLayout *view1andtree,*view2andtree,*labellayout;
    QGridLayout *controllerLayout;
    QFrame *view2Frame,*view1Frame,*controllers;


    void clear();
    void setupMenue();
    void setupviews();
    void setupConnections();
    void setupWidgets();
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
};
#endif
