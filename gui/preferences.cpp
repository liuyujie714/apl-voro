#include "gui/preferences.h"


preferences::preferences(QWidget *parent)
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

    Downminthick = new QComboBox;
    Downminthick->addItems(minlist);

    Downmaxthick = new QComboBox;
    Downmaxthick->addItems(maxlist);

    Downminarea = new QComboBox;
    Downminarea->addItems(minlist);

    Downmaxarea = new QComboBox;
    Downmaxarea->addItems(maxlist);

    QLabel *upsidemargins = new QLabel;
    upsidemargins->setText("Upside Coloring Margins: ");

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

    QLabel *downsidemargins = new QLabel;
    downsidemargins->setText("Downside Coloring Margins");


    QFormLayout *DownMinmargins = new QFormLayout;
    DownMinmargins->addRow(tr("Minimum Area"),Downminarea);
    DownMinmargins->addRow(tr("Minimum Thick"),Downminthick);

    QFormLayout *DownMaxmargins = new QFormLayout;
    DownMaxmargins->addRow(tr("Maximum Area"),Downmaxarea);
    DownMaxmargins->addRow(tr("Maximum Thick"),Downmaxthick);



    QHBoxLayout *marginsdownside = new QHBoxLayout;
    marginsdownside->addLayout(DownMinmargins);
    marginsdownside->addLayout(DownMaxmargins);

    QVBoxLayout *marginsDownlayout = new QVBoxLayout;
    marginsDownlayout->addWidget(downsidemargins);
    marginsDownlayout->addLayout(marginsdownside);


    QFrame *downframe = new QFrame;
    downframe->setFrameStyle(QFrame::StyledPanel);
    downframe->setLayout(marginsDownlayout);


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
    layout->addWidget(downframe);




    setLayout(layout);

    connect(getlinecolor,SIGNAL(clicked()),this,SLOT(changelinecolor()));
    connect(getSelectionColor,SIGNAL(clicked()),this,SLOT(changeselectcolor()));
    connect(getbgcolor,SIGNAL(clicked()),this,SLOT(changebgcolor()));
    connect(getgridcolor,SIGNAL(clicked()),this,SLOT(changegridcolor()));
    connect(gridselector,SIGNAL(valueChanged(int)),this,SLOT(changegridsize()));

    connect(Downminarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Downmaxarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Downminthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Downmaxthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));

    connect(Upminarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upminthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));



}

void preferences::setViews(graphViewer &view_1, graphViewer &view_2,QList<int> upsideselections ,QList<int> downsideselections, int method, double coloringoffset)
{
    upselect = upsideselections;
    downselect = downsideselections;
    view1=&view_1;
    view2=&view_2;
    bgcolor = view1->bgcolor;
    linecolor = view1->linecolor;
    selectcolor = view1->selectcolor;
    coloringmethod = method;
    offset = coloringoffset;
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


}




void preferences::changelinecolor()
{


             linecolor = QColorDialog::getColor(Qt::black, this);

         if (linecolor.isValid()) {
             linecolorlabel->setText(linecolor.name());
             linecolorlabel->setPalette(QPalette(linecolor));
             linecolorlabel->setAutoFillBackground(true);
             view1->linecolor = linecolor;
             view2->linecolor = linecolor;

         }
         if(start)
         {
         //view1->updateScene(coloringmethod);



         //view2->updateScene(coloringmethod);
         }

}
void preferences::changebgcolor()
{


             bgcolor = QColorDialog::getColor(Qt::black, this);

         if (bgcolor.isValid()) {
             backgroundlabel->setText(bgcolor.name());
             backgroundlabel->setPalette(QPalette(bgcolor));
             backgroundlabel->setAutoFillBackground(true);
             view1->bgcolor = bgcolor;
             view2->bgcolor = bgcolor;
             view1->setBackgroundBrush(bgcolor);
             view2->setBackgroundBrush(bgcolor);

         }
         if(start)
         {
         view1->blockSignals(true);
         view2->blockSignals(true);
        // view1->scene()->clear();

         //view1->updateScene(coloringmethod);


        // view2->scene()->clear();
        // view2->updateScene(coloringmethod);

        // reselect();
         view1->blockSignals(false);
         view2->blockSignals(false);
         }
         //view2->viewport()->update();
}
void preferences::changeselectcolor()
{


             selectcolor = QColorDialog::getColor(Qt::black, this);

         if (selectcolor.isValid()) {
             selectionColorlabel->setText(selectcolor.name());
             selectionColorlabel->setPalette(QPalette(selectcolor));
             selectionColorlabel->setAutoFillBackground(true);
             view1->selectcolor = selectcolor;
             view2->selectcolor = selectcolor;

         }
         if(start)
         {
         view1->blockSignals(true);
         view2->blockSignals(true);


         //view1->updateScene(coloringmethod);



        // view2->updateScene(coloringmethod);
         view1->blockSignals(false);
         view2->blockSignals(false);
         }
}

void preferences::changegridcolor()
{


             gridcolor = QColorDialog::getColor(Qt::black, this);

         if (gridcolor.isValid()) {
             gridcolorlabel->setText(gridcolor.name());
             gridcolorlabel->setPalette(QPalette(gridcolor));
             gridcolorlabel->setAutoFillBackground(true);
             view1->gridcolor = gridcolor;
             view2->gridcolor = gridcolor;

         }
         if(start)
         {
         view1->updateGrid();
         view2->updateGrid();
         }
}



void preferences::changegridsize()
{


             gridsize = gridselector->value();


             view1->gridspace = gridsize;
             view2->gridspace = gridsize;
             if(start)
             {
             view1->updateGrid();
             view2->updateGrid();
             }

}

void preferences::reselect()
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
void preferences::changemargins()
{
    if(Upminarea->currentIndex()==0)
    {
    view1->useglobalminarea=0;
    }
    else
    {
      view1->useglobalminarea=1;
    }


    if(Upmaxarea->currentIndex()==0)
    {
    view1->useglobalmaxarea=0;
    }
    else
    {
      view1->useglobalmaxarea=1;
    }


    if(Upminthick->currentIndex()==0)
    {
    view1->useglobalminthick=0;
    }
    else
    {
      view1->useglobalminthick=1;
    }


    if(Upmaxthick->currentIndex()==0)
    {
    view1->useglobalmaxthick=0;
    }
    else
    {
      view1->useglobalmaxthick=1;
    }




    if(Downminarea->currentIndex()==0)
    {
    view2->useglobalminarea=0;
    }
    else
    {
      view2->useglobalminarea=1;
    }


    if(Downmaxarea->currentIndex()==0)
    {
    view2->useglobalmaxarea=0;
    }
    else
    {
      view2->useglobalmaxarea=1;
    }


    if(Downminthick->currentIndex()==0)
    {
    view2->useglobalminthick=0;
    }
    else
    {
      view2->useglobalminthick=1;
    }


    if(Downmaxthick->currentIndex()==0)
    {
    view2->useglobalmaxthick=0;
    }
    else
    {
      view2->useglobalmaxthick=1;
    }

    if(start)
    {
    view1->blockSignals(true);
    view2->blockSignals(true);


 //   view1->updateScene(coloringmethod);



   // view2->updateScene(coloringmethod);
    view1->blockSignals(false);
    view2->blockSignals(false);
    }
}


