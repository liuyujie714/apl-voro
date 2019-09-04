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
//#include "gui/graphviewer.h"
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



/*!
 \brief

*/
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:

/*!
 \brief

*/
    MainWindow();

    /*!
     \brief

     \param c
    */
    void addcore(core &c);
    void display_fromTerminal(std::vector<Atom> &atomlist,float box_x,float box_y,float box_z, int val);
    QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> > d_curvesAreaUPSIDE,d_curvesThickUPSIDE, d_curvesNBUPSIDE,d_curvesSumAreaUPSIDE,d_curvesAreaDOWNSIDE,d_curvesThickDOWNSIDE, d_curvesNBDOWNSIDE,d_curvesSumAreaDOWNSIDE; /*!< TODO */
    int choose;  /*!< TODO */
    QHash<QString,Critall > upcriterias; /*!< TODO */
    QHash<QString,Critall > downcriterias;  /*!< TODO */


public slots:

  /*!
   \brief

  */
  void startover(unsigned int memID);

private slots:

  void show_voronoi_view(unsigned int memID);
  void show_averages_table(unsigned int memID);
  void show_2d_plot(unsigned int memID);

 void read_selection_file();
  /*!
   \brief

  */
  void aboutdialog();
   /*!
    \brief

   */
   void setupProject();

   /*!
    \brief

    \param pdb
    \param xtc
    \param index
    \param off
    \param modus
    \param x
    \param y
    \param z
   */
   void  projectcreated(QString pdb,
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


   /*!
    \brief

    \param a
   */
   void setPWSelection(int a);

    /*!
     \brief

     \param x
    */
    void addPlot(int x, unsigned int memID);


    /*!
     \brief

    */
    void toggleAntialiasing();

    /*!
     \brief

    */
    void getSites();

    /*!
     \brief

    */
    void showtable();


    /*!
     \brief

    */
    void selectionMade();


    /*!
     \brief

    */
    void LoadSaved();

    /*!
     \brief

    */
    void SaveitAs();



    /*!
     \brief

    */
    void showProperties(bool checked);

    /*!
     \brief

    */
    void showActualFrameProps();

    /*!
     \brief

    */
    void showSelectedFrameProps();

    /*!
     \brief

    */
    void showManual();

    /*!
     \brief

    */
    void tableclosed();

    /*!
     \brief

    */
    void propertiesclosed();

   /*!
    \brief

   */
   void setColoringMethod();

   /*!
    \brief

   */
   void show_2D_plottingWindow(bool a);

   /*!
    \brief

    \param side
   */
   void update2dplottingwindow(int side);

   /*!
    \brief

   */
   void showPlot3dWindow(bool a, unsigned int memID);

   void plot3dclosed();

   void plot2dclosed();

   /*!
    \brief

    \param a
   */
   void updatePlot3dWindow(int a);

   /*!
    \brief

   */
   void showDownVoro(bool checked);

   /*!
    \brief

   */
   void downvoroclosed();

  /*!
   \brief

   \param side
  */
  void  updatecrit(int side);

  /*!
   \brief

   \param vdw
   \param upright
   \param downright
  */
  void setProteinoptions(int vdw, double upright, double downright, unsigned int memID);









private:

    /*!
     \brief

     \param frames
    */
    void populateScene(QHash<int, Membran> frames);

    /*!
     \brief

     \param framemems
    */
    void filltables(QVector<Membran> framemems);

    /*!
     \brief

    */
    void tableSelectSave();


    void add_widget_to_list();

    /*!
     \brief

     \param event
    */
    void closeEvent(QCloseEvent *event);

    /*!
     \brief

     \return bool
    */
    bool maybeSave();
    int doprecalculate;  /*!< TODO */

    //QDockWidget *dockbottomview, *docktopview,*centraldock;  /*!< TODO */
    QWidget *mytable, *mytree, *resultTreewidget; /*!< TODO */
    QMenuBar *menuBar; /*!< TODO */
    QMenu *filemenu,*optionmenu, *helpmenu,*windowmenu,*plottingMenu, *ImportMenu; /*!< TODO */
    QAction  *openAct, /*!< TODO */
             *quit,/*!< TODO */
             *read_selection,
             *antialiasingAct, /*!< TODO */
             *showtableAct, /*!< TODO */
             *about, /*!< TODO */
              *propertiesAct,/*!< TODO */

              *manualhelp,/*!< TODO */
              *show2dPlot, /*!< TODO */
              *show3dPlot, /*!< TODO */
              *showDownside;/*!< TODO */

    QList<int> Upsidenumbers, Downsidenumbers;/*!< TODO */
    PlottingWidget2d *plotwindow;  /*!< TODO */
    PlottingMenueWindow *pw;  /*!< TODO */
    Plotwindow3D *plot3dwindow;  /*!< TODO */

    QListWidget *openMembranesList; // A list view containing an overview of opened membranes.
    QToolBar *leftToolBar, *bottomToolBar;

    core *mycore; /*!< TODO */
    QHash<unsigned int, core*> coreHashList;
    Indextree *indextree;  /*!< TODO */
    QList<Voronoiview*> VoronoiList; // List handling all voronoi views.
    QList<Tableviewer*> TableList;
    QList<Plot2DWindow*> PlotList;
    controllerWidget *controller; // Play the simulation or select specific frames
    Treeviewer *moleculeTree;/*!< TODO */
    PropertyWindow *PropertiesTables;/*!< TODO */
    Tableviewer *tables; /*!< TODO */

    Projectwindow *startProject;/*!< TODO */
    QPushButton *run;/*!< TODO */

    int framenum; /*!< TODO */
    double BoxX, BoxY,BoxZ;  /*!< TODO */
    unsigned int next_memID; //ID for each loaded membrane. Increases every time a new membrane is loaded.


    QString path;  /*!< TODO */


    QList<QString> names; /*!< TODO */



private :
     QVBoxLayout *view1Layout, *viewslayout ,*view2Layout,*treelayout;  /*!< TODO */
     QHBoxLayout *view1andtree,*view2andtree,*labellayout; /*!< TODO */
     QGridLayout *controllerLayout; /*!< TODO */
     QFrame *view2Frame,*view1Frame,*controllers; /*!< TODO */

     /*!
      \brief

     */
     void clear();

     /*!
      \brief

     */
     void setupMenue();

     /*!
      \brief

     */
     void setupviews();

     /*!
      \brief

     */
     void setupConnections();

     /*!
      \brief

     */
     void setupWidgets();


     /*!
      \brief

     */
     void setCellColorsByType();

     /*!
      \brief

      \param a
      \param offset
     */
     void setCellColorsByArea(Membran *a, double offset);

     /*!
      \brief

      \param a
      \param offset
     */
     void setCellColorsByThickness(Membran *a,double offset);

     /*!
      \brief

      \param obj
      \param event
      \return bool
     */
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
