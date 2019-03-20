#include "viewpreferences.h"



viewPreferences::viewPreferences(graphViewer &view_1,int method,QWidget *parent)
    :QWidget(parent)
{
    int frameStyle = QFrame::Sunken | QFrame::Panel;


    backgroundlabel = new QLabel;
    backgroundlabel->setFrameStyle(frameStyle);
    QPushButton *getbgcolor = new QPushButton;
    getbgcolor->setText("BackgroundColor");



    selectionColorlabel = new QLabel;
    selectionColorlabel->setFrameStyle(frameStyle);
    QPushButton *getSelectionColor = new QPushButton;
    getSelectionColor->setText("SelectionColor");


    linecolorlabel = new QLabel;
    linecolorlabel->setFrameStyle(frameStyle);
    QPushButton *getlinecolor = new QPushButton;
    getlinecolor->setText("LineColor");


    gridcolorlabel = new QLabel;
    gridcolorlabel->setFrameStyle(frameStyle);

    QLabel *gridespacing = new QLabel;
    gridespacing->setFrameStyle(frameStyle);
    gridespacing->setText("grid spacing in nm");

    gridselector = new QSpinBox;
    gridselector->setMaximum(10);
    gridselector->setMinimum(1);


    QPushButton *getgridcolor = new QPushButton;
    getgridcolor->setText("Gridcolor");


    QVBoxLayout *labelslayout = new QVBoxLayout;
    labelslayout->addWidget(backgroundlabel);
    labelslayout->addWidget(selectionColorlabel);
    labelslayout->addWidget(linecolorlabel);
    labelslayout->addWidget(gridcolorlabel);
    labelslayout->addWidget(gridespacing);

    QStringList minlist;
    minlist.append("localmin");
    minlist.append("globalmin");
    QStringList maxlist;
    maxlist.append("localmax");
    maxlist.append("globalmax");

    Upminthick = new QComboBox;
    Upminthick->addItems(minlist);

    Upmaxthick = new QComboBox;
    Upmaxthick->addItems(maxlist);

    Upminarea = new QComboBox;
    Upminarea->addItems(minlist);

    Upmaxarea = new QComboBox;
    Upmaxarea->addItems(maxlist);


    QLabel *upsidemargins = new QLabel;
    upsidemargins->setText("Coloringmargins: ");

    QFormLayout *UpMinmargins = new QFormLayout;
    UpMinmargins->addRow(tr("Minimum Area"),Upminarea);
    UpMinmargins->addRow(tr("Minimum Thick"),Upminthick);

    QFormLayout *UpMaxmargins = new QFormLayout;
    UpMaxmargins->addRow(tr("Maximum Area"),Upmaxarea);
    UpMaxmargins->addRow(tr("Maximum Thick"),Upmaxthick);

    QHBoxLayout *marginsupside = new QHBoxLayout;
    marginsupside->addLayout(UpMinmargins);
    marginsupside->addLayout(UpMaxmargins);

    QVBoxLayout *marginsUplayout = new QVBoxLayout;
    marginsUplayout->addWidget(upsidemargins);
    marginsUplayout->addLayout(marginsupside);

    QFrame *upframe = new QFrame;
    upframe->setFrameStyle(QFrame::StyledPanel);
    upframe->setLayout(marginsUplayout);


    QVBoxLayout *buttonslayout = new QVBoxLayout;
    buttonslayout->addWidget(getbgcolor);
    buttonslayout->addWidget(getSelectionColor);
    buttonslayout->addWidget(getlinecolor);
    buttonslayout->addWidget(getgridcolor);
    buttonslayout->addWidget(gridselector);





    QHBoxLayout *editlayout = new QHBoxLayout;
    editlayout->addLayout(labelslayout);
    editlayout->addLayout(buttonslayout);



    QVBoxLayout *layout = new QVBoxLayout;
    layout->addLayout(editlayout);
    layout->addWidget(upframe);




    setLayout(layout);
    view1=&view_1;
    bgcolor = view1->bgcolor;
    linecolor = view1->linecolor;
    selectcolor = view1->selectcolor;
    coloringmethod = method;
    offset = 0.0;
    gridcolor = view1->gridcolor;
    gridselector->setValue(view1->gridspace);


    linecolorlabel->setText(linecolor.name());
    linecolorlabel->setPalette(QPalette(linecolor));
    linecolorlabel->setAutoFillBackground(true);

    gridcolorlabel->setText(gridcolor.name());
    gridcolorlabel->setPalette(QPalette(gridcolor));
    gridcolorlabel->setAutoFillBackground(true);

    backgroundlabel->setText(bgcolor.name());
    backgroundlabel->setPalette(QPalette(bgcolor));
    backgroundlabel->setAutoFillBackground(true);

    selectionColorlabel->setText(selectcolor.name());
    selectionColorlabel->setPalette(QPalette(selectcolor));
    selectionColorlabel->setAutoFillBackground(true);

    connect(getlinecolor,SIGNAL(clicked()),this,SLOT(changelinecolor()));
    connect(getSelectionColor,SIGNAL(clicked()),this,SLOT(changeselectcolor()));
    connect(getbgcolor,SIGNAL(clicked()),this,SLOT(changebgcolor()));
    connect(getgridcolor,SIGNAL(clicked()),this,SLOT(changegridcolor()));
    connect(gridselector,SIGNAL(valueChanged(int)),this,SLOT(changegridsize()));


    connect(Upminarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upminthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));



}






void viewPreferences::changelinecolor()
{


             linecolor = QColorDialog::getColor(Qt::black, this);

         if (linecolor.isValid()) {
             linecolorlabel->setText(linecolor.name());
             linecolorlabel->setPalette(QPalette(linecolor));
             linecolorlabel->setAutoFillBackground(true);
             view1->linecolor = linecolor;


         }

        // view1->updateScene(coloringmethod);
         emit needredraw(coloringmethod);





}
void viewPreferences::changebgcolor()
{


             bgcolor = QColorDialog::getColor(Qt::black, this);

         if (bgcolor.isValid()) {
             backgroundlabel->setText(bgcolor.name());
             backgroundlabel->setPalette(QPalette(bgcolor));
             backgroundlabel->setAutoFillBackground(true);
             view1->bgcolor = bgcolor;

             view1->setBackgroundBrush(bgcolor);


         }

         view1->blockSignals(true);

        // view1->scene()->clear();

        // view1->updateScene(coloringmethod);
emit needredraw(coloringmethod);



        // reselect();
         view1->blockSignals(false);


         //view2->viewport()->update();
}
void viewPreferences::changeselectcolor()
{


             selectcolor = QColorDialog::getColor(Qt::black, this);

         if (selectcolor.isValid()) {
             selectionColorlabel->setText(selectcolor.name());
             selectionColorlabel->setPalette(QPalette(selectcolor));
             selectionColorlabel->setAutoFillBackground(true);
             view1->selectcolor = selectcolor;


         }

         view1->blockSignals(true);
         emit needredraw(coloringmethod);
         //view1->updateScene(coloringmethod);




         view1->blockSignals(false);


}

void viewPreferences::changegridcolor()
{


             gridcolor = QColorDialog::getColor(Qt::black, this);

         if (gridcolor.isValid()) {
             gridcolorlabel->setText(gridcolor.name());
             gridcolorlabel->setPalette(QPalette(gridcolor));
             gridcolorlabel->setAutoFillBackground(true);
             view1->gridcolor = gridcolor;


         }

         view1->updateGrid();


}



void viewPreferences::changegridsize()
{


             gridsize = gridselector->value();


             view1->gridspace = gridsize;


             view1->updateGrid();



}

void viewPreferences::reselect()
{
    /*
    for( int i = 0 ; i < upselect.size(); i++ )
    {
        view1->setselect(upselect[i]);
    }
    for( int i2 = 0 ; i2 < downselect.size(); i2++ )
    {
        view2->setselect(downselect[i2]);
    }
    */
}
void viewPreferences::changemargins()
{

    view1->blockSignals(true);
    emit setglobals(Upminarea->currentIndex(),Upmaxarea->currentIndex(),Upminthick->currentIndex(),Upmaxthick->currentIndex());
    emit needredraw(coloringmethod);
    //view1->updateScene(coloringmethod);




    view1->blockSignals(false);






}
