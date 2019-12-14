#ifndef MEMBRANEHANDLERWIDGET_HPP
#define MEMBRANEHANDLERWIDGET_HPP
#include <QtWidgets>

/**
 * @brief The MembraneHandlerWidget class will provide a small ui for each loaded membrane.
 * From the MembraneHandlerWidget you can open views for each respective membrane or close it.
 */

class MembraneHandlerWidget : public QWidget
{
    Q_OBJECT
public:
    MembraneHandlerWidget(unsigned int memID, QString name);


private:
    // An ID to reference the membrane data.
    unsigned int memID;
    // Buttons
    QToolButton *voronoi_view_button,
                *plot2d_button,
                *averages_button,
                *properties_button,
                *graph3d_button;

    QLabel *membrane_name;


    void connect_signals();

private slots:
    void create_voronoi_view();
    void create_2d_view();
    void create_averages_view();
    void create_properties_view();

signals:
    void signal_voronoi_view(unsigned int memID);
    void signal_2d_view(unsigned int memID);
    void signal_averages_view(unsigned int memID);
    void signal_properties_view(unsigned int memID);
};

#endif // MEMBRANEHANDLERWIDGET_HPP
