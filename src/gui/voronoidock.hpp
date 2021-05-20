#ifndef VORONOIDOCK_HPP
#define VORONOIDOCK_HPP

#include <QtWidgets>
#include <math.h>
#include "coredata/core.h"
#include "gui/graphicobjects/siminfoitem.hpp"
#include "gui/viewpreferences.h"
#include "gui/voronoicolorpreferences.hpp"
//#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "gui/criterionwidget.h"
#include "frameprinterwidget.h"
#include "gui/grid.hpp"
#include "gui/graphicobjects/legend.h"


class VoronoiDock;


class VoronoiGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    VoronoiGraphicsView(VoronoiDock *parent);
protected:
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
private:
    bool _drag;
    VoronoiDock *_parent;
    Grid *_grid;
    QMenu *_context_menu;
    QAction *_coloring_action;
    QAction *_toggle_grid_action;
    QAction *_toggle_legend_action;
    QAction *_export_img_action;
    QAction *_export_file_action;
    SimInfoItem *_sim_info_item;
    Legend *_legend;
    void _update_grid();
    void _update_voro_info();
    void _update_legend();

    friend class VoronoiDock;
private slots:
    void autocomputeSceneSize(const QList<QRectF>& region);
    void toggle_grid();
    void toggle_legend();
    void toggle_info();
};


class VoronoiDock : public QDockWidget
{
    Q_OBJECT

public:
    // Voronoiview
    VoronoiDock(unsigned int memID,
                unsigned int view_id,
                QHash<unsigned int, core*> *cores,
                QString window_title,
                int controller_frame,
                int max_frame,
                QWidget *parent = nullptr);
    void update(int controller_frame, int max_frame);
    void setCellColorsByType();
    void get_tree_selections();
    void fill_first();
    void UpdateTreeandView();


    void getSelectedNumbers(QList<int> &nums);
    void SelectmatchCriterion_List(QList<Criterion> critlist, bool and_or);
    unsigned int mem_id(){return memID;}
    void set_leaflet_names(QStringList leaflet_names);
    unsigned int view_id(){return view_id_;}
    QString active_leaflet(){return active_leaflet_;}
    void update_globals();

    int currentframe;


    // Graphviewer
    void toggleAntialiasing(bool checked);
    void set_margins(double min_area, double max_area, double min_thickness, double max_thickness);
    void updatelegend(int method);
    void setselect(int number);
    void setunselect(int number);
    void clearScene();
    bool clear();
    double max_area(){return globalmaxarea;}
    double min_area(){return globalminarea;}
    void update_info(QString name, double time, int frame, double avg_apl, double avg_thickness);
    void meta_labels();
//    void set_zoom();

    QList<Vcell*> voronoi_diagram1;
    int frame;
    QHash <int, Layer*> scenes;
    TreeCellModell *treeCell;
    int actualframenum;
    int gridsel_toggle;
    int gridspace;
    bool rubbing;
    double xmin,xmax;
    bool legendselect;
    QColor linecolor, bgcolor, selectcolor, gridcolor;
    QList <QColor> colorlist;


    // SelectionTree
    void showLayers(QHash<int,Atom> *atomlist);
    void makeParents(QStringList *Lipidlist, QStringList *chainnames);
    void fill_averages();
    TreeCellModell *treeandCell;
    QComboBox *criteriaselection;
    QPushButton *makeCriteria;
    QStringList residues;
    void setColors(int method);
//    customtree *moleculeTree;
    QLabel *label;
    QList<QTreeWidgetItem*> toplist;
    QHash<int,QTreeWidgetItem*> childlist;

public slots:
    void addCriteria(QString a);
    void showCriteriamaker();
    void selectCriteria();
    void setcoloringMethod();
    void set_leaflet();
    void UpdateView();


private:
    // Voronoiview
    int side;
    unsigned int memID;
    unsigned int view_id_;
//    void closeEvent(QCloseEvent *event) override;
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

    double maxarea;
    double minarea;
    double globalmaxarea;
    double globalminarea;
    double maxthick;
    double minthick;
    double globalmaxthick;
    double globalminthick;
    Layer *actuallayer;
    int area_mode, thickness_mode;
    void setValues(double _maxarea,
                   double _minarea,
                   double _maxthick,
                   double _minthick);

    // Graphviewer
    QLabel *scale_markings;
    double scale_factor;
    QLabel *max_legend_value, *min_legend_value;
    QWidget *legend;
    QLabel *hover_label;
    QGraphicsSimpleTextItem *ml;
    core *simulation;
    QPointF CurrentCenterPoint;
    QGraphicsScene *thescene;
    QPoint startPoint;
    CustomRubberBand *rubberband;
    QVector<QGraphicsLineItem*> lines;
    int framenum;
    double actualthick, actualarea;

    // SelectionTree
    QTableWidget *averages_table;

    // new
    VoronoiGraphicsView *voronoi_view;
    Grid *grid;


    QTreeWidget *lipid_properties;
    QHash<int, Vcell*> voronoi_diagram;

    friend class VoronoiGraphicsView;
//    friend class viewPreferences;

private slots:
    void setCheck();
    void TreeSelectionsUpdate(QTreeWidgetItem *item);
    void setViewSelect();
    void exportImage();
    void setColors();
    void setItemcolor();
    void exportDat();
    void set_area_mode(int m){area_mode = m; UpdateTreeandView();}
    void set_thickness_mode(int m){thickness_mode = m; UpdateTreeandView();}

signals:
    void needredraw();
    void closing();
    void critcreate(int);
    void selection_changed(unsigned int view_id);

    //graphviewer
    void rubbingended();
};

#endif // VORONOIDOCK_HPP
