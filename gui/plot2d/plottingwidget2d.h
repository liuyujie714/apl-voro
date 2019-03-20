#ifndef PLOTTINGWIDGET2D_H
#define PLOTTINGWIDGET2D_H
#include <QDockWidget>
#include "gui/plot2d/plot2dwindow.h"
#include "gui/plot2d/plot2dwindowcrit.h"
#include "gui/plot2d/plottingmenuewindow.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class PlottingWidget2d: public QMainWindow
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
    PlottingWidget2d(QWidget *parent);
    Plot2DWindow *plotwindow1,*plotwindow2; /**< TODO */ /*!< TODO */
    Plot2DWindowCrit *plotwindow3,*plotwindow4; /**< TODO */ /*!< TODO */

    QVector<int> Upsidenumbers, Downsidenumbers;//selection /**< TODO */ /*!< TODO */
     //core *mycore;
    double minareaup, maxareaup, minareadown, maxareadown, minthickup, maxthickup, minthickdown, maxthickdown; /**< TODO */ /*!< TODO */
    int xvalue; /**< TODO */ /*!< TODO */
     QStringList UpsideResidues, DownsideResidues; /**< TODO */ /*!< TODO */
     /**
      * @brief
      *
      * @param QList<QHash<QString
      * @param
      * @param plots
      */
     /*!
      \brief

      \param QList<QHash<QString
      \param
      \param plots
     */
     void setAxis( QList<QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > &plots);
     /**
      * @brief
      *
      * @param x
      */
     /*!
      \brief

      \param x
     */
     void setMarker(double x);


private slots:

    /*!
     \brief

    */
    void addUpsidePlot();




   void  closeEvent(QCloseEvent *event);

    /*!
     \brief

    */
    void addDownsidePlot();

signals:

    /*!
     \brief

     \param side
    */
    void addnewPlot(int side);

 void plot2dclosed();


};

#endif // PLOTTINGWIDGET2D_H
