#ifndef VIEWPREFERENCES_H
#define VIEWPREFERENCES_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QDoubleSpinBox>
#include "graphviewer.h"
#include "colorgradients.hpp"


class viewPreferences :public QWidget
{
    Q_OBJECT

public:
    viewPreferences(graphViewer &view_1, int method, QWidget *parent = nullptr);
    QSpinBox *gridselector;
    QComboBox *Upminthick, *Upmaxthick, *Upminarea, *Upmaxarea, *colorScaleCB;
    QColor linecolor, bgcolor, selectcolor, gridcolor;
    int coloringmethod;
    double offset;
    int linewidth;
    int gridsize;
    int start;
    void custom_area_margins(double &, double &);
    void custom_thickness_margins(double &, double &);

private slots:
    void changelinecolor();
    void changebgcolor();
    void changeselectcolor();
    void changegridcolor();
    void changegridsize();
    void changemargins();
    void changeColorScale();

    void change_area_margins(int);
    void change_thickness_margins(int);
    void update_margins(double);


private:
    QLabel *backgroundlabel, *linecolorlabel, *selectionColorlabel, *gridcolorlabel, *colorScalePreview;
    graphViewer *voronoi_view;
    QDoubleSpinBox *area_cmax_sb, *area_cmin_sb, *thickness_cmax_sb, *thickness_cmin_sb;
    QRadioButton *area_global, *area_local, *area_custom, *thickness_global, *thickness_local, *thickness_custom;


signals:
    void needredraw(int);
    void setglobals(int, int, int, int);
    void set_area_margin_mode(int);
    void set_thickness_margin_mode(int);

};

#endif // PREFERENCES_H

