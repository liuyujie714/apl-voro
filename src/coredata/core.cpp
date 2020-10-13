//**************************************************************
//                  Core.cpp
//           Copyright (c) 2012 - 2013 by Gunther Lukat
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

#include "coredata/core.h"
//#include <omp.h>
#include "coredata/atom.h"
#include "coredata/membran.h"
#include "io/pdb/pdbreader.h"
#include "io/xdr/xdrreader.h"
#include <sstream>
#include <set>
#include <QFile>
#include<QProgressBar>


core::core(setup_parameters setup_params)
{
    setup_params_ = setup_params;
    leaflet_names.push_back("upside");
    leaflet_names.push_back("downside");
    offset = 0;
    reader = new Pdbreader();
    framemembrans.clear();
    ALLupsideAnumbers.reserve(1);
    // VDW radii in angstrom
    vdwradii.insert("H",1.1);
    vdwradii.insert("B",1.92);
    vdwradii.insert("C",1.70);
    vdwradii.insert("N",1.55);
    vdwradii.insert("O",1.52);
    vdwradii.insert("F",1.47);
    vdwradii.insert("S",1.80);
    vdwradii.insert("P",1.80);
    vdwradii.insert("I",1.98);
    vdwradii.insert("Na",2.27);
    vdwradii.insert("Ca",2.31);
    sync_frames[0] = 0;
    sync_frames[1] = 0;

    if (!setup_params.index.isEmpty())
    {
        QFile index_file;
        index_file.setFileName(setup_params.index);
        index_parser *ndx_parser = new index_parser(index_file);
        for (int i = 0; i < setup_params.protein_names.length(); i++)
            ndx_parser->get_content_section(&peptides, setup_params.protein_names[i]);
        delete  ndx_parser;
        ndx_parser = nullptr;
    }

    vdwcheck = setup_params.vdw_check;
    uprighttpm = setup_params.upright;
    downrighttpm = setup_params.upright;

    reader->setPath(setup_params.pdb);
    setPathTrr(setup_params.trj);
    firstFrame = setup_params.first_frame;
    stride = setup_params.stride;
    lastFrame = setup_params.last_frame;
    offset = setup_params.pbc_cutoff;
    thickmode = setup_params.modus;

    // Convert box dimensions from nm to angstrom
    double x_box = setup_params.x_box * 10;
    double y_box = setup_params.y_box * 10;
    double z_box = setup_params.z_box * 10;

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

    makeWorkingSetTrr(&atoms, x_box, y_box, z_box);

    int size = framemembrans.size();
    sync_frames[1] = unsigned(size - 1);

    #pragma omp parallel for
    for(int i = 0; i < size; i++)
    {
        framemembrans[i].makeVoronoi(offset,
                                     thickmode,
                                     vdwcheck,
                                     uprighttpm,
                                     downrighttpm);
    }
    getAtoms();
    setGlobals();
}


core::~core()
{
    if(reader != nullptr)
        delete(reader);
    reader = new Pdbreader();
    framemembrans.clear();

    mlist.clear();
    mlist.resize(0);
    for (int i = 0; i < leaflet_names.length(); i++)
        residues[leaflet_names[i]].clear();
}


void core::setPathTrr(QString Path)
{
    std::string tpath = Path.toStdString();
    trrpath=new char[tpath.length() +1];
    strcpy(trrpath ,tpath.c_str() );
}


void core::getAtoms()
{
    QSet<QString> stringset, stringlip;

    for (int i = 0; i < leaflet_names.length(); i++)
    {
         for (QHash<int, Atom> ::iterator it =
              framemembrans[0].leaflets[leaflet_names[i]]->QHside.begin();
              it!=  framemembrans[0].leaflets[leaflet_names[i]]->QHside.end();
              it++)
         {
             QString newname((it.value().getResname()));
             stringset.insert(newname);
             if(!it.value().isProt())
                 stringlip.insert(newname);
         }
         residues[leaflet_names[i]] = stringset.toList();
         lipids[leaflet_names[i]] = stringlip.toList();
         stringset.clear();
         stringlip.clear();
    }
    peptidenames = protein.keys();
}


void core::makeWorkingSetTrr(std::vector<Atom> *atoms,
                             double _maxX,
                             double _maxY,
                             double _maxZ)
{
    std::vector<Molecule> molecules;
    reader->getWorkingset(*atoms, molecules, vdwradii);
    Membran *mem = new Membran();


    if(peptides.size()>0)
    {
        QHash<QString, QList<int> > :: iterator it;
        for(it=peptides.begin(); it != peptides.end(); it++)
        {
            QHash<int,Atom>atomlist;
            reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii);
            mem->protein.insert(it.key(),atomlist);
            protein.insert(it.key(),atomlist);
        }
   }
   mem->maxX = _maxX;
   mem->maxY = _maxY;
   mem->maxZ = _maxZ;

   fillLayers(*atoms,molecules,*mem);
   framemembrans.insert(0,*mem);

   if (!setup_params_.trj.isEmpty())
   {
       Xdrreader *trrread = new Xdrreader(trrpath, firstFrame, stride, lastFrame);
       trrread->read(&framemembrans,&molecules,&mem->protein);
       delete(trrread);
   }

   delete(mem);
   delete(reader);
   reader = nullptr;

}


void core::fillLayers(std::vector<Atom> &atoms, std::vector<Molecule> &molecules, Membran &mem)
{
    /* Decide wether Atom is on the Upperside or Downside of the
     * Membrane and Fill the HASHMAP and NUMBERLISTS. Decision is made
     * based on lipid orientation.
     */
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
                        mem.leaflets["downside"]->QHside[a.getNumber()]=a;
                    }
                    if(sideindex ==1)
                    {
                        Atom a = molecules[i].list[keys[i2]];
                        molecules[i].included.push_back(a.getNumber());
                        a.setSide(1);
                        mem.leaflets["upside"]->QHside[a.getNumber()]=a;
                    }
                }
            }
        }
    }
}


//void core::makeWorkingSet(std::vector<Atom> *atoms,
//                          double _maxX,
//                          double _maxY,
//                          double _maxZ)
//{
//    std::vector<Molecule> molecules;
//    reader->getWorkingset(*atoms, molecules, vdwradii);
//    Membran *mem = new Membran();

//    if(peptides.size()>0)
//    {
//        QHash<QString, QList<int> > :: iterator it;
//        for(it=peptides.begin(); it != peptides.end(); it++)
//        {
//            QHash<int,Atom>atomlist;
//            reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii);
//            mem->protein.insert(it.key(),atomlist);
//            protein.insert(it.key(),atomlist);
//        }
//    }
//    mem->maxX = _maxX;
//    mem->maxY = _maxY;
//    mem->maxZ = _maxZ;

//    fillLayers(*atoms, molecules, *mem);

//    framemembrans.insert(0,*mem);

//    delete(mem);
//    delete(reader);
//    reader = nullptr;
//}



void core::make_working_set_2(setup_parameters setup_params)
{
    /* Create a Voronoi diagram for a single frame. */
    QHash<int, Membran> framemembrans_2;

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

    // Load simulation trajectory if applicable.
    if (!setup_params.trj.isEmpty())
    {
        Xdrreader *trrread = new Xdrreader(setup_params.trj.toLocal8Bit().data(),
                                           setup_params.first_frame,
                                           setup_params.stride,
                                           setup_params.last_frame);
        trrread->read(&framemembrans_2, &molecules, &mem->protein);
        delete(trrread);
    }

    delete(pdb_reader);
    delete(mem);
}


bool core::getcontent()
{
    mlist.clear();
    mlist.resize(0);
    QList<int> all;
    QHash<QString,QList<int> >::Iterator it;
    for(it = peptides.begin(); it != peptides.end(); it++)
    {
        all.append(it.value());
    }
    bool alpha =  reader->getList(mlist,all);
    return alpha;
}


void core::setGlobals()
{
    core::set_leaflet_globals("upside");
    core::set_leaflet_globals("downside");
    QSet<int> setup = QSet<int>::fromList(framemembrans[0].leaflets["upside"]->QHside.keys());
    QSet<int> setdown = QSet<int>::fromList(framemembrans[0].leaflets["downside"]->QHside.keys());
    ALLupsideAnumbers = setup.toList();
    ALLdownsideAnumbers = setdown.toList();
}


void core::set_leaflet_globals(QString leaflet_name)
{
    double min_area = framemembrans[0].leaflets[leaflet_name]->Minarea;
    double max_area = framemembrans[0].leaflets[leaflet_name]->Maxarea;
    double min_thickness = framemembrans[0].leaflets[leaflet_name]->Minthick;
    double max_thickness = framemembrans[0].leaflets[leaflet_name]->Maxthick;
    QSet<int> setup = QSet<int>::fromList(framemembrans[0].leaflets[leaflet_name]->QHside.keys());
    for(int i = 0; i < framemembrans.size(); i++)
    {
        QSet<int>tset = QSet<int>::fromList(framemembrans[i].leaflets[leaflet_name]->QHside.keys());
        setup.unite(tset);
        if(framemembrans[i].leaflets[leaflet_name]->Minarea < min_area)
            min_area = framemembrans[i].leaflets[leaflet_name]->Minarea;
        if(framemembrans[i].leaflets[leaflet_name]->Minthick < min_thickness)
            min_thickness = framemembrans[i].leaflets[leaflet_name]->Minthick;
        if(framemembrans[i].leaflets[leaflet_name]->Maxarea > max_area)
            max_area = framemembrans[i].leaflets[leaflet_name]->Maxarea;
        if(framemembrans[i].leaflets[leaflet_name]->Maxthick > max_thickness)
            max_thickness = framemembrans[i].leaflets[leaflet_name]->Maxthick;
    }
    this->max_thickness[leaflet_name] = max_thickness;
    this->min_thickness[leaflet_name] = min_thickness;
    this->max_area[leaflet_name] = max_area;
    this->min_area[leaflet_name] = min_area;
}


void core::setPreselection()
{
#pragma omp parallel for
    for(int i = 0 ; i < framemembrans.size();i++ )
    {
        QHash<int, Atom>::iterator it;
        QHash<int, Atom>::iterator it2;
        QList<int> il = selectionIndex[i];
        for(it = framemembrans[i].leaflets["upside"]->QHside.begin();
            it!=framemembrans[i].leaflets["upside"]->QHside.end();it++)
        {
            it.value().setpreselect(false);
            if(il.contains(it.value().getNumber()))
                it.value().setpreselect(true);
        }
        for(it2 = framemembrans[i].leaflets["downside"]->QHside.begin();
            it2!=framemembrans[i].leaflets["downside"]->QHside.end(); it2++)
        {
            it2.value().setpreselect(false);
            if(il.contains(it2.value().getNumber()))
               it2.value().setpreselect(true);
        }
    }
}


unsigned int* core::get_sync_frames()
{
    return sync_frames;
}


void core::set_sync_frame_1(unsigned int frame)
{
    sync_frames[0] = frame;
}


void core::set_sync_frame_2(unsigned int frame)
{
    sync_frames[1] = frame;
}


QStringList core::get_leaflet_names()
{
    return leaflet_names;
}
