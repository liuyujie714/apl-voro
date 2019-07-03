#include "membranehandlerwidget.hpp"

MembraneHandlerWidget::MembraneHandlerWidget(unsigned int memID)
{
    this->memID = memID;
    voronoi_view_button = new QPushButton("Voro");
    plot2d_button = new QPushButton("2d");
    averages_buttton = new QPushButton("Avg");
    QBoxLayout *bl = new QBoxLayout(QBoxLayout::LeftToRight, this);
    bl->addWidget(voronoi_view_button);
    bl->addWidget(plot2d_button);
    bl->addWidget(averages_buttton);
    setLayout(bl);

    connect(voronoi_view_button, SIGNAL(clicked()), this, SLOT(create_voronoi_view()));
    connect(plot2d_button, SIGNAL(clicked()), this, SLOT(create_2d_view()));
    connect(averages_buttton, SIGNAL(clicked()), this, SLOT(create_averages_view()));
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
