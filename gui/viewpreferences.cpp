#include "viewpreferences.h"



viewPreferences::viewPreferences(graphViewer &view_1,int method,QWidget *parent)
    :QWidget(parent)
{
    int frameStyle = QFrame::Sunken | QFrame::Panel;

    //Labels that display the current color settings.
    backgroundlabel = new QLabel;
    selectionColorlabel = new QLabel;
    linecolorlabel = new QLabel;
    gridcolorlabel = new QLabel;
    colorScalePreview = new QLabel;
    QLabel *gridespacing = new QLabel;

    //Set frame styles for each label
    backgroundlabel->setFrameStyle(frameStyle);
    selectionColorlabel->setFrameStyle(frameStyle);
    linecolorlabel->setFrameStyle(frameStyle);
    gridcolorlabel->setFrameStyle(frameStyle);
    gridespacing->setFrameStyle(frameStyle);
    colorScalePreview->setFrameStyle(frameStyle);

    //Buttons for changing color settings and a spin box to change grid spacing
    QPushButton *getbgcolor = new QPushButton;
    QPushButton *getSelectionColor = new QPushButton;
    QPushButton *getlinecolor = new QPushButton;
    gridselector = new QSpinBox;
    gridselector->setMaximum(10);
    gridselector->setMinimum(1);
    QPushButton *getgridcolor = new QPushButton;

    //Combo box for color scale selection.
    QStringList colorScaleList;
    colorScaleList.append("LOCS");
    colorScaleList.append("Linear Gray");
    colorScaleList.append("Heated Object");
    colorScaleList.append("Rainbow");
    colorScaleCB = new QComboBox();
    colorScaleCB->addItems(colorScaleList);

    //Add text to the buttons
    getbgcolor->setText("BackgroundColor");
    getSelectionColor->setText("SelectionColor");
    getlinecolor->setText("LineColor");
    getgridcolor->setText("Gridcolor");

    //Obtain background colors for labels
    QLinearGradient gradient = ColorGradients::currentGradient();
    gradient.setStart(colorScalePreview->rect().topRight());
    gradient.setFinalStop(colorScalePreview->rect().topLeft());
    QPalette g = QPalette();
    //TODO: Make color scale preview work
    //g.setBrush(QPalette::Window ,gradient);

    view1=&view_1;
    bgcolor = view1->bgcolor;
    linecolor = view1->linecolor;
    selectcolor = view1->selectcolor;
    gridcolor = view1->gridcolor;

    //Set label texts. Color scale doesn't get a text.
    linecolorlabel->setText(linecolor.name());
    gridcolorlabel->setText(gridcolor.name());
    backgroundlabel->setText(bgcolor.name());
    selectionColorlabel->setText(selectcolor.name());
    gridespacing->setText("grid spacing in nm");

    //Set label background colors.
    linecolorlabel->setPalette(QPalette(linecolor));
    gridcolorlabel->setPalette(QPalette(gridcolor));
    backgroundlabel->setPalette(QPalette(bgcolor));
    colorScalePreview->setPalette(g);
    selectionColorlabel->setPalette(QPalette(selectcolor));

    //Apply background colors.
    linecolorlabel->setAutoFillBackground(true);
    gridcolorlabel->setAutoFillBackground(true);
    backgroundlabel->setAutoFillBackground(true);
    colorScalePreview->setAutoFillBackground(true);
    selectionColorlabel->setAutoFillBackground(true);

    //Vertical alignment for all labels.
    QVBoxLayout *labelslayout = new QVBoxLayout;
    labelslayout->addWidget(backgroundlabel);
    labelslayout->addWidget(selectionColorlabel);
    labelslayout->addWidget(linecolorlabel);
    labelslayout->addWidget(gridcolorlabel);
    labelslayout->addWidget(colorScalePreview);
    labelslayout->addWidget(gridespacing);

    //Vertical alignment for all buttons and the spin box.
    QVBoxLayout *buttonslayout = new QVBoxLayout;
    buttonslayout->addWidget(getbgcolor);
    buttonslayout->addWidget(getSelectionColor);
    buttonslayout->addWidget(getlinecolor);
    buttonslayout->addWidget(getgridcolor);
    buttonslayout->addWidget(colorScaleCB);
    buttonslayout->addWidget(gridselector);

    QHBoxLayout *editlayout = new QHBoxLayout;
    editlayout->addLayout(labelslayout);
    editlayout->addLayout(buttonslayout);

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

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addLayout(editlayout);
    layout->addWidget(upframe);

    setLayout(layout);
    coloringmethod = method;
    offset = 0.0;
    gridselector->setValue(view1->gridspace);

    connect(getlinecolor,SIGNAL(clicked()),this,SLOT(changelinecolor()));
    connect(getSelectionColor,SIGNAL(clicked()),this,SLOT(changeselectcolor()));
    connect(getbgcolor,SIGNAL(clicked()),this,SLOT(changebgcolor()));
    connect(getgridcolor,SIGNAL(clicked()),this,SLOT(changegridcolor()));
    connect(gridselector,SIGNAL(valueChanged(int)),this,SLOT(changegridsize()));


    connect(Upminarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxarea,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upminthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(Upmaxthick,SIGNAL(currentIndexChanged(int)),this,SLOT(changemargins()));
    connect(colorScaleCB,SIGNAL(currentIndexChanged(int)),this,SLOT(changeColorScale()));

}

void viewPreferences::changeColorScale()
{
    QString currentText = colorScaleCB->currentText();
    if (currentText == "Linear Gray")
    {
        ColorGradients::setColorScale(GRAY);
    }
    else if (currentText == "Heated Object")
    {
        ColorGradients::setColorScale(HEATED);
    }
    else if (currentText == "Rainbow")
    {
        ColorGradients::setColorScale(RAINBOW);
    }
    else
    {
        ColorGradients::setColorScale(LOCS);
    }
    emit needredraw(coloringmethod);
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
