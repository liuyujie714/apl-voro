#include "membranehandlerwidget.hpp"

MembraneHandlerWidget::MembraneHandlerWidget(unsigned int memID)
{
    // Set membrane ID
    this->memID = memID;

    // Setup widget label
    // TODO: Membrane name will come from the project setup
    membrane_name = new QLabel(this);
    QString mem_ID_string;
    membrane_name->setText(QString("Membrane ").append(mem_ID_string.setNum(memID)));

    // Setup for buttons.
    voronoi_view_button = new QToolButton(this);
    voronoi_view_button->setIconSize(QSize(30, 30));
    voronoi_view_button->setFixedSize(32, 32);
    voronoi_view_button->setFocusPolicy(Qt::StrongFocus);
    voronoi_view_button->setStyleSheet("QToolButton { border: none }");
    voronoi_view_button->setIcon(QIcon(QPixmap(":img/Voro_Icon.png")));
    plot2d_button = new QToolButton(this);
    plot2d_button->setIconSize(QSize(30, 30));
    plot2d_button->setFixedSize(32, 32);
    plot2d_button->setStyleSheet("QToolButton { border: none }");
    plot2d_button->setIcon(QIcon(QPixmap(":img/Graph_Icon.png")));
    averages_button = new QToolButton(this);
    averages_button->setIconSize(QSize(30, 30));
    averages_button->setFixedSize(32, 32);
    averages_button->setStyleSheet("QToolButton { border: none }");
    averages_button->setIcon(QIcon(QPixmap(":img/Average_Icon.png")));
    properties_button = new QToolButton(this);
    properties_button->setIconSize(QSize(30, 30));
    properties_button->setFixedSize(32, 32);
    properties_button->setStyleSheet("QToolButton { border: none }");
    properties_button->setIcon(QIcon(QPixmap(":img/Properties_Icon.png")));
    graph3d_button = new QToolButton(this);
    graph3d_button->setIconSize(QSize(30, 30));
    graph3d_button->setFixedSize(32, 32);
    graph3d_button->setStyleSheet("QToolButton { border: none }");
    graph3d_button->setIcon(QIcon(QPixmap(":img/3d_Icon.png")));

    // put all UI elements in the right place
    QBoxLayout *top_layout = new QBoxLayout(QBoxLayout::TopToBottom, this);

    //QBoxLayout *buttons_layout = new QBoxLayout(QBoxLayout::LeftToRight, this);

    QSplitter *buttons_splitter = new QSplitter(Qt::Horizontal);
    buttons_splitter->addWidget(voronoi_view_button);
    buttons_splitter->addWidget(plot2d_button);
    buttons_splitter->addWidget(averages_button);
    buttons_splitter->addWidget(properties_button);
    buttons_splitter->addWidget(graph3d_button);

    top_layout->addWidget(membrane_name);
    top_layout->addWidget(buttons_splitter);

    setLayout(top_layout);
    connect_signals();
}


void MembraneHandlerWidget::connect_signals()
{
    connect(voronoi_view_button, SIGNAL(clicked()), this, SLOT(create_voronoi_view()));
    connect(plot2d_button, SIGNAL(clicked()), this, SLOT(create_2d_view()));
    connect(averages_button, SIGNAL(clicked()), this, SLOT(create_averages_view()));
    connect(properties_button, SIGNAL(clicked()), this, SLOT(create_properties_view()));
}


void MembraneHandlerWidget::create_voronoi_view()
{
    emit signal_voronoi_view(memID);
}


void MembraneHandlerWidget::create_2d_view()
{
    emit signal_2d_view(memID);
}


void MembraneHandlerWidget::create_averages_view()
{
    emit signal_averages_view(memID);
}


void MembraneHandlerWidget::create_properties_view()
{
    emit signal_properties_view(memID);
}
