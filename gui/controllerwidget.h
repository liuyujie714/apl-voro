#ifndef CONTROLLERWIDGET_H
#define CONTROLLERWIDGET_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QSlider>
#include <QComboBox>
#include <QToolButton>
#include <QGridLayout>

/*!
 \brief

*/
class controllerWidget:public QFrame
{
        Q_OBJECT

public:

/*!
 \brief

 \param parent
*/
    controllerWidget(QWidget *parent = 0);
    QSlider *frameSlider, *speedSlider; /**< TODO */ /*!< TODO */
    QComboBox *framechooser; /**< TODO */ /*!< TODO */
    QToolButton  *play, *pause; /**< TODO */ /*!< TODO */
    QTimer *timer; /**< TODO */ /*!< TODO */
    int maxframes, time; /**< TODO */ /*!< TODO */


    /*!
     \brief

     \return int
    */
    int getValue();

    /*!
     \brief

     \param a
    */
    void setValue(int a);
signals:

    /*!
     \brief

    */
    void needredraw();

private slots:

    /*!
     \brief

    */
     void setScene();

    /*!
     \brief

    */
    void setChooser();

    /*!
     \brief

    */
    void startSlider();

    /*!
     \brief

    */
    void stopSlider();

    /*!
     \brief

    */
    void SliderUpdate();



};

#endif // CONTROLLERWIDGET_H
