#ifndef _PLOT2D_H_
#define _PLOT2D_H_
#include <qmath.h>
#include "qwt/qwt_math.h"
#include "qwt/qwt_scale_engine.h"
#include "qwt/qwt_symbol.h"
#include "qwt/qwt_plot_grid.h"
#include "qwt/qwt_plot_marker.h"
#include "qwt/qwt_plot_curve.h"
#include "qwt/qwt_legend.h"
#include "qwt/qwt_text.h"
#include "qwt/qwt_plot.h"
#include "qwt/qwt_plot_grid.h"

class QwtPlotCurve;
//class QwtPlotMarker;
//class QwtPlotGrid;

/**
 * @brief
 *
 */
/*!
 \brief

*/
class Plot2D: public QwtPlot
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
    Plot2D(QWidget *parent);


/**
 * @brief
 *
 * @param x
 */
/*!
 \brief

 \param x
*/
void setMarkerPos(double x);


    QwtPlotMarker *d_marker; /**< TODO */ /*!< TODO */
    QwtPlotGrid *grid; /**< TODO */ /*!< TODO */
};

#endif
