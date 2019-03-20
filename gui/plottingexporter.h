#ifndef PLOTTINGEXPORTER_H
#define PLOTTINGEXPORTER_H

#ifndef Plottingexporter_H
#define Plottingexporter_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata/core.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class Plottingexporter:public QWidget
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
    Plottingexporter(QWidget *parent = 0);
    QVector<int> Upsidenumbers, Downsidenumbers;//selection /**< TODO */ /*!< TODO */
    int mode;//0 = printGNUSelectedThickOneFrame, 1 = printGraceSelectedThick,2=printGraceAllThick,3=printGraceSelectedArea,4=printGraceAllArea /**< TODO */ /*!< TODO */
    int MaxFramenum; /**< TODO */ /*!< TODO */
    int Framenum; /**< TODO */ /*!< TODO */
    core *mycore; /**< TODO */ /*!< TODO */
    /**
     * @brief
     *
     * @param current
     * @param max
     */
    /*!
     \brief

     \param current
     \param max
    */
    void setFrames(int current, int max);




    QString fileName; /**< TODO */ /*!< TODO */
private:
    /**
     * @brief
     *
     * @param numbers
     * @return bool
     */
    /*!
     \brief

     \param numbers
     \return bool
    */
    bool plotALL(QList<int> numbers);
    /**
     * @brief
     *
     * @param numbers
     * @return bool
     */
    /*!
     \brief

     \param numbers
     \return bool
    */
    bool plotArea(QList<int> numbers );
    /**
     * @brief
     *
     * @param numbers
     * @return bool
     */
    /*!
     \brief

     \param numbers
     \return bool
    */
    bool plotThick(QList<int> numbers );

    QPushButton *ChooseUpsideFile; /**< TODO */ /*!< TODO */

    QPushButton *closeB; /**< TODO */ /*!< TODO */


    QLabel *checksidelabel; /**< TODO */ /*!< TODO */
    QLabel *typelabel; /**< TODO */ /*!< TODO */
    QLabel *contentlabel; /**< TODO */ /*!< TODO */
    QLabel *selectframeslabel; /**< TODO */ /*!< TODO */
    QLabel *chooseFrameslabel; /**< TODO */ /*!< TODO */

    QLabel *checkalllabel; /**< TODO */ /*!< TODO */
    QLabel *SingleArea; /**< TODO */ /*!< TODO */
    QLabel *SingleX; /**< TODO */ /*!< TODO */
    QLabel *SingleY; /**< TODO */ /*!< TODO */
    QLabel *SingleXY; /**< TODO */ /*!< TODO */
    QCheckBox *SingleAreaX; /**< TODO */ /*!< TODO */
    QCheckBox *SingleAreaY; /**< TODO */ /*!< TODO */
    QCheckBox *SingleAreaXY; /**< TODO */ /*!< TODO */
    QCheckBox *checkallMol; /**< TODO */ /*!< TODO */
    QLabel *checkselectlabel; /**< TODO */ /*!< TODO */
    QCheckBox *checkselectMol; /**< TODO */ /*!< TODO */
    QLabel *checkarealabel; /**< TODO */ /*!< TODO */
    QCheckBox *checkArea; /**< TODO */ /*!< TODO */
    QLabel *checkthickabel; /**< TODO */ /*!< TODO */
    QCheckBox *checkThick; /**< TODO */ /*!< TODO */
    QLabel *checkallFrameslabel; /**< TODO */ /*!< TODO */
    QCheckBox *allFrames; /**< TODO */ /*!< TODO */
    QLabel *checkSelectFrameslabel; /**< TODO */ /*!< TODO */
     QCheckBox *selectFrames; /**< TODO */ /*!< TODO */
    QLabel *checkbeginlabel; /**< TODO */ /*!< TODO */
    QComboBox *beginframe; /**< TODO */ /*!< TODO */
    QLabel *checkendlabel; /**< TODO */ /*!< TODO */
    QComboBox *endframe; /**< TODO */ /*!< TODO */
    QComboBox *side; /**< TODO */ /*!< TODO */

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
    void singleAreaXToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void singleAreaYToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void singleAreaXYToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void checkallToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void checkselectToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void checkAreaToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void checkThickToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void allFramesToggled();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void beginFrameChanged();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void endFrameChanged();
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
    void selectFramesToggled();


};


#endif // Plottingexporter_H


#endif // PLOTTINGEXPORTER_H
