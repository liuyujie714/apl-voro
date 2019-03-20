#ifndef INDEXTREE_H
#define INDEXTREE_H
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTextStream>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QWidget>
#include <QFrame>
#include <QTreeWidget>
#include <QFile>
#include <QStringList>
#include <QVector>
#include <QHash>
#include "io/ndx/index_parser.hpp"




/*!
 \brief

*/
class Indextree : public QWidget
{
    Q_OBJECT
public:
/*!
 \brief

 \param parent
*/
    Indextree(QWidget *parent = 0);


    /*!
     \brief

     \param _path
    */
    void FillTree(QString _path);

    /*!
     \brief

    */
    void fileread();

    /*!
     \brief

     \param V
    */
    void secread(QString V);
    QTreeWidget *restree; /*!< TODO */
    QPushButton *okay,*abort;  /*!< TODO */
    QDoubleSpinBox *upright; /*!< TODO */
    QComboBox *vdw;  /*!< TODO */
    index_parser *ip;

    /*!
     \brief

    */
    void clear();
    QString path; /*!< TODO */
    QStringList list; /*!< TODO */
    QStringList selected; /*!< TODO */
    QHash < QString, QList <int>  > *intlist; /*!< TODO */

private:

    /*!
     \brief

    */
    void setupTree();

    /*!
     \brief

     \param section
     \param line
     \return bool
    */
    bool isSection(QString section, QString line);

    QLabel *label; /*!< TODO */
public slots:

/*!
 \brief

*/
void prot();

/*!
 \brief

 \param x
*/
void vdwcheck(int x);
signals:

    /*!
     \brief

     \param vdwstate
     \param upwards
     \param downwards
    */
    void done(int vdwstate, double upwards, double downwards);
};

#endif




