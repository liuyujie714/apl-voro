#ifndef VIEWPREFERENCES_H
#define VIEWPREFERENCES_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QDoubleSpinBox>
#include "graphviewer.h"
#include "colorgradients.hpp"
/**
 * @brief
 *
 */
/*!
 \brief

*/
class viewPreferences :public QWidget
{
    Q_OBJECT

public:
    viewPreferences(graphViewer &view_1,int method,QWidget *parent = nullptr);
    graphViewer *view1;
    QSpinBox *gridselector;
    QComboBox *Upminthick, *Upmaxthick, *Upminarea, *Upmaxarea, *colorScaleCB;
    QColor linecolor, bgcolor, selectcolor, gridcolor;
    int coloringmethod;
    double offset;
    int linewidth;
    int gridsize;
    int start;

private slots:
    void changelinecolor();
    void changebgcolor();
    void changeselectcolor();
    void changegridcolor();
    void changegridsize();
    void changemargins();
    void changeColorScale();


private:
    QLabel *backgroundlabel, *linecolorlabel, *selectionColorlabel, *gridcolorlabel, *colorScalePreview;

signals:
    void needredraw(int);
    void setglobals(int, int, int, int);
};

#endif // PREFERENCES_H

