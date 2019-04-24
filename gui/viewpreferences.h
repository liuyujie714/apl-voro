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
/**
 * @brief
 *
 * @param view_1
 * @param method
 * @param parent
 */
/*!
 \brief

 \param view_1
 \param method
 \param parent
*/
    viewPreferences(graphViewer &view_1,int method,QWidget *parent = 0);
    //void setViews(graphViewer &view_1, graphViewer &view_2,QList<int> upsideselections ,QList<int> downsideselections, int method, double offset);
    //QList<int> upselect,downselect;
    graphViewer *view1; /**< TODO */ /*!< TODO */
    QSpinBox *gridselector; /**< TODO */ /*!< TODO */
    QComboBox *Upminthick,*Upmaxthick,*Upminarea,*Upmaxarea, *colorScaleCB; /**< TODO */ /*!< TODO */


    QColor linecolor,bgcolor,selectcolor,gridcolor; /**< TODO */ /*!< TODO */
    int coloringmethod; /**< TODO */ /*!< TODO */
    double offset; /**< TODO */ /*!< TODO */
    int linewidth; /**< TODO */ /*!< TODO */
    int gridsize; /**< TODO */ /*!< TODO */
    int start; /**< TODO */ /*!< TODO */
private slots:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changelinecolor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changebgcolor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changeselectcolor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changegridcolor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changegridsize();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void changemargins();

    void changeColorScale();


private:
    QLabel  *backgroundlabel, *linecolorlabel,*selectionColorlabel,*gridcolorlabel, *colorScalePreview; /**< TODO */ /*!< TODO */
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void reselect();
signals:
    /**
     * @brief
     *
     * @param int
     */
    /*!
     \brief

     \param int
    */
    void needredraw(int);
    /**
     * @brief
     *
     * @param int
     * @param int
     * @param int
     * @param int
     */
    /*!
     \brief

     \param int
     \param int
     \param int
     \param int
    */
    void setglobals(int,int,int,int);
};

#endif // PREFERENCES_H

