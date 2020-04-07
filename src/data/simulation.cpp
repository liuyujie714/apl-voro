#include "simulation.hpp"

Simulation::Simulation(setup_parameters s)
{
    setup_params_ = s;
}

Simulation::Simulation(int key_atoms, int frames)
{
    /* Fill object with mock data to test memory efficiency. */

    // Setup parameters
    setup_params_.name = "Test Simulation";
    setup_params_.pdb = "/home/martin/MD/0_Simulations/02_PAK_c_6PMB/init_PAK_c_6PMB.pdb";
    setup_params_.trj = "/home/martin/MD/0_Simulations/02_PAK_c_6PMB/mdrun1100.xtc";
    setup_params_.index = "/home/martin/MD/0_Simulations/02_PAK_c_6PMB/index.ndx";
    setup_params_.modus = 1;
    setup_params_.first_frame = 1;
    setup_params_.stride = 1;
    setup_params_.last_frame = -1;
    setup_params_.vdw_check = 1;
    setup_params_.x_box = 15.0;
    setup_params_.y_box = 15.0;
    setup_params_.z_box = 15.0;
    setup_params_.protein_names << "PMB";
    setup_params_.key_atoms << "DDM P8" << "DPE P8" << "DPP P" << "LH0 P" << "LP0 P";


    srand(1);

    // Atom meta information
    for (int i = 0; i < key_atoms; i++)
    {
        AtomMeta a;
        a.name = "P3";
        a.residue_name = "DDM";
        a.atom_number = i;
        a.molecule_number = 2 * i;
        a.vdw_radius = float(rand() % 1000) / 100;
        atom_meta_information_.push_back(a);
    }

    // Simulation frames
    for (int i = 0; i < frames; i++)
    {
        SimulationFrame s;
        s.box_x = float(rand() % 1000) / 100;
        s.box_y = float(rand() % 1000) / 100;
        s.box_z = float(rand() % 1000) / 100;
        s.timestamp = i;

        for (int j = 0; j < key_atoms; j++)
        {
            QVector3D p(float(rand() % 1000) / 100, float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            s.atom_coordinates.push_back(p);
        }

        simulation_frames_.push_back(s);
    }

    // Voronoi diagrams
    for (int i = 0; i < frames; i++)
    {
        VoronoiDiagram v1;
        VoronoiDiagram v2;
        int down_keys = 0;
        int up_keys = 0;
        if (key_atoms%2 == 0)
        {
            down_keys = key_atoms / 2;
            up_keys = key_atoms / 2;
        }
        else
        {
            down_keys = key_atoms / 2 + 1;
            up_keys = key_atoms / 2;
        }

        for (int j = 0; j < up_keys; j++)
        {
            VoronoiCell c1;
            QVector2D p1(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p2(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p3(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p4(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p5(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p6(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            c1.vertices.push_back(p1);
            c1.vertices.push_back(p2);
            c1.vertices.push_back(p3);
            c1.vertices.push_back(p4);
            c1.vertices.push_back(p5);
            c1.vertices.push_back(p6);
            c1.area = float(rand() % 1000) / 100;
            c1.thickness = float(rand() % 1000) / 100;
            c1.atom_pointer = &atom_meta_information_[size_t(j)];
            v1.voronoi_cells.push_back(c1);
        }
        for (int j = 0; j < down_keys; j++)
        {
            VoronoiCell c2;
            QVector2D p7(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p8(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p9(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p10(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p11(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            QVector2D p12(float(rand() % 1000) / 100, float(rand() % 1000) / 100);
            c2.vertices.push_back(p7);
            c2.vertices.push_back(p8);
            c2.vertices.push_back(p9);
            c2.vertices.push_back(p10);
            c2.vertices.push_back(p11);
            c2.vertices.push_back(p12);
            c2.area = float(rand() % 1000) / 100;
            c2.thickness = float(rand() % 1000) / 100;
            c2.atom_pointer = &atom_meta_information_[size_t(j)];
            v2.voronoi_cells.push_back(c2);
        }
        voronoi_diagrams_["up"].push_back(v1);
        voronoi_diagrams_["down"].push_back(v2);
    }
}
