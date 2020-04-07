#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "data/setup_parameters.hpp"
#include <QString>
#include <QVector3D>
#include <QVector2D>
#include <QHash>
#include <vector>
#include <stdlib.h>

using namespace std;

struct AtomMeta
{
    QString name;
    QString residue_name;
    int atom_number;
    int molecule_number;
    float vdw_radius;
};

struct SimulationFrame
{
    float box_x, box_y, box_z;
    int timestamp;
    vector<QVector3D> atom_coordinates;
};

struct VoronoiCell
{
    vector<QVector2D> vertices;
    float area;
    float thickness;
    AtomMeta *atom_pointer;
};

struct VoronoiDiagram
{
    vector<VoronoiCell> voronoi_cells;
};

class Simulation
{
public:
    Simulation(setup_parameters s);
    Simulation(int key_atoms, int frames);

private:
    setup_parameters setup_params_;
    vector<AtomMeta> atom_meta_information_;
    vector<SimulationFrame> simulation_frames_;
    QHash<QString, vector<VoronoiDiagram>> voronoi_diagrams_;
};

#endif // SIMULATION_HPP
