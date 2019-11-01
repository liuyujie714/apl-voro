#ifndef PROJECTWIDGET_H
#define PROJECTWIDGET_H
#include <QtGui>
#if QT_VERSION >= 0x050000
#include <QtWidgets>
#endif
#include "coredata/core.h"
#include "treeviewer.h"
#include "projectwizardpage.hpp"
#include <limits>


class Projectwindow : public QWizard
{
    Q_OBJECT
public:
    Projectwindow(QWidget *parent = nullptr);
    QLabel *Pdblabel, *Indexlabel,*TrrLabel;
    QLineEdit *trrPath,*IndexPath ,*pdbPath;
    QDoubleSpinBox *XVal,*YVal,*ZVal;
    QSpinBox *offset, *first_frame_sb, *stride_sb, *lastFrame_sb;
    QCheckBox *Cryst;
    QComboBox *thickalg;
    QPushButton *browsePdb, *browseTrr, *browseIndex, *okay, *abort;
    bool valid;
    core *mycore;

private:
    enum {project_setup_id, protein_selection_id, lipid_selection_id};
    Treeviewer *molecule_tree;
    QString pdb,xtc,index;
    QString path;
    int off, modus, firstFrame, stride, lastFrame;
    double BoxX, BoxY, BoxZ, crystX, crystY, crystZ;

    ProjectWizardPage *project_setup_page;

    void connections_setup();

private slots:
    void LoadTrr();
    void LoadFile();
    void LoadIndex();
    void setModeValue(int a);
    void setOffsetValue(int a);
    void projectcreatorClose();
    void startover();
    void setXVal();
    void setYVal();
    void setZVal();
    void setCryst(bool a);
    void setFirstFrame(int firstFrame);
    void setStride(int stride);
    void setLastFrame(int lastFrame);

signals:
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
