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

core::core()
{
    offset = 0;
    reader = new Pdbreader();
    maxthickup=0;
    maxareaup = 0;
    minareaup=0;
    minthickup=0;
    minthickdown=0;
    minareadown=0;
    maxareadown=0;
    maxthickdown=0;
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

}

void core::clear()
{
    if(reader == NULL)
        delete(reader);
    reader = new Pdbreader();
    framemembrans.clear();
   // framemembrans.resize(0);

    mlist.clear();
    mlist.resize(0);
    Upresidues.clear();
    Downresidues.clear();
    maxthickup=0;
    maxareaup = 0;
    minareaup=0;
    minthickup=0;
    minthickdown=0;
    minareadown=0;
    maxareadown=0;
    maxthickdown=0;

}

void core::setPath(QString fullpath)
{
    reader->setPath(fullpath);
}

void core::setPathTrr(QString Path)
{
    std::string tpath = Path.toStdString();
    trrpath=new char[tpath.length() +1];
    strcpy(trrpath ,tpath.c_str() );
}

void core::getAtoms()
{


   QSet<QString> stringset,stringset2;
   QSet<QString> stringlip,stringlip2;
   QSet<QString> chain;
   QStringList chain_name;


   QHash<int, Atom> ::iterator it, it2;

    for (it = framemembrans[0].upside->QHside.begin(); it!=  framemembrans[0].upside->QHside.end(); it++)
    {

        QString newname((it.value().getResname()));        
        stringset.insert(newname);
        if(!it.value().isProt())
            stringlip.insert(newname);

    }


    for (it2 = framemembrans[0].downside->QHside.begin(); it2!=  framemembrans[0].downside->QHside.end(); it2++)
    {

        QString newname((it2.value().getResname()));
         stringset2.insert(newname);
         if(!it2.value().isProt())
             stringlip2.insert(newname);

    }


  peptidenames = protein.keys();


   // Downresidues.assign(stringset2.begin(),stringset2.end());
  //  stringset2.clear();
    Downresidues = stringset2.toList();
    Upresidues = stringset.toList();
    UpLipids = stringlip.toList();
     DownLipids = stringlip2.toList();
   // stringset.clear();
}

bool core::known(QString residuename)
{
    for(unsigned int i = 0; i<mlist.size();i++)
       {

        if(residuename.compare(mlist[i].molname)==0)
           return true;
       }
    return false;
}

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

   reader->getWorkingset(*atoms,molecules,vdwradii);
   if(peptides.size()>0)
   {
    QHash<QString, QList<int> > :: iterator it;
    int id = 100000;

    for(it=peptides.begin(); it != peptides.end(); it++)
    {     id ++;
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
   reader = NULL;
   delete(trrread);




}


//decide wether Atom is on the Upperside or Downside of the Membran an Fill the HASHMAP and NUMBERLISTS

void core::fillLayers(std::vector<Atom> &atoms,std::vector<Molecule> &molecules, Membran &mem)
{
    int sideindex;
    for(unsigned int i = 0; i<molecules.size(); i++ )//////iiiii
    {

            sideindex = molecules[i].detectSide(); //0=downside, 1 = upside

        //int a = molecules[i].list.size();
        QList<int> keys = molecules[i].list.keys();
         qSort(keys.begin(), keys.end());
        for(int i2 = 0; i2< keys.size(); i2++)
        {
            for(unsigned int i3 = 0; i3 < atoms.size(); i3++)
            {

               QString molname1(((molecules[i].list[keys[i2]]).getResname()));

                QString molname2((((atoms)[i3]).getResname()));
                QString aname1((molecules[i].list[keys[i2]]).getName());
                QString aname2(((atoms)[i3]).getName());

                if(molname1.compare(molname2) == 0 && aname1.compare(aname2)== 0)
                {

                    if(sideindex ==0)
                       {
                           Atom a = molecules[i].list[keys[i2]];
                           molecules[i].included.push_back(a.getNumber());
                           a.setSide(0);

                         //  mem.downside->side.push_back(a);
                           ///Try MAP
                           mem.downside->QHside[a.getNumber()]=a;
                           //downsideAnumbers.push_back(a.getNumber());

                       }
                    if(sideindex ==1)
                    {
                        Atom a = molecules[i].list[keys[i2]];
                        molecules[i].included.push_back(a.getNumber());
                        a.setSide(1);


                     //   mem.upside->side.push_back(a);
                        ///Try MAP
                        mem.upside->QHside[a.getNumber()]=a;
                        //upsideAnumbers.push_back(a.getNumber());
                    }
                }
            }
        }

    }

}

void core::makeWorkingSet(std::vector<Atom> *atoms, double _maxX, double _maxY, double _maxZ)
{

    std::vector<Molecule> molecules;

    reader->getWorkingset(*atoms,molecules,vdwradii);
    Membran *mem = new Membran();

    if(peptides.size()>0)
    {
     QHash<QString, QList<int> > :: iterator it;
     int id = 100000;
     for(it=peptides.begin(); it != peptides.end(); it++)
     {     id ++;
           QHash<int,Atom>atomlist;
           reader->getIndexedProtein(it.key(), it.value(), atomlist, vdwradii);
           mem->protein.insert(it.key(),atomlist);
           protein.insert(it.key(),atomlist);

     }

    }

   mem->maxX=_maxX;
   mem->maxY=_maxY;
   mem->maxZ=_maxZ;

   fillLayers(*atoms,molecules,*mem);

   framemembrans.insert(0,*mem);//push_back(*mem);

   if(reader == NULL)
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
    double minareaUp,minareaDown,minthickUp,minthickDown;
    double maxareaUp,maxareaDown,maxthickUp,maxthickDown;

    minareaUp= framemembrans[0].upside->Minarea;
    minthickUp= framemembrans[0].upside->Minthick;
    maxareaUp= framemembrans[0].upside->Maxarea;
    maxthickUp= framemembrans[0].upside->Maxthick;
    QSet<int> setup = QSet<int>::fromList(framemembrans[0].upside->QHside.keys());

    minareaDown= framemembrans[0].downside->Minarea;
    minthickDown= framemembrans[0].downside->Minthick;
    maxareaDown= framemembrans[0].downside->Maxarea;
    maxthickDown= framemembrans[0].downside->Maxthick;
    QSet<int> setdown = QSet<int>::fromList(framemembrans[0].downside->QHside.keys());

    for(int i = 0; i < framemembrans.size(); i++)
    {

        QSet<int>tset = QSet<int>::fromList(framemembrans[i].upside->QHside.keys());
        setup.unite(tset);
        if(framemembrans[i].upside->Minarea < minareaUp)
            minareaUp= framemembrans[i].upside->Minarea;
        if(framemembrans[i].upside->Minthick < minthickUp)
            minthickUp= framemembrans[i].upside->Minthick;
        if(framemembrans[i].upside->Maxarea > maxareaUp)
            maxareaUp = framemembrans[i].upside->Maxarea;
        if(framemembrans[i].upside->Maxthick > maxthickUp)
            maxthickUp= framemembrans[i].upside->Maxthick;

        QSet<int>tset2 = QSet<int>::fromList(framemembrans[i].downside->QHside.keys());
        setdown.unite(tset2);
        if(framemembrans[i].downside->Minarea < minareaDown)
            minareaDown= framemembrans[i].downside->Minarea;
        if(framemembrans[i].downside->Minthick < minthickDown)
            minthickDown= framemembrans[i].downside->Minthick;
        if(framemembrans[i].downside->Maxarea > maxareaDown)
            maxareaDown= framemembrans[i].downside->Maxarea;
        if(framemembrans[i].downside->Maxthick > maxthickDown)
            maxthickDown= framemembrans[i].downside->Maxthick;
    }

    maxthickup = maxthickUp;
    minthickup = minthickUp;
    maxareaup=maxareaUp;
    minareaup=minareaUp;
    maxthickdown=maxthickDown;
    minthickdown=minthickDown;
    maxareadown=maxareaDown;
    minareadown=minareaDown;
    ALLupsideAnumbers = setup.toList();
    ALLdownsideAnumbers = setdown.toList();
}


void core::precalculate3dplots()
{
//#pragma omp parallel for
    for(int i = 0 ; i < framemembrans.size();i++ )
    {
        framemembrans[i].calculate3dplots();
    }
}

void core::setPreselection()
{

#pragma omp parallel for
    for(int i = 0 ; i < framemembrans.size();i++ )
    {   QHash<int, Atom>::iterator it;
        QHash<int, Atom>::iterator it2;
        QList<int> il = selectionIndex[i];
        for(it = framemembrans[i].upside->QHside.begin(); it!=framemembrans[i].upside->QHside.end();it++)
           {
             it.value().setpreselect(false);
            if(il.contains(it.value().getNumber()))
               it.value().setpreselect(true);
           }
        for(it2 = framemembrans[i].downside->QHside.begin(); it2!=framemembrans[i].downside->QHside.end();it2++)
           {
             it2.value().setpreselect(false);
            if(il.contains(it2.value().getNumber()))
               it2.value().setpreselect(true);
           }
        /*
        for(int j = 0; j< il.size();j++)
        {
            int num =il[j];
            it=framemembrans[i].upside->QHside.find(num);
            it2=framemembrans[i].downside->QHside.find(num);
            if(it != framemembrans[i].upside->QHside.end())
               {
                framemembrans[i].upside->QHside[num].preselect = true;
            }else
            {
               framemembrans[i].upside->QHside[num].preselect = true;
            }
            if(it2 != framemembrans[i].downside->QHside.end())
               {
                framemembrans[i].downside->QHside[num].preselect = true;
            }else
            {
                framemembrans[i].downside->QHside[num].preselect = false;
            }

        }
        */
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
