#ifndef PLOTTINGMENUEWINDOW_H
#define PLOTTINGMENUEWINDOW_H
#include <QWidget>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QTreeWidgetItem>
#include <QLineEdit>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QColorDialog>
#include "coredata/core.h"
#include "qwt/qwt_plot_curve.h"
#include "qwt/qwt_plot.h"

/*!
 \brief

*/
class PlottingMenueWindow : public QWidget
{
        Q_OBJECT

public:

/*!
 \brief

 \param parent
*/
    PlottingMenueWindow(QWidget *parent = 0);
    QList<int> *Upsidenumbers, *Downsidenumbers;//selection /**< TODO */ /*!< TODO */
    QLineEdit *thename; /**< TODO */ /*!< TODO */
    QLabel *color; /**< TODO */ /*!< TODO */
    QPushButton *colorchoose; /**< TODO */ /*!< TODO */
    // QVector<QwtPlotCurve*> *Upsidecurvesthick,*Downsidecurvesthick,*Upsidecurvesarea,*Downsidecurvesarea;
       QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> > *d_curvesAreaUPSIDE,*d_curvesThickUPSIDE, *d_curvesNBUPSIDE,*d_curvesSumAreaUPSIDE,*d_curvesAreaDOWNSIDE,*d_curvesThickDOWNSIDE, *d_curvesNBDOWNSIDE,*d_curvesSumAreaDOWNSIDE; /**< TODO */ /*!< TODO */
    int mode; /**< TODO */ /*!< TODO */
    int MaxFramenum; /**< TODO */ /*!< TODO */
    int Framenum; /**< TODO */ /*!< TODO */
     int side; /**< TODO */ /*!< TODO */
    core *mycore; /**< TODO */ /*!< TODO */
    QColor mycolor; /**< TODO */ /*!< TODO */

    QStringList UpsideResidues, DownsideResidues; /**< TODO */ /*!< TODO */
    QHash<QString,Critall> *upcritlist; /**< TODO */ /*!< TODO */
    QHash<QString,Critall> *downcritlist; /**< TODO */ /*!< TODO */

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void createTimePlot();
    /**
     * @brief
     *
     * @param Y_content
     */
    /*!
     \brief

     \param Y_content
    */
    void setTimePlotAreaData(int Y_content);




    /*!
     \brief

    */
    void setVal();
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
    void setAxes( QList<QHash<QString, QPair <QwtPlotCurve*, QTreeWidgetItem*> >* > &plots);







    QString fileName; /**< TODO */ /*!< TODO */
private:
   // bool plotALL(QVector<int> numbers);
//    bool plotArea(QVector<int> numbers );
  //  bool plotThick(QVector<int> numbers );

    QPushButton *ChooseUpsideFile; /**< TODO */ /*!< TODO */

    QPushButton *closeB; /**< TODO */ /*!< TODO */


    /**
     * @brief
     *
     * @return bool
     */
    /*!
     \brief

     \return bool
    */
    bool valid();













  //  QComboBox *X_Axis;
    QComboBox *Y_Axis; /**< TODO */ /*!< TODO */
    QComboBox *Databox; /**< TODO */ /*!< TODO */
   // QComboBox *Typebox;

private slots:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void closeit();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setCOLOR();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setName();




    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void chooseDir();

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void sideChosen();



signals:
    /**
     * @brief
     *
     * @param side
     */
    /*!
     \brief

     \param side
    */
    void plotcreated(int side);
    /**
     * @brief
     *
     * @param side
     */
    /*!
     \brief

     \param side
    */
    void getSelection(int side);
};


#endif // PLOTTINGMENUEWINDOW_H
