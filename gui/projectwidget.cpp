#include "gui/projectwidget.h"
#include <QtGui>


Projectwindow::Projectwindow(QWidget *parent)
    :QWizard(parent)
{
//    QVBoxLayout *projectlayout = new QVBoxLayout;

//    // Widgets for frame selection
//    first_frame_sb = new QSpinBox(this);
//    first_frame_sb->setMinimum(0);
//    first_frame_sb->setMaximum(std::numeric_limits<int>::max());
//    first_frame_sb->setValue(0);
//    firstFrame = 0;
//    lastFrame_sb = new QSpinBox(this);
//    lastFrame_sb->setMinimum(-1);
//    lastFrame_sb->setMaximum(std::numeric_limits<int>::max());
//    lastFrame_sb->setValue(-1);
//    lastFrame = -1;
//    stride_sb = new QSpinBox(this);
//    stride_sb->setMinimum(1);
//    stride_sb->setMaximum(std::numeric_limits<int>::max());
//    stride_sb->setValue(1);
//    stride = 1;

//    QFrame *frame1 = new QFrame(this);
//    frame1->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);


//    // Widgets for controlling box size
//    projectlayout->addWidget(new QLabel("Box dimensions in nm:", this));
//    XVal= new QDoubleSpinBox(this);
//    XVal->setMinimum(0.0);
//    XVal->setMaximum(9999.9999);
//    YVal= new QDoubleSpinBox(this);
//    YVal->setMinimum(0.0);
//    YVal->setMaximum(9999.9999);
//    ZVal= new QDoubleSpinBox(this);
//    ZVal->setMinimum(0.0);
//    ZVal->setMaximum(9999.9999);
//    Cryst= new QCheckBox(this);
//    Cryst->setCheckState(Qt::Unchecked);
//    QFormLayout *formLayout0 = new QFormLayout;
//    formLayout0->addRow(tr("X"), XVal);
//    QFormLayout *formLayout1 = new QFormLayout;
//    formLayout1->addRow(tr("Y"), YVal);
//    QFormLayout *formLayout2 = new QFormLayout;
//    formLayout2->addRow(tr("Z"), ZVal);
//    QFormLayout *formLayout3 = new QFormLayout;
//    formLayout3->addRow(tr("detect by CRYST1 Record"), Cryst);
//    QHBoxLayout *Boxdim = new QHBoxLayout;
//    Boxdim->addLayout(formLayout0);
//    Boxdim->addLayout(formLayout1);
//    Boxdim->addLayout(formLayout2);

//    QVBoxLayout *Boxdim3 = new QVBoxLayout;
//    Boxdim3->addLayout(Boxdim);
//    Boxdim3->addLayout(formLayout3);

//    frame1->setLayout(Boxdim3);
//    projectlayout->addWidget(frame1);


//    // Widgets for algorithm options
//    offset = new QSpinBox(this);
//    offset->setMinimum(1);
//    offset->setMaximum(100);
//    offset->setValue(20);
//    thickalg = new QComboBox(this);
//    thickalg->addItem("Vertical neighbor (multi)");
//    thickalg->addItem("Vertical neighbor (single)");
//    pdb = "";
//    xtc = "";
//    index ="";
//    off = 20;
//    modus = 0;
//    crystX=0.0;
//    crystY=0.0;
//    crystZ=0.0;
//    valid = false;
//    path = QDir::homePath();

//    QFormLayout *formLayout = new QFormLayout;
//    formLayout->addRow(tr("&PBC cut-off distance in %:"), offset);
//    formLayout->addRow(tr("&Thickness Algorithm:"), thickalg);
//    formLayout->addRow(tr("&First frame:"), first_frame_sb);
//    formLayout->addRow(tr("&Stride:"), stride_sb);
//    formLayout->addRow(tr("&Last frame:"), lastFrame_sb);
//    QFrame *frame3 = new QFrame(this);
//    frame3->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
//    projectlayout->addWidget(new QLabel("Options:", this));
//    frame3->setLayout(formLayout);
//    projectlayout->addWidget(frame3);

//    // Widgets for file selection.
//    Indexlabel = new QLabel(this);
//    Indexlabel->setText("Include protein?");

//    IndexPath = new QLineEdit(this);
//    IndexPath->setReadOnly(true);


//    browseIndex = new QPushButton(this);
//    browseIndex->setText("index.ndx");
//    QHBoxLayout *indexchoose = new QHBoxLayout;
//    indexchoose->addWidget(IndexPath);
//    indexchoose->addWidget(browseIndex);

//    QVBoxLayout *indexarea = new QVBoxLayout;
//    indexarea->addWidget(Indexlabel);
//    indexarea->addLayout(indexchoose);
//    Pdblabel = new QLabel(this);
//    Pdblabel->setText("Path to PDB file...");

//    pdbPath = new QLineEdit(this);
//    pdbPath->setReadOnly(true);

//    browsePdb = new QPushButton(this);
//    browsePdb->setText("box.pdb");
//    QHBoxLayout *pdbchoose = new QHBoxLayout;
//    pdbchoose->addWidget(pdbPath);
//    pdbchoose->addWidget(browsePdb);
//    QVBoxLayout *pdbarea = new QVBoxLayout;
//    pdbarea->addWidget(Pdblabel);
//    pdbarea->addLayout(pdbchoose);
//    TrrLabel = new QLabel(this);
//    TrrLabel->setText("Path to .trr/.xtc file..");

//    trrPath = new QLineEdit(this);
//    trrPath->setDisabled(true);
//    trrPath->setReadOnly(true);

//    browseTrr = new QPushButton(this);
//    browseTrr->setText("traj.trr/.xtc");
//    browseTrr->setDisabled(true);
//    QHBoxLayout *trrchoose = new QHBoxLayout;
//    trrchoose->addWidget(trrPath);
//    trrchoose->addWidget(browseTrr);
//    QVBoxLayout *trrarea = new QVBoxLayout;
//    trrarea->addWidget(TrrLabel);
//    trrarea->addLayout(trrchoose);
//    QFrame *frame2 = new QFrame(this);
//    frame2->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
//    projectlayout->addWidget(new QLabel("Files:", this));
//    QVBoxLayout *frame2Layout= new QVBoxLayout;
//    frame2Layout->addLayout(pdbarea);
//    frame2Layout->addLayout(indexarea);
//    frame2Layout->addLayout(trrarea);
//    frame2->setLayout(frame2Layout);
//    projectlayout->addWidget(frame2);
//    QWizardPage *setup_page = new QWizardPage(this);
//    setup_page->setLayout(projectlayout);

    project_setup_page = new ProjectWizardPage(this);
    setPage(project_setup_id, project_setup_page);


    QWizardPage *lipid_selection_page = new QWizardPage(this);
    lipid_selection_page->setWindowFlags(Qt::Window);
    lipid_selection_page->setWindowTitle("Lipid Selection");
    molecule_tree = new Treeviewer();
    QVBoxLayout *treelayout = new QVBoxLayout;
    treelayout->addWidget(molecule_tree);
    lipid_selection_page->setLayout(treelayout);

    addPage(lipid_selection_page);

//    connections_setup();
//    okay = new QPushButton(this);
//    okay->setText("Okay");
//    okay->setDisabled(true);
//    abort = new QPushButton(this);
//    abort->setText("Abort");
//    QHBoxLayout *buttons = new QHBoxLayout;
//    buttons->addWidget(okay);
//    buttons->addWidget(abort);
//    projectlayout->addLayout(buttons);

    }


void Projectwindow::connections_setup()
{
    connect(browsePdb,SIGNAL(clicked()),this,SLOT(LoadFile()));
    connect(browseIndex,SIGNAL(clicked()),this,SLOT(LoadIndex()));
    connect(browseTrr,SIGNAL(clicked()),this,SLOT(LoadTrr()));
    connect(okay,SIGNAL(clicked()),this,SLOT(startover()));
    connect(abort,SIGNAL(clicked()),this,SLOT(projectcreatorClose()));
    connect(offset,SIGNAL(valueChanged(int)),this,SLOT(setOffsetValue(int)));
    connect(thickalg,SIGNAL(currentIndexChanged(int)),this,SLOT(setModeValue(int)));
    connect(XVal,SIGNAL(editingFinished()),this,SLOT(setXVal()));
    connect(YVal,SIGNAL(editingFinished()),this,SLOT(setYVal()));
    connect(ZVal,SIGNAL(editingFinished()),this,SLOT(setZVal()));
    connect(Cryst,SIGNAL(toggled(bool)),this,SLOT(setCryst(bool)));
    connect(first_frame_sb, SIGNAL(valueChanged(int)), this, SLOT(setFirstFrame(int)));
    connect(stride_sb, SIGNAL(valueChanged(int)), this, SLOT(setStride(int)));
    connect(lastFrame_sb, SIGNAL(valueChanged(int)), this, SLOT(setLastFrame(int)));
}


void Projectwindow::setXVal()
{
    BoxX = XVal->value();
}


void Projectwindow::setYVal()
{
     BoxY = YVal->value();
}


void Projectwindow::setZVal()
{
     BoxZ = ZVal->value();
}


void Projectwindow::setCryst(bool a)
{
    if(a)
    {
        ZVal->setEnabled(false);
        XVal->setEnabled(false);
        YVal->setEnabled(false);
        XVal->setValue(crystX/10.0);
        YVal->setValue(crystY/10.0);
        ZVal->setValue(crystZ/10.0);
        if(valid)
            okay->setEnabled(true);
    }else
    {
        ZVal->setEnabled(true);
        XVal->setEnabled(true);
        YVal->setEnabled(true);
        okay->setEnabled(true);
    }
}


void Projectwindow::setFirstFrame(int ff)
{
    firstFrame = ff;
    if (lastFrame != -1 && firstFrame >= lastFrame)
    {
        firstFrame = 0;
        first_frame_sb->setValue(0);
    }
}


void Projectwindow::setStride(int s)
{
    stride = s;
}


void Projectwindow::setLastFrame(int lf)
{
    lastFrame = lf;
    if (lastFrame != -1 && lastFrame <= firstFrame)
    {
        lastFrame = -1;
        lastFrame_sb->setValue(-1);
    }
}


void Projectwindow::startover()
{
    if(Cryst->checkState() == Qt::Unchecked  && ( XVal->value() >0.0 && YVal->value()>0.0 && ZVal->value()>0.0) && valid)
    {
          BoxX=XVal->value()*10.0;
          BoxY=YVal->value()*10.0;
          BoxZ=ZVal->value()*10.0;
          emit done(pdb,xtc,index,off,modus,BoxX,BoxY,BoxZ, firstFrame, stride, lastFrame);
    }
    else if(Cryst->checkState() == Qt::Checked  && ( XVal->value() >0.0 && YVal->value()>0.0 && ZVal->value()>0.0) && valid)
    {
          BoxX=XVal->value()*10.0;
          BoxY=YVal->value()*10.0;
          BoxZ=ZVal->value()*10.0;
          emit done(pdb,xtc,index,off,modus,BoxX,BoxY,BoxZ, firstFrame, stride, lastFrame);
    }
    else
    {
        QMessageBox msgBox;
        msgBox.setText("Please ensure the boxdimensions are > 0.0");
        msgBox.exec();
        return;
    }
    close();
}


void Projectwindow::LoadIndex()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open Index"), path, tr("Trajectory (*.ndx)"));

    if (fileName.isEmpty())
        return;
    index= fileName;
    path = fileName;
    IndexPath->setText(index);
}


void Projectwindow::LoadTrr()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open Trajectory"), path, tr("Trajectory (*.trr *xtc)"));

    if (fileName.isEmpty())
        return;
    xtc = fileName;
    path = fileName;
    trrPath->setText(xtc);
}


void Projectwindow::LoadFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Open Coordinates"),
                                                    path,
                                                    tr("Coordinate Files (*.pdb)"));
    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    pdb = fileName;
    path = fileName;
    pdbPath->setText(pdb);
    trrPath->setEnabled(true);
    browseTrr->setEnabled(true);
    QTextStream in(&file);

    while (!in.atEnd())
    {
        QString line = in.readLine();
        if(line.startsWith("CRYST1"))
        {
            crystX =line.mid(6,9).trimmed().toDouble();
            crystY =line.mid(15,9).trimmed().toDouble();
            crystZ =line.mid(24,9).trimmed().toDouble();
            valid = true;
            okay->setEnabled(true);
            if(Cryst->checkState()==Qt::Checked)
            {
                XVal->setValue(crystX/10.0);
                YVal->setValue(crystY/10.0);
                ZVal->setValue(crystZ/10.0);
                okay->setEnabled(true);
                return;
            }
            return;
        }
    }
}


void Projectwindow::setModeValue(int a)
{
    modus = a;
}


void Projectwindow::setOffsetValue(int a)
{
    off = a;
}


void Projectwindow::projectcreatorClose()
{
    close();
}
