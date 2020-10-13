#include "voronoi.hpp"


Voronoi::Voronoi(){}

void Voronoi::calculate(vector<QVector2D> key_atoms,
                        int pbc_cutoff,
                        float box_x,
                        float box_y,
                        vector<VoronoiDiagram> &diagram_frame)
{
    // Create duplicate sites for periodic boundary conditions.
    unsigned long key_atom_number = key_atoms.size();
    for (unsigned int i = 0; i < key_atom_number; i++)
    {
        if (key_atoms[i].x() < box_x * float(pbc_cutoff) / 100)
            key_atoms.push_back(QVector2D(key_atoms[i].x() + box_x, key_atoms[i].y()));
        if (key_atoms[i].x() > box_x * (1 - float(pbc_cutoff) / 100))
            key_atoms.push_back(QVector2D(key_atoms[i].x() - box_x, key_atoms[i].y()));

    }

    key_atom_number = key_atoms.size();
    for (unsigned int i = 0; i < key_atom_number; i++)
    {
        if (key_atoms[i].y() < box_y * float(pbc_cutoff) / 100)
            key_atoms.push_back(QVector2D(key_atoms[i].x(), key_atoms[i].y() + box_y));
        if (key_atoms[i].y() > box_y * (1 - float(pbc_cutoff) / 100))
            key_atoms.push_back(QVector2D(key_atoms[i].x(), key_atoms[i].y() - box_y));
    }


}
