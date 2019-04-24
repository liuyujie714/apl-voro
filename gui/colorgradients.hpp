#ifndef COLORSGRADIENTS_HPP
#define COLORSGRADIENTS_HPP
#include <QLinearGradient>
#include <QColor>

#define LOCS    1
#define GRAY    2
#define HEATED  3
#define RAINBOW 4

/**
 * @brief The ColorGradients class provides a number of color gradients that can be used for visualization.
 */
class ColorGradients
{
private:
    static QColor locs[256];
    static QColor linearGray[256];
    static QColor heatedObject[256];
    static QColor rainbow[256];
    static QColor* currentColorList();
    static QColor* getColorList(int colorListID);
    static int scaleID;
public:
    ColorGradients();
    static QLinearGradient getGradient(int gradientID);
    static QLinearGradient currentGradient();
    static QColor colorAtValue(double value, double minv, double maxv);
    static void setColorScale(int colorScaleID);
    static int getColorScaleID();
};
static ColorGradients colorGradients = ColorGradients();
#endif // COLORSGRADIENTS_HPP
