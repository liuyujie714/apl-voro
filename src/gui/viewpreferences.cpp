#include "viewpreferences.h"


viewPreferences::viewPreferences(graphViewer &view_1,
                                 int method,
                                 QWidget *parent)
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
    //TODO: Make color scale preview work
    voronoi_view = &view_1;
    bgcolor = voronoi_view->bgcolor;
    linecolor = voronoi_view->linecolor;
    selectcolor = voronoi_view->selectcolor;
    gridcolor = voronoi_view->gridcolor;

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

    // Color margins

    QLabel *color_margins = new QLabel("Coloring margins:");
    QButtonGroup *area_grp = new QButtonGroup();
    area_global = new QRadioButton("global area margins ()");
    area_local = new QRadioButton("local area margins");
    area_custom = new QRadioButton("custom area margins");
    area_cmax_sb = new QDoubleSpinBox();
    area_cmax_sb->setRange(0, 1000);
    area_cmax_sb->setValue(voronoi_view->max_area());
    area_cmax_sb->setDisabled(true);
    area_cmin_sb = new QDoubleSpinBox();
    area_cmin_sb->setRange(0, 1000);
    area_cmin_sb->setDisabled(true);
    QHBoxLayout *area_custom_hbl = new QHBoxLayout();
    area_custom_hbl->addWidget(area_cmin_sb);
    area_custom_hbl->addWidget(area_cmax_sb);
    area_global->setChecked(true);
    area_grp->addButton(area_global);
    area_grp->addButton(area_local);
    area_grp->addButton(area_custom);
    QButtonGroup *thickness_grp = new QButtonGroup();
    thickness_global = new QRadioButton("global thickness margins ()");
    thickness_local = new QRadioButton("local thickness margins");
    thickness_custom = new QRadioButton("custom thickness margins");
    thickness_cmax_sb = new QDoubleSpinBox();
    thickness_cmax_sb->setRange(0, 1000);
    thickness_cmax_sb->setDisabled(true);
    thickness_cmin_sb = new QDoubleSpinBox();
    thickness_cmin_sb->setRange(0, 1000);
    thickness_cmin_sb->setDisabled(true);
    QHBoxLayout *thickness_custom_hbl = new QHBoxLayout();
    thickness_custom_hbl->addWidget(thickness_cmin_sb);
    thickness_custom_hbl->addWidget(thickness_cmax_sb);
    thickness_global->setChecked(true);
    thickness_grp->addButton(thickness_global);
    thickness_grp->addButton(thickness_local);
    thickness_grp->addButton(thickness_custom);
    QVBoxLayout *area_margins_layout = new QVBoxLayout();
    area_margins_layout->addWidget(area_global);
    area_margins_layout->addWidget(area_local);
    area_margins_layout->addWidget(area_custom);
    area_margins_layout->addLayout(area_custom_hbl);
    QVBoxLayout *thickness_margins_layout = new QVBoxLayout();
    thickness_margins_layout->addWidget(thickness_global);
    thickness_margins_layout->addWidget(thickness_local);
    thickness_margins_layout->addWidget(thickness_custom);
    thickness_margins_layout->addLayout(thickness_custom_hbl);
    QHBoxLayout *margins_layout = new QHBoxLayout();
    margins_layout->addLayout(area_margins_layout);
    margins_layout->addLayout(thickness_margins_layout);

    connect(area_grp, SIGNAL(buttonClicked(int)), this, SLOT(change_area_margins(int)));
    connect(thickness_grp, SIGNAL(buttonClicked(int)), this, SLOT(change_thickness_margins(int)));
    connect(area_cmax_sb, SIGNAL(valueChanged(double)), this, SLOT(update_margins(double)));
    connect(area_cmin_sb, SIGNAL(valueChanged(double)), this, SLOT(update_margins(double)));
    connect(thickness_cmax_sb, SIGNAL(valueChanged(double)), this, SLOT(update_margins(double)));
    connect(thickness_cmin_sb, SIGNAL(valueChanged(double)), this, SLOT(update_margins(double)));

    QVBoxLayout *marginsUplayout = new QVBoxLayout;
    marginsUplayout->addWidget(color_margins);
    marginsUplayout->addLayout(margins_layout);

    QFrame *upframe = new QFrame;
    upframe->setFrameStyle(QFrame::StyledPanel);
    upframe->setLayout(marginsUplayout);

    QVBoxLayout *layout = new QVBoxLayout;
    layout->addLayout(editlayout);
    layout->addWidget(upframe);

    setLayout(layout);
    coloringmethod = method;
    offset = 0.0;
    gridselector->setValue(voronoi_view->gridspace);

    connect(getlinecolor,SIGNAL(clicked()),this,SLOT(changelinecolor()));
    connect(getSelectionColor,SIGNAL(clicked()),this,SLOT(changeselectcolor()));
    connect(getbgcolor,SIGNAL(clicked()),this,SLOT(changebgcolor()));
    connect(getgridcolor,SIGNAL(clicked()),this,SLOT(changegridcolor()));
    connect(gridselector,SIGNAL(valueChanged(int)),this,SLOT(changegridsize()));
    connect(colorScaleCB,SIGNAL(currentIndexChanged(int)),this,SLOT(changeColorScale()));
}


void viewPreferences::changeColorScale()
{
    QString currentText = colorScaleCB->currentText();
    if (currentText == "Linear Gray")
        ColorGradients::setColorScale(GRAY);
    else if (currentText == "Heated Object")
        ColorGradients::setColorScale(HEATED);
    else if (currentText == "Rainbow")
        ColorGradients::setColorScale(RAINBOW);
    else
        ColorGradients::setColorScale(LOCS);
    emit needredraw(coloringmethod);
}


void viewPreferences::changelinecolor()
{
    linecolor = QColorDialog::getColor(Qt::black, this);
    if (linecolor.isValid())
    {
        linecolorlabel->setText(linecolor.name());
        linecolorlabel->setPalette(QPalette(linecolor));
        linecolorlabel->setAutoFillBackground(true);
        voronoi_view->linecolor = linecolor;
    }
    emit needredraw(coloringmethod);
}


void viewPreferences::changebgcolor()
{
    bgcolor = QColorDialog::getColor(Qt::black, this);
    if (bgcolor.isValid())
    {
        backgroundlabel->setText(bgcolor.name());
        backgroundlabel->setPalette(QPalette(bgcolor));
        backgroundlabel->setAutoFillBackground(true);
        voronoi_view->bgcolor = bgcolor;
        voronoi_view->setBackgroundBrush(bgcolor);
    }
    voronoi_view->blockSignals(true);
    emit needredraw(coloringmethod);
    voronoi_view->blockSignals(false);
}


void viewPreferences::changeselectcolor()
{
    selectcolor = QColorDialog::getColor(Qt::black, this);
    if (selectcolor.isValid())
    {
        selectionColorlabel->setText(selectcolor.name());
        selectionColorlabel->setPalette(QPalette(selectcolor));
        selectionColorlabel->setAutoFillBackground(true);
        voronoi_view->selectcolor = selectcolor;
    }
    voronoi_view->blockSignals(true);
    emit needredraw(coloringmethod);
    voronoi_view->blockSignals(false);
}


void viewPreferences::changegridcolor()
{
    gridcolor = QColorDialog::getColor(Qt::black, this);
    if (gridcolor.isValid())
    {
        gridcolorlabel->setText(gridcolor.name());
        gridcolorlabel->setPalette(QPalette(gridcolor));
        gridcolorlabel->setAutoFillBackground(true);
        voronoi_view->gridcolor = gridcolor;
    }
    voronoi_view->updateGrid();
}


void viewPreferences::changegridsize()
{
    gridsize = gridselector->value();
    voronoi_view->gridspace = gridsize;
    voronoi_view->updateGrid();
}


void viewPreferences::changemargins()
{
    voronoi_view->blockSignals(true);



    emit setglobals(Upminarea->currentIndex(),
                    Upmaxarea->currentIndex(),
                    Upminthick->currentIndex(),
                    Upmaxthick->currentIndex());
    emit needredraw(coloringmethod);
    voronoi_view->blockSignals(false);
}

void viewPreferences::change_area_margins(int)
{
    voronoi_view->blockSignals(true);

    if (area_global->isChecked())
    {
        area_cmin_sb->setDisabled(true);
        area_cmax_sb->setDisabled(true);
        emit set_area_margin_mode(0);
    }
    else if (area_local->isChecked())
    {
        area_cmin_sb->setDisabled(true);
        area_cmax_sb->setDisabled(true);
        emit set_area_margin_mode(1);
    }
    else if (area_custom->isChecked())
    {
        area_cmin_sb->setEnabled(true);
        area_cmax_sb->setEnabled(true);
        emit set_area_margin_mode(2);
    }

    voronoi_view->blockSignals(false);
}


void viewPreferences::change_thickness_margins(int)
{
    voronoi_view->blockSignals(true);

    if (thickness_global->isChecked())
    {
        thickness_cmin_sb->setDisabled(true);
        thickness_cmax_sb->setDisabled(true);
        emit set_thickness_margin_mode(0);
    }
    else if (thickness_local->isChecked())
    {
        thickness_cmin_sb->setDisabled(true);
        thickness_cmax_sb->setDisabled(true);
        emit set_thickness_margin_mode(1);
    }
    else if (thickness_custom->isChecked())
    {
        thickness_cmin_sb->setEnabled(true);
        thickness_cmax_sb->setEnabled(true);
        emit set_thickness_margin_mode(2);
    }

    voronoi_view->blockSignals(false);
}

void viewPreferences::custom_area_margins(double &min, double &max)
{
    min = area_cmin_sb->value();
    max = area_cmax_sb->value();
}

void viewPreferences::custom_thickness_margins(double &min, double &max)
{
    min = thickness_cmin_sb->value();
    max = thickness_cmax_sb->value();
}


void viewPreferences::update_margins(double)
{
    emit needredraw(coloringmethod);
}
