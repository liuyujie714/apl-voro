//**************************************************************
//
//           Copyright (c) 2012 - 2020 by Gunther Lukat, Martin Kern
//
//
//    This program is free software; you can redistribute it and/or modify
//    it under the terms of the GNU General Public License as published by
//    the Free Software Foundation; either version 2 of the License, or
//    (at your option) any later version.
//
//    This program is distributed in the hope that it will be useful,
//    but WITHOUT ANY WARRANTY; without even the implied warranty of
//    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//    GNU General Public License for more details.
//
//    You should have received a copy of the GNU General Public License
//    along with this program; if not, write to the Free Software
//    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307
//    USA or visit their web site at www.gnu.org .
//**************************************************************

#ifndef SIMULATION_HPP
#define SIMULATION_HPP

#include "data/setup_parameters.hpp"
#include "io/pdb/pdbreader.h"
#include "io/xdr/xdrreader.h"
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


struct AtomStruct
{
    QVector3D postion;
    AtomMeta *meta_information;
};


struct VoronoiCell
{
    std::vector<QVector2D> vertices;
    float area;
    float thickness;
    AtomMeta *atom_pointer;
};

struct VoronoiDiagram
{
    std::vector<VoronoiCell> voronoi_cells;
};


struct SimulationFrame
{
    float box_x, box_y, box_z;
    float timestamp;
    std::vector<QVector3D> atom_coordinates;
    QHash<QString, std::vector<VoronoiDiagram>> voronoi_diagrams;
};


class Simulation
{
public:
    Simulation(setup_parameters s);
    Simulation(int key_atoms, int frames);
    const setup_parameters setup_params() {return setup_params_;}
    const std::vector<AtomMeta>* atom_meta_information() {return &atom_meta_information_;}

private:
    setup_parameters setup_params_;
    std::vector<AtomMeta> atom_meta_information_;
    std::vector<SimulationFrame> simulation_frames_;
    QHash<QString, std::vector<VoronoiDiagram>> voronoi_diagrams_;
};

#endif // SIMULATION_HPP
