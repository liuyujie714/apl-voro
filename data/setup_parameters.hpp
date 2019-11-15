#ifndef SETUP_PARAMETERS_HPP
#define SETUP_PARAMETERS_HPP
#include <QString>

#include <QString>
#include <QStringList>


struct setup_parameters
{
    QString pdb, trj, index;
    int pbc_cutoff;
    int modus;
    int first_frame;
    int stride;
    int last_frame;
    int vdw_check;
    int upright;
    double x_box, y_box, z_box;
    QStringList protein_names, key_atoms;
};

#endif // SETUP_PARAMETERS_HPP
