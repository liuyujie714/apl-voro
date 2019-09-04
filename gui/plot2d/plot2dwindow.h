#ifndef PLOT2DWINDOW_H
#define PLOT2DWINDOW_H

#include <qmainwindow.h>
#include <QSplitter>
#include <QMessageBox>
#include <QColorDialog>
#include <QMenu>
#include <QPushButton>
#include <QtWidgets>
#include <qregexp.h>
#include <qtoolbar.h>
#include <qtoolbutton.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qstatusbar.h>
#include <qprinter.h>
#include <qpicture.h>
#include <qpainter.h>
#include <qfiledialog.h>
#include <qimagewriter.h>
#include <qprintdialog.h>
#include <qfileinfo.h>
#include "qwt/qwt_counter.h"
#include "qwt/qwt_plot_curve.h"
#include "qwt/qwt_legend.h"
#include "qwt/qwt_picker_machine.h"
#include "qwt/qwt_plot_zoomer.h"
#include "qwt/qwt_plot_panner.h"
#include "qwt/qwt_plot_renderer.h"
#include "qwt/qwt_text.h"
#include "qwt/qwt_math.h"
#include "qwt/qwt_plot_canvas.h"
#include "coredata/membran.h"
#include "gui/plot2d/plot2d.h"
#include "coredata/core.h"
#include "gui/plot2d/plot2d.h"
#include "gui/plot2d/coloring2d.h"
#include "gui/plot2d/tree2dgraphs.h"

class QwtPlotZoomer;
class QwtPlotPicker;
class QwtPlotPanner;
class Plot2D;
class QPolygon;


/**
 * @brief
 *
 */
/*!
 \brief

*/
class Plot2DWindow : public QDockWidget
{
    Q_OBJECT

public:
/**
 * @brief
 *
 * @param parent
 */
/*!
 \brief

 \param parent
*/
    Plot2DWindow(QWidget *parent);
    QMenu *menu; /**< TODO */ /*!< TODO */
    tree2dgraphs *residues; /**< TODO */ /*!< TODO */
    QWidget *leftside; /**< TODO */ /*!< TODO */
    Plot2D *d_plot; /**< TODO */ /*!< TODO */
    QVector<Membran> *mems; /**< TODO */ /*!< TODO */
   // QList<QTreeWidgetItem*> toplist;
    QToolButton *btnExport, *btnZoom, * btnBgCOLOR, *marker,*btnResetZoom, *graphexp; /**< TODO */ /*!< TODO */
    QPushButton  *addGraph ,* remGraph; /**< TODO */ /*!< TODO */
    QToolBar *toolBar; /**< TODO */ /*!< TODO */
    QString currentDir;
    QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> > *d_curvesArea,*d_curvesThick, *d_curvesSumArea; /**< TODO */ /*!< TODO */



    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setPlots();
    /**
     * @brief
     *
     * @param maxX
     * @param miny1
     * @param maxy1
     * @param miny2
     * @param maxy2
     */
    /*!
     \brief

     \param maxX
     \param miny1
     \param maxy1
     \param miny2
     \param maxy2
    */
    void setAxis(double maxX, double miny1, double maxy1, double miny2, double maxy2);
private:
   double minxBottom,   maxXBottom,   minyleft,   maxyleft,  minyright,   maxyright; /**< TODO */ /*!< TODO */

public slots:

     /**
      * @brief
      *
      */
     /*!
      \brief

     */
     void remSelectedGraph();

private Q_SLOTS:

    /**
     * @brief
     *
     * @param item
     */
    /*!
     \brief

     \param item
    */
    void requestColor(QTreeWidgetItem *item);
    /**
     * @brief
     *
     * @param bool
     */
    /*!
     \brief

     \param bool
    */
    void displayMarker(bool);
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setBGColor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void exportDocument();
    /**
     * @brief
     *
     * @param bool
     */
    /*!
     \brief

     \param bool
    */
    void enableZoomMode(bool);
    /**
     * @brief
     *
     * @param item
     */
    /*!
     \brief

     \param item
    */
    void SelectedGraph(QTreeWidgetItem *item);
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void resetZoom();
    /**
     * @brief
     *
     * @return bool
     */
    /*!
     \brief

     \return bool
    */
    bool exportGraphs();



private:

    QTreeWidgetItem *actualitem; /**< TODO */ /*!< TODO */
    QTreeWidgetItem *topareaitem,*topthickitem, *topSumItem; /**< TODO */ /*!< TODO */

    QwtPlotZoomer *d_zoomer[2]; /**< TODO */ /*!< TODO */
    QwtPlotPicker *d_picker; /**< TODO */ /*!< TODO */
    QwtPlotPanner *d_panner; /**< TODO */ /*!< TODO */

};

#endif // PLOT2DWINDOW_H
