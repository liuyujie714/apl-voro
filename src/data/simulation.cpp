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

#include "simulation.hpp"

Simulation::Simulation(setup_parameters setup_params)
{
    setup_params_ = setup_params;
    SimulationFrame temp_frame;
    Pdbreader::parse(setup_params, &atom_meta_information_, &temp_frame);
    simulation_frames_.push_back(temp_frame);

    /* Create a Voronoi diagram for a single frame. */

    // Define VdW radii
    QHash<QString, double> vdwradii_2;
    vdwradii_2.insert("H", 1.1);
    vdwradii_2.insert("B", 1.92);
    vdwradii_2.insert("C", 1.70);
    vdwradii_2.insert("N", 1.55);
    vdwradii_2.insert("O", 1.52);
    vdwradii_2.insert("F", 1.47);
    vdwradii_2.insert("S", 1.80);
    vdwradii_2.insert("P", 1.80);
    vdwradii_2.insert("I", 1.98);
    vdwradii_2.insert("Na", 2.27);
    vdwradii_2.insert("Ca", 2.31);

    QHash<QString, QHash<int, Atom> >protein_2;
    std::vector<Atom> atoms;
    for (int i = 0; i < setup_params.key_atoms.length(); i++)
    {
        QString residue_name = setup_params.key_atoms[i].split(" ")[0];
        QString atom_name = setup_params.key_atoms[i].split(" ")[1];
        Atom key_atom;
        key_atom.setResname(residue_name);
        key_atom.setName(atom_name);
        atoms.push_back(key_atom);
    }

    QHash<QString, QList<int>> peptides_2;
    if (!setup_params.index.isEmpty())
    {
        QFile index_file;
        index_file.setFileName(setup_params.index);
        index_parser *ndx_parser = new index_parser(index_file);
        for (int i = 0; i < setup_params.protein_names.length(); i++)
            ndx_parser->get_content_section(&peptides_2, setup_params.protein_names[i]);
        delete  ndx_parser;
        ndx_parser = nullptr;
    }

    std::vector<Molecule> molecules;
    Membran *mem = new Membran();
    Pdbreader *pdb_reader = new Pdbreader();
    pdb_reader->setPath(setup_params.pdb);
    pdb_reader->getResidues(atoms, molecules, vdwradii_2);

    if(peptides_2.size()>0)
    {
        QHash<QString, QList<int> > :: iterator it;
        for(it=peptides_2.begin(); it != peptides_2.end(); it++)
        {
            QHash<int,Atom>atomlist;

            pdb_reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii_2);

            mem->protein.insert(it.key(),atomlist);
            protein_2.insert(it.key(),atomlist);
        }
    }

    mem->maxX = setup_params.x_box;
    mem->maxY = setup_params.y_box;
    mem->maxZ = setup_params.z_box;

    // Assign key atoms to leaflets
    int sideindex;
    for(unsigned int i = 0; i<molecules.size(); i++ )
    {
        sideindex = molecules[i].detectSide(); //0=downside, 1 = upside

        QList<int> keys = molecules[i].list.keys();
        qSort(keys.begin(), keys.end());
        for(int i2 = 0; i2< keys.size(); i2++)
        {
            for(unsigned int i3 = 0; i3 < atoms.size(); i3++)
            {
                QString molname1(((molecules[i].list[keys[i2]]).getResname()));
                QString molname2(((atoms)[i3].getResname()));
                QString aname1((molecules[i].list[keys[i2]]).getName());
                QString aname2(((atoms)[i3]).getName());
                if(molname1.compare(molname2) == 0 && aname1.compare(aname2)== 0)
                {
                    if(sideindex ==0)
                    {
                        Atom a = molecules[i].list[keys[i2]];
                        molecules[i].included.push_back(a.getNumber());
                        a.setSide(0);
                        mem->leaflets["downside"]->QHside[a.getNumber()]=a;
                    }
                    if(sideindex ==1)
                    {
                        Atom a = molecules[i].list[keys[i2]];
                        molecules[i].included.push_back(a.getNumber());
                        a.setSide(1);
                        mem->leaflets["upside"]->QHside[a.getNumber()]=a;
                    }
                }
            }
        }
    }

    // Calculate Voronoi diagrams
    mem->makeVoronoi(setup_params.pbc_cutoff,
                     setup_params.modus,
                     setup_params.vdw_check,
                     setup_params.upright,
                     setup_params.upright);

    QHash<int, Membran> framemembrans;
    // Load simulation trajectory if applicable.
    if (!setup_params.trj.isEmpty())
    {
        Xdrreader *trrread = new Xdrreader(setup_params.trj.toLocal8Bit().data(),
                                           setup_params.first_frame,
                                           setup_params.stride,
                                           setup_params.last_frame);
        trrread->read(&framemembrans, &molecules, &mem->protein);
        delete(trrread);
    }

    for (int i = 0; i < framemembrans.size(); i++)
    {
        SimulationFrame sim_frame;
        sim_frame.box_x = float(framemembrans[i].maxX);
        sim_frame.box_y = float(framemembrans[i].maxY);
        sim_frame.box_z = float(framemembrans[i].maxZ);
        sim_frame.timestamp = float(framemembrans[i].time);

        VoronoiDiagram voro_top;
        VoronoiDiagram voro_bottom;

        for (QHash<int, Atom>::iterator it = framemembrans[i].leaflets["upside"]->QHside.begin();
             it != framemembrans[i].leaflets["upside"]->QHside.end(); it++)
        {
            sim_frame.atom_coordinates.push_back(it.value().position());
            VoronoiCell v_cell;
            v_cell.area = float(it.value().getArea());
            v_cell.thickness = float(it.value().getThick());
            for (int j = 0; j < it.value().getVcell().length(); j++)
                v_cell.vertices.push_back(QVector2D(it.value().getVcell()[j]));
            for (unsigned int j = 0; j < atom_meta_information_.size(); j ++)
            {
                if (it.value().getNumber() == atom_meta_information_[j].atom_number)
                    v_cell.atom_pointer = &atom_meta_information_[j];
            }
        }

        for (QHash<int, Atom>::iterator it = framemembrans[i].leaflets["downside"]->QHside.begin();
             it != framemembrans[i].leaflets["downside"]->QHside.end(); it++)
        {
            sim_frame.atom_coordinates.push_back(it.value().position());
            VoronoiCell v_cell;
            v_cell.area = float(it.value().getArea());
            v_cell.thickness = float(it.value().getThick());
            for (int j = 0; j < it.value().getVcell().length(); j++)
                v_cell.vertices.push_back(QVector2D(it.value().getVcell()[j]));
            for (unsigned int j = 0; j < atom_meta_information_.size(); j ++)
            {
                if (it.value().getNumber() == atom_meta_information_[j].atom_number)
                    v_cell.atom_pointer = &atom_meta_information_[j];
            }
        }

        for (QHash<QString, QHash<int, Atom> >::iterator it = framemembrans[i].protein.begin();
             it != framemembrans[i].protein.end(); it++)
        {
            for (QHash<int, Atom>::iterator ait = it.value().begin(); ait != it.value().end(); ait++)
                sim_frame.atom_coordinates.push_back(ait.value().position());
        }

    }


    delete(pdb_reader);
    delete(mem);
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
