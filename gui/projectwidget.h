#ifndef PROJECTWIDGET_H
#define PROJECTWIDGET_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata/core.h"
#include <limits>


/**
 * @brief
 *
 */
/*!
 \brief

*/
class Projectwindow : public QWidget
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
    Projectwindow(QWidget *parent = 0);
    QLabel *Pdblabel, *Indexlabel,*TrrLabel; /**< TODO */ /*!< TODO */
    QLineEdit *trrPath,*IndexPath ,*pdbPath; /**< TODO */ /*!< TODO */
    QDoubleSpinBox *XVal,*YVal,*ZVal; /**< TODO */ /*!< TODO */
    QSpinBox *offset, *first_frame_sb, *stride_sb, *lastFrame_sb; /**< TODO */ /*!< TODO */
    QCheckBox *Cryst; /**< TODO */ /*!< TODO */
    QComboBox *thickalg; /**< TODO */ /*!< TODO */
    QPushButton *browsePdb, *browseTrr,*browseIndex,*okay,*abort; /**< TODO */ /*!< TODO */
    bool valid; /**< TODO */ /*!< TODO */
    core *mycore; /**< TODO */ /*!< TODO */
private:
    QString pdb,xtc,index; /**< TODO */ /*!< TODO */
    QString path; /**< TODO */ /*!< TODO */
    int off, modus, firstFrame, stride, lastFrame; /**< TODO */ /*!< TODO */
    double BoxX,BoxY,BoxZ,crystX,crystY,crystZ; /**< TODO */ /*!< TODO */

private slots:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void LoadTrr();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void LoadFile();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void LoadIndex();
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void setModeValue(int a);
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void setOffsetValue(int a);
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void projectcreatorClose();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void startover();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setXVal();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setYVal();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setZVal();
    /**
     * @brief
     *
     * @param a
     */
    /*!
     \brief

     \param a
    */
    void setCryst(bool a);

    void setFirstFrame(int firstFrame);
    void setStride(int stride);
    void setLastFrame(int lastFrame);
signals:
    /**
     * @brief
     *
     * @param pdb
     * @param xtc
     * @param index
     * @param pbcoffset
     * @param modus
     * @param x
     * @param y
     * @param z
     */
    /*!
     \brief

     \param pdb
     \param xtc
     \param index
     \param pbcoffset
     \param modus
     \param x
     \param y
     \param z
    */
    void done(QString pdb,
              QString xtc,
              QString index,
              int pbcoffset,
              int modus,
              double x,
              double y,
              double z,
              int firstFrame,
              int stride,
              int lastFrame);

};

#endif // PROJECTWINDOW_H
