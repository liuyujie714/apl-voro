/*
 *  Pdbreader.cpp
 *  testsets
 *
 *  Created by Merlin on 19.08.11.
 *  Copyright 2011 __MyCompanyName__. All rights reserved.
 *
 */

#include "io/pdb/pdbreader.h"
#include <string>
#include <QStringList>

#include <iostream>
#include <fstream>
#include "coredata/membran.h"
#include "coredata/molecule.h"



Pdbreader::Pdbreader()
{
    mymolnumber = -1;
    //mymol = new Molecule();
    linestartA="ATOM";
    linestartB="HETATOM";
}







Pdbreader::Pdbreader(QString pathline)
{

        mymolnumber = -1;
        mymol = new Molecule();
        path = pathline;
        linestartA="ATOM";
        linestartB="HETATOM";

}

bool Pdbreader::getBox(double &maxX, double &maxY, double &maxZ)
{
    std::string line = "x";
     QFile file(path);
    //std::ifstream datei(path.c_str());
    //datei.close();
   // datei.open(path);
    //std::cout<<path;
    char maxXchars[9];
    char maxYchars[9];
    char maxZchars[9];
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd()) {

        QString newline = in.readLine();
        std::string line = newline.toStdString();
     //   std::cout<<line<<"\n";

        {
         if (line.find("CRYST1") !=std::string::npos)
         {
             size_t length;


             length= line.copy(maxXchars,8,8);

             maxXchars[length]='\0';

             maxX = atof(maxXchars)/10.0;

             length= line.copy(maxYchars,8,17);

             maxYchars[length]='\0';

             maxY = atof(maxYchars)/10.0;

             length= line.copy(maxZchars,8,27);

             maxZchars[length]='\0';

             maxZ = atof(maxZchars)/10.0;
             break;

         }

        }
    }
    //datei.close();
    return true;
return true;
}

void Pdbreader::setPath(QString pathline)
{
    path= pathline;
}

bool Pdbreader::getList(std::vector<Molecule> &mlist, QList<int> numbers)
{
    mymol = new Molecule();
    moleculenameold ="old";
    int atomnumber = 0;

    QFile file(path);

       if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
           return false;

       QTextStream in(&file);
       while (!in.atEnd()) {
           QString line = in.readLine();

            if(line.startsWith("ATOM"))
           {
               // int atomnumber2 = line.mid(6,5).trimmed().toInt();
                atomnumber +=1;
                if(!numbers.contains(atomnumber))
                {

        QString atomname=line.mid(12,4).trimmed();
        QString residuename=line.mid(17,3).trimmed();

       // qDebug()<<atomname<<"///"<<residuename;

        int molnumber = line.mid(22,4).trimmed().toInt();
        double xwert= line.mid(30,8).trimmed().toDouble();
        double ywert = line.mid(38,8).trimmed().toDouble();
        double zwert = line.mid(46,8).trimmed().toDouble();
       // int atomnumber = line.mid(6,5).trimmed().toInt();

        Atom na;
        na.setName(atomname);
        na.setX(xwert);
        na.setY(ywert);
        na.setZ(zwert);
        na.setNumber(atomnumber);
        na.setResNumber(molnumber);// = molnumber;
        na.setResname(residuename);
        if(molnumber == mymolnumber)
        {
            mymol->addAtom(na);



        }else if(residuename.compare(moleculenameold)!=0)
             {

                mymolnumber = molnumber;
                if(known(mlist,*mymol)==false)
                {
                   mlist.push_back(*mymol);
                }

                moleculenameold = moleculenamenew;
                moleculenamenew = residuename;

                delete(mymol);
                mymol = new Molecule(residuename, molnumber, na);

        }


    }
            }

}

    delete(mymol);
  return true;
}

void Pdbreader::getWorkingset(std::vector<Atom> &atoms,std::vector<Molecule> &tlist,const QHash<QString, double> &vdwradii)
{
   //std::vector<Molecule> mlist;
   getResidues(atoms,tlist,vdwradii);


}

bool Pdbreader::known(std::vector<Molecule> &list,Molecule &m)
{
    for (unsigned int i = 0 ; i< list.size();i++)
    {
        if(list[i].getMolname().compare(m.getMolname())==0)
            return true;
    }
    return false;

}


void Pdbreader::getIndexedProtein(QString protein, QList<int> numbers , QHash<int, Atom> &atomlist, const QHash<QString, double> &vdwradii)
{

    QFile file(path);
    int atomnumber = 0;

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd())
    {
     QString line = in.readLine();
     if(line.startsWith("ATOM"))
    {
       atomnumber +=1;

     //  int atomnumber = line.mid(6,5).trimmed().toInt();

        if(numbers.contains(atomnumber))
        {
            QString rname=protein;
            QString atomname=line.mid(12,4).trimmed();
            int molnumber = line.mid(22,4).trimmed().toInt();
            double xwert= line.mid(30,8).trimmed().toDouble();
            double ywert = line.mid(38,8).trimmed().toDouble();
            double zwert = line.mid(46,8).trimmed().toDouble();
          //  int atomnumber = line.mid(6,5).trimmed().toInt();
            double vdwr = 1.5;
            QString astart = atomname.left(1).toUpper();
            if(vdwradii.find(astart) != vdwradii.end())
               vdwr = vdwradii.find(astart).value();


            Atom na;// = new Atom();
            na.setVdw(vdwr);
            na.setProteinName(protein);
            na.setProt(true);
            na.setName(atomname);
            na.setX(xwert);
            na.setY(ywert);
            na.setZ(zwert);
            na.setNumber(atomnumber);
            na.setResname(rname);
            na.setResNumber(molnumber);// = molnumber;
            na.setTime(0.0);//time = 0.0;
            na.setThick(100.0);//thick = 100.0;
            //na.id = id;
            atomlist.insert(atomnumber,na);



        }


    }

}



}
















void Pdbreader::getProtein(QStringList proteins,std::vector<Molecule> &tlist, const QHash<QString, double> &vdwradii)
{
    mymolnumber = -1;
    mymol = new Molecule();
    int count = 0;
    int atomnumber = 0;
   // std::string line = "x";
    QFile file(path);
   //( std::ifstream datei(path.c_str());

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd())
    {
     QString line = in.readLine();
     if(line.startsWith("ATOM"))
    {
        atomnumber +=1;
        QString rname=line.mid(17,3).trimmed();


        if(proteins.contains(rname))
        {
            QString atomname=line.mid(12,4).trimmed();
            int molnumber = line.mid(22,4).trimmed().toInt();
            double xwert= line.mid(30,8).trimmed().toDouble();
            double ywert = line.mid(38,8).trimmed().toDouble();
            double zwert = line.mid(46,8).trimmed().toDouble();

          //  int atomnumber = line.mid(6,5).trimmed().toInt();
            QString astart = atomname.left(1).toUpper();

                double vdwr = 1.5;

            if(vdwradii.find(astart) != vdwradii.end())
               vdwr = vdwradii.find(astart).value();

            Atom na;// = new Atom();
            na.setVdw(vdwr);
            na.setProt(true);
            na.setName(atomname);
            na.setX(xwert);
            na.setY(ywert);
            na.setZ(zwert);
            na.setNumber(atomnumber);
            na.setResname(rname);
            na.setResNumber(molnumber);// = molnumber;
            na.setTime(0.0);//time = 0.0;
            na.setThick(100.0);//thick = 100.0;

                if(molnumber == mymolnumber)
                {
                    mymol->addAtom(na);

                }else
                {
                    if(count != 0)
                    {
                         count++;
                         tlist.push_back(*mymol);
                         delete(mymol);
                         mymol = new Molecule(rname, molnumber, na);
                         mymolnumber = molnumber;
                         //tlist.push_back(mymol);
                    }else
                    {
                        count++;
                        delete(mymol);
                         mymol = new Molecule(rname, molnumber, na);
                         mymolnumber = molnumber;
                    }

                }


        }


    }

}

    tlist.push_back(*mymol);
    delete(mymol);

}



void Pdbreader::getResidues(std::vector<Atom> &atoms,std::vector<Molecule> &tlist, const QHash<QString, double> &vdwradii )
{
    mymolnumber = -1;
    mymol = new Molecule();
    int count = 0;
    int atomnumber = 0;
   // std::string line = "x";
    QFile file(path);
   //( std::ifstream datei(path.c_str());

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if(line.startsWith("ATOM"))
       {
        atomnumber +=1;
        QString atomname=line.mid(12,4).trimmed();

       // int index = atomname.find_last_not_of(" \t\n");
        //atomname = atomname.erase(index+1);
         QString residuename=line.mid(17,3).trimmed();


        if(inreslist(atoms,residuename))
        {

             double vdwr;
            int molnumber = line.mid(22,4).trimmed().toInt();
            double xwert= line.mid(30,8).trimmed().toDouble();
            double ywert = line.mid(38,8).trimmed().toDouble();
            double zwert = line.mid(46,8).trimmed().toDouble();
           // int atomnumber = line.mid(6,5).trimmed().toInt();
            QString astart = atomname.left(1).toUpper();
            if(vdwradii.find(astart) != vdwradii.end())
               vdwr = vdwradii.find(astart).value();
            else
                vdwr = 1.5;


            Atom na;// = new Atom();
            na.setName(atomname);
            na.setVdw(vdwr);
            na.setX(xwert);
            na.setY(ywert);
            na.setZ(zwert);
            na.setNumber(atomnumber);
            na.setResname(residuename);
            na.setResNumber(molnumber);// = molnumber;
            na.setTime(0.0);//time = 0.0;
            na.setThick(100.0);//thick = 100.0;

                if(molnumber == mymolnumber)
                {
                    mymol->addAtom(na);

                }else
                {
                    if(count != 0)
                    {
                         count++;
                         tlist.push_back(*mymol);
                         delete(mymol);
                         mymol = new Molecule(residuename, molnumber, na);
                         mymolnumber = molnumber;
                         //tlist.push_back(mymol);
                    }else
                    {
                        count++;
                        delete(mymol);
                         mymol = new Molecule(residuename, molnumber, na);
                         mymolnumber = molnumber;
                    }

                }


        }


    }

}

    tlist.push_back(*mymol);
    delete(mymol);

}


bool Pdbreader::inreslist(std::vector<Atom> &atoms, QString resname)
{
    for (unsigned int i = 0 ; i < atoms.size(); i++)
    {
        QString nm(atoms[i].getResname());

        if(nm.compare(resname) == 0)
        {
            
            return true;
            break;
            
        }
          
    }
    return false;
}

bool Pdbreader::inProtlist(QHash<int, QVector<Atom> > &proteins, QString resname)
{
    QHash<int, QVector<Atom> >::iterator it;
    for (it = proteins.begin(); it != proteins.end(); ++it)
    {

    for (int i = 0 ; i <it.value().size(); i++)
    {
       QString rnm = it.value()[i].getResname();
       if(rnm.compare(resname) == 0)
        {

            return true;
            break;

        }

    }

    }
    return false;
}
