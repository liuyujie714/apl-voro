/*
 *  Pdbreader.h
 *  testsets
 *
 *  Created by Merlin on 19.08.11.
 *  Copyright 2011 __MyCompanyName__. All rights reserved.
 *
 */


#ifndef Pdbreader_h
#define Pdbreader_h 1
#include <string>
#include "coredata/atom.h"
#include <vector>
#include "coredata/membran.h"
#include "coredata/molecule.h"
#include <iostream>
#include <fstream>
#include <QFile>
#include <QString>
#include <QStringList>
#include <QTextStream>

using namespace std;

struct molecule_atoms
{
    QString molecule_name;
    QStringList atom_names;
};


class Pdbreader{

public:
    int mymolnumber;
    Molecule *mymol;
    QString moleculenamenew, moleculenameold;

    Pdbreader();
    Pdbreader(QString path);
    bool getBox(double &maxX, double &maxY,double &maxZ);
    void setPath(QString path);
    bool getList(vector<Molecule> &mlist, QList<int> numbers);
    void getWorkingset(vector<Atom> &sets, vector<Molecule> &mem, const QHash<QString, double> &vdwradii);
    bool known(vector<Molecule> &list,Molecule &m);
    void getResidues(vector<Atom> &atoms,
                     vector<Molecule> &tlist,
                     const QHash<QString, double> &vdwradii);
    void getProtein(QStringList proteins,
                    vector<Molecule> &tlist,
                    const QHash<QString, double> &vdwradii);
    void getIndexedProtein(QString protein,
                           QList<int> numbers,
                           QHash<int, Atom> &atomlist,
                           const QHash<QString, double> &vdwradii);
    void get_single_molecules(vector<molecule_atoms> &molecule_list);

private:
    string linestartA;  //= "ATOM"
    string linestartB;  // = "HETATOM"
    QString path;
    bool inreslist(vector<Atom> &atoms,QString resname);
    bool inProtlist(QHash<int,QVector<Atom> > &proteins,QString resname);


};
#endif
