#ifndef CRITERIONWIDGET_H
#define CRITERIONWIDGET_H
#include "criterionselector.h"
#include "coredata/atom.h"
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif

/*!
 \brief

*/
class CriterionWidget: public QWidget
{
     Q_OBJECT
public:

    /*!
     \brief

     \param wordlist
     \param QHash<QString
     \param _criterialist
     \param parent
    */
    explicit CriterionWidget(QStringList wordlist,QHash<QString,Critall > &_criterialist, QWidget *parent = 0);
QHash<QString,Critall > *criterialist; /*!< TODO */
QStringList residues; /*!< TODO */
QLineEdit *criterionName; /*!< TODO */
private:

     QLabel *descr1, *descr2; /*!< TODO */
QPushButton *ok;  /*!< TODO */
QComboBox *and_or;  /*!< TODO */
QHBoxLayout *layouttop; /*!< TODO */
CriterionSelector *choose1; /*!< TODO */
QVBoxLayout *centrallayout;  /*!< TODO */
QWidget *w0,*w1;  /*!< TODO */
QVBoxLayout *layout; /*!< TODO */
QHash<int,CriterionSelector*> wlist; /*!< TODO */

int counter;  /*!< TODO */
private slots:

/*!
 \brief

*/
void insertchooser();

/*!
 \brief

 \param a
*/
void remchooser(int a);


/*!
 \brief

*/
void getCriterias();
signals:

/*!
 \brief

 \param a
*/
void  criteriacreated(QString a);
};

#endif // CRITERIONWIDGET_H
