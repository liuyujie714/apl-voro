#ifndef VORONOIVIEW_H
#define VORONOIVIEW_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include <QGLWidget>
#include "coredata/core.h"
#include "graphviewer.h"
#include "selectiontree.h"
#include "viewpreferences.h"
#include "gui/datamodels/treecellmodell.h"
#include "gui/graphicobjects/legend.h"
#include "gui/criterionwidget.h"
#include "io/xml/writesavexml.h"
#include "frameprinterwidget.h"



/*!
 \brief

*/
class Voronoiview :public QDockWidget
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

    Voronoiview(unsigned int memID, QWidget *parent = nullptr);
    FramePrinterWidget *exportingwidget;
    graphViewer *view; /**< TODO */ /*!< TODO */
    SelectionTree *selectionTree; /**< TODO */ /*!< TODO */
    TreeCellModell *cellandTree; /**< TODO */ /*!< TODO */
    CriterionWidget *critmaker; /**< TODO */ /*!< TODO */
    int side; /**< TODO */ /*!< TODO */
    QList<QPair<QString,QColor> > RCList; /**< TODO */ /*!< TODO */
 //  QList<QPair<int,QColor> > ACList,NCList,DCList;
 //   QList<QPair<int,QColor> > NCList;
    QToolBar *toolbar; /**< TODO */ /*!< TODO */
    QToolButton *colorbutton, *imgexport, *gridsel, *drawleg, *exportFile; /**< TODO */ /*!< TODO */
    QLabel *coloringlabel; /**< TODO */ /*!< TODO */
    QComboBox *coloringmethod; /**< TODO */ /*!< TODO */

   QHash<QString,Critall > *criterias; /**< TODO */ /*!< TODO */

   viewPreferences *vp; /**< TODO */ /*!< TODO */
   Legend *leg; /**< TODO */ /*!< TODO */
   QList<int> numbers; /**< TODO */ /*!< TODO */
   bool needrecolor; /**< TODO */ /*!< TODO */
   bool useglobalminarea; /**< TODO */ /*!< TODO */
   bool useglobalmaxarea; /**< TODO */ /*!< TODO */
   bool useglobalminthick; /**< TODO */ /*!< TODO */
   bool useglobalmaxthick; /**< TODO */ /*!< TODO */

   double maxarea; /**< TODO */ /*!< TODO */
   double minarea; /**< TODO */ /*!< TODO */
   double globalmaxarea; /**< TODO */ /*!< TODO */
   double globalminarea; /**< TODO */ /*!< TODO */
   double maxthick; /**< TODO */ /*!< TODO */
   double minthick; /**< TODO */ /*!< TODO */
   double globalmaxthick; /**< TODO */ /*!< TODO */
   double globalminthick; /**< TODO */ /*!< TODO */

   Layer *actuallayer; /**< TODO */ /*!< TODO */
   int currentframe;

   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void setCellColorsByType();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void getTreeSelections();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void FillFirst(core *c);
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void UpdateTreeandView();
   /**
    * @brief
    *
    * @param nums
    */
   /*!
    \brief

    \param nums
   */
   void getSelectedNumbers(QList<int> &nums);

   /**
    * @brief
    *
    * @param critlist
    * @param and_or
    */
   /*!
    \brief

    \param critlist
    \param and_or
   */
   void SelectmatchCriterion_List(QList<Criterion> critlist, bool and_or);

   /**
    * @brief
    *
    * @param _maxarea
    * @param _minarea
    * @param _globalmaxarea
    * @param _globalminarea
    * @param _maxthick
    * @param _minthick
    * @param _globalmaxthick
    * @param _globalminthick
    */
   /*!
    \brief

    \param _maxarea
    \param _minarea
    \param _globalmaxarea
    \param _globalminarea
    \param _maxthick
    \param _minthick
    \param _globalmaxthick
    \param _globalminthick
   */
   void setValues(double _maxarea, double _minarea, double _globalmaxarea, double _globalminarea, double _maxthick, double _minthick, double _globalmaxthick, double _globalminthick);

   void set_core(core *c);
   unsigned int getID();

public slots:
   /**
    * @brief
    *
    * @param a
    */
   /*!
    \brief

    \param a
   */
   void addCriteria(QString a);
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void showCriteriamaker();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void selectCriteria();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void setcoloringMethod();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void UpdateView();
   /**
    * @brief
    *
    */
   /*!
    \brief

   */
   void showlegend();
   /**
    * @brief
    *
    * @param minareabool
    * @param maxareabool
    * @param minthickbool
    * @param maxthickbool
    */
   /*!
    \brief

    \param minareabool
    \param maxareabool
    \param minthickbool
    \param maxthickbool
   */
   void settingglobals(int minareabool,int maxareabool,int minthickbool,int maxthickbool);
private:
   unsigned int memID;
    /**
     * @brief
     *
     * @param event
     */
    /*!
     \brief

     \param event
    */
    void closeEvent(QCloseEvent *event);

    core *vcore;

private slots:

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setCheck();
    /**
     * @brief
     *
     * @param item
     */
    /*!
     \brief

     \param item
    */
    void TreeSelectionsUpdate(QTreeWidgetItem *item);

    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setViewSelect();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void exportImage();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setColors();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void toggleGrid();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void setItemcolor();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void exportDat();


 signals:
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void needredraw();
    /**
     * @brief
     *
     */
    /*!
     \brief

    */
    void closing();
    /**
     * @brief
     *
     * @param int
     */
    /*!
     \brief

     \param int
    */
    void critcreate(int);



};

#endif // VORONOIVIEW_H
