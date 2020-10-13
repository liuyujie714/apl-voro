#ifndef VORONOI_HPP
#define VORONOI_HPP

#include "data/simulation.hpp"
#include "data/setup_parameters.hpp"
#include "geom/triangulation.h"

class Voronoi
{
public:
    Voronoi();
    static void calculate(vector<QVector2D> key_atoms,
                          int pbc_cutoff,
                          float box_x,
                          float box_y,
                          vector<VoronoiDiagram> &diagram_frame);

private:
    static void pbcp_correct_from(QVector3D &atom,  float maxX, float maxY);
};

#endif // VORONOI_HPP
