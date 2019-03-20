#ifndef PLOTWINDOW3D_H
#define PLOTWINDOW3D_H

#include <QMainWindow>
#include <QToolBar>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QFileInfo>
#include <QDir>
#include <QImageWriter>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QToolButton>
#include <QSlider>
#include "qwt3d/qwt3d_surfaceplot.h"
#include "qwt3d/qwt3d_io.h"
#include "coredata/core.h"
//#include "surfacefunktion.h"


/**
 * @brief
 *
 */
/*!
 \brief

*/
class Plotwindow3D : public QMainWindow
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
    Plotwindow3D(QWidget *parent = 0);
    Qwt3D::SurfacePlot *plot; /**< TODO */ /*!< TODO */
    //SurfaceFunktion *sf;

   core *mycore; /**< TODO */ /*!< TODO */
   QComboBox *sidechooser; /**< TODO */ /*!< TODO */
   QComboBox *mtype; /**< TODO */ /*!< TODO */
   Layer *layer; /**< TODO */ /*!< TODO */
   QList<int> numbers; /**< TODO */ /*!< TODO */
   int actualframe; /**< TODO */ /*!< TODO */
   QDoubleSpinBox *spin; /**< TODO */ /*!< TODO */
      Qwt3D::CellField cf; /**< TODO */ /*!< TODO */
      Qwt3D::TripleField data; /**< TODO */ /*!< TODO */
      QToolButton *btnExport, *btnPlot; /**< TODO */ /*!< TODO */


   /**
    * @brief
    *
    * @param a
    */
   /*!
    \brief

    \param a
   */
   void settheFunction();
   /**
    * @brief
    *
    * @param columns
    * @param rows
    */
   /*!
    \brief

    \param columns
    \param rows
   */
   void plotInterpolated(int columns, int rows);
void closeEvent(QCloseEvent *event);

private:
   QSlider *resslider; /**< TODO */ /*!< TODO */


private slots:
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void redrawstuff();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void zScale();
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
           * @return bool
           */
          /*!
           \brief

           \return bool
          */
          bool exportPlot();

signals:

         void plot3dclosed();
};

#endif // PLOTWINDOW3D_H
