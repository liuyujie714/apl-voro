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
#include <omp.h>
#include "coredata/atom.h"
#include "coredata/membran.h"
#include "io/pdb/pdbreader.h"
#include "io/xdr/xdrreader.h"
#include <sstream>
#include <set>
#include <QFile>
#include<QProgressBar>

//core::core()
//{
//    leaflet_names.push_back("upside");
//    leaflet_names.push_back("downside");
//    offset = 0;
//    reader = new Pdbreader();
//    framemembrans.clear();
//    ALLupsideAnumbers.reserve(1);
//    // VDW radii in angstrom
//    vdwradii.insert("H",1.1);
//    vdwradii.insert("B",1.92);
//    vdwradii.insert("C",1.70);
//    vdwradii.insert("N",1.55);
//    vdwradii.insert("O",1.52);
//    vdwradii.insert("F",1.47);
//    vdwradii.insert("S",1.80);
//    vdwradii.insert("P",1.80);
//    vdwradii.insert("I",1.98);
//    vdwradii.insert("Na",2.27);
//    vdwradii.insert("Ca",2.31);
//    sync_frames[0] = 0;
//    sync_frames[1] = 0;
//    firstFrame = 0;
//    stride = 1;
//    lastFrame = -1;
//}


core::core(setup_parameters setup_params)
{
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

    name_ = setup_params.name;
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

    if (setup_params.trj.isEmpty())
        makeWorkingSet(&atoms, x_box, y_box, z_box);
    else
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


void core::clear()
{
    if(reader == nullptr)
        delete(reader);
    reader = new Pdbreader();
    framemembrans.clear();

    mlist.clear();
    mlist.resize(0);
    for (int i = 0; i < leaflet_names.length(); i++)
        residues[leaflet_names[i]].clear();
}


//void core::setPath(QString fullpath)
//{
//    reader->setPath(fullpath);
//}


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


//bool core::known(QString residuename)
//{
//    for(unsigned int i = 0; i<mlist.size();i++)
//    {
//        if(residuename.compare(mlist[i].molname)==0)
//           return true;
//    }
//    return false;
//}


void core::makeWorkingSetTrr(std::vector<Atom> *atoms,
                             double _maxX,
                             double _maxY,
                             double _maxZ)
{
    std::vector<Molecule> molecules;

    double maxX = 0;
    double maxY = 0;
    double maxZ = 0;

    maxX =_maxX;
    maxY =_maxY;
    maxZ =_maxZ;
    Membran *framemem = new Membran();

    reader->getWorkingset(*atoms, molecules, vdwradii);
    if(peptides.size()>0)
    {
        QHash<QString, QList<int> > :: iterator it;
        int id = 100000;

        for(it=peptides.begin(); it != peptides.end(); it++)
        {
            id ++;
            QHash<int,Atom>atomlist;
            reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii);
            framemem->protein.insert(it.key(),atomlist);
            protein.insert(it.key(),atomlist);
        }
   }

   framemem->maxX=maxX;
   framemem->maxY=maxY;
   framemem->maxZ=maxZ;

   fillLayers(*atoms,molecules,*framemem);

   Xdrreader *trrread = new Xdrreader(trrpath, firstFrame, stride, lastFrame);

   framemembrans.insert(0,*framemem);
   trrread->read(&framemembrans,&molecules,&framemem->protein);

   delete(framemem);
   delete(reader);
   reader = nullptr;
   delete(trrread);
}


void core::fillLayers(std::vector<Atom> &atoms,std::vector<Molecule> &molecules, Membran &mem)
{
    /* Decide wether Atom is on the Upperside or Downside of the
     * Membran an Fill the HASHMAP and NUMBERLISTS. Decision is made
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


void core::makeWorkingSet(std::vector<Atom> *atoms, double _maxX, double _maxY, double _maxZ)
{
    std::vector<Molecule> molecules;
    reader->getWorkingset(*atoms, molecules, vdwradii);
    Membran *mem = new Membran();

    if(peptides.size()>0)
    {
        QHash<QString, QList<int> > :: iterator it;
        int id = 100000;
        for(it=peptides.begin(); it != peptides.end(); it++)
        {
            id ++;
            QHash<int,Atom>atomlist;
            reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii);
            mem->protein.insert(it.key(),atomlist);
            protein.insert(it.key(),atomlist);
        }
    }
    mem->maxX=_maxX;
    mem->maxY=_maxY;
    mem->maxZ=_maxZ;

    fillLayers(*atoms, molecules, *mem);

    framemembrans.insert(0,*mem);

    if(reader == nullptr)
       delete(reader);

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


void core::precalculate3dplots()
{
    for(int i = 0 ; i < framemembrans.size();i++ )
        framemembrans[i].calculate3dplots();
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


void core::setTrrLoadParameters(int firstFrame, int stride, int lastFrame)
{
    this->firstFrame = firstFrame;
    this->stride = stride;
    this->lastFrame = lastFrame;
}


unsigned int* core::get_sync_frames()
{
    return sync_frames;
}


void core::set_sync_frames(unsigned int frame1, unsigned int frame2)
{
    sync_frames[0] = frame1;
    sync_frames[1] = frame2;
}


QStringList core::get_leaflet_names()
{
    return leaflet_names;
}
