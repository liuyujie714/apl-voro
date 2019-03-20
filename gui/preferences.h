#ifndef PREFERENCES_H
#define PREFERENCES_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QDoubleSpinBox>
#include "graphviewer.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class preferences :public QWidget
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
    preferences(QWidget *parent = 0);
    /**
     * @brief
     *
     * @param view_1
     * @param view_2
     * @param upsideselections
     * @param downsideselections
     * @param method
     * @param offset
     */
    /*!
     \brief

     \param view_1
     \param view_2
     \param upsideselections
     \param downsideselections
     \param method
     \param offset
    */
    void setViews(graphViewer &view_1, graphViewer &view_2,QList<int> upsideselections ,QList<int> downsideselections, int method, double offset);
    QList<int> upselect,downselect; /**< TODO */ /*!< TODO */
    graphViewer *view1,*view2; /**< TODO */ /*!< TODO */
    QSpinBox *gridselector; /**< TODO */ /*!< TODO */
    QComboBox *Upminthick,*Upmaxthick,*Upminarea,*Upmaxarea,*Downminthick,*Downmaxthick,*Downminarea, *Downmaxarea; /**< TODO */ /*!< TODO */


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


private:
    QLabel  *backgroundlabel, *linecolorlabel,*selectionColorlabel,*gridcolorlabel; /**< TODO */ /*!< TODO */
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void reselect();
};

#endif // PREFERENCES_H
