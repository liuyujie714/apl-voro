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

#include "io/pdb/pdbreader.h"


Pdbreader::Pdbreader()
{
    mymolnumber = -1;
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


void Pdbreader::parse(setup_parameters s,
                      std::vector<AtomMeta> *atom_meta,
                      SimulationFrame *first_frame)
{
    // Extract the lipid names.
    QStringList lipids;
    for (int i = 0; i < s.key_atoms.length(); i++)
        lipids.append(s.key_atoms[i].split(" ", QString::SkipEmptyParts)[0]);

    QList<int> ndx_list;
    index_parser::index_list(s.index, s.protein_names, &ndx_list);

    std::vector<QVector3D> atom_coordinates;
    QFile pdb_file(s.pdb);
    QTextStream pdb_stram(&pdb_file);
    int current_id = 0;
    while (!pdb_stram.atEnd())
    {
        QString line = pdb_stram.readLine();
        if (line.startsWith("ATOM") || line.startsWith("HETATOM"))
        {
            QString residue_name = line.mid(17, 3).trimmed();
            if (lipids.contains(residue_name) || ndx_list.contains(current_id))
            {
                QVector3D atom_coordinate(line.mid(30, 8).trimmed().toFloat(),
                                          line.mid(38, 8).trimmed().toFloat(),
                                          line.mid(46, 8).trimmed().toFloat());
                atom_coordinates.push_back(atom_coordinate);
                AtomMeta a;
                a.name = line.mid(12, 4).trimmed();
                a.residue_name = residue_name;
                a.atom_number = current_id;
                a.molecule_number = line.mid(22, 4).trimmed().toInt();

                QString element = line.mid(76, 2).trimmed();
                if (element == "H")
                    a.vdw_radius = 1.1f;
                else if (element == "B")
                    a.vdw_radius = 1.92f;
                else if (element == "C")
                    a.vdw_radius = 1.7f;
                else if (element == "M")
                    a.vdw_radius = 1.55f;
                else if (element == "O")
                    a.vdw_radius = 1.52f;
                else if (element == "F")
                    a.vdw_radius = 1.47f;
                else if (element == "S")
                    a.vdw_radius = 1.8f;
                else if (element == "P")
                    a.vdw_radius = 1.8f;
                else if (element == "I")
                    a.vdw_radius = 1.98f;
                else if (element == "Na")
                    a.vdw_radius = 2.27f;
                else if (element == "Ca")
                    a.vdw_radius = 2.31f;
                else
                    a.vdw_radius = 1.7f;
                atom_meta->push_back(a);


            }
            current_id++;
        }
    }
    first_frame->atom_coordinates = atom_coordinates;
}


bool Pdbreader::getBox(double &maxX, double &maxY, double &maxZ)
{
    std::string line = "x";
    QFile file(path);

    char maxXchars[9];
    char maxYchars[9];
    char maxZchars[9];
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString newline = in.readLine();
        std::string line = newline.toStdString();
        if (line.find("CRYST1") !=std::string::npos)
        {
            size_t length;
            length= line.copy(maxXchars,8,8);
            maxXchars[length]='\0';
            maxX = atof(maxXchars)/10.0;
            length= line.copy(maxYchars,8,17);
            maxYchars[length]='\0';
            maxY = atof(maxYchars)/10.0;
            length= line.copy(maxZchars,8,26);
            maxZchars[length]='\0';
            maxZ = atof(maxZchars)/10.0;
            break;
        }
    }
    return true;
}


void Pdbreader::setPath(QString pathline)
{
    path= pathline;
}


void Pdbreader::get_single_molecules(vector<molecule_atoms> &molecule_list)
{
    /* Create a list of all unique molecules. Each element contains
     * the molecule name and a list of all atom names. This data is
     * used to set up the lipid selection page of the setup wizard.
     */
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    QStringList seen_molecules;
    QString line = in.readLine();
    bool line_read = true;
    while (!in.atEnd())
    {
        if(line.startsWith("ATOM") || line.startsWith("HETATM"))
        {
            QString molecule_name = line.mid(17, 3).trimmed();
            if (!seen_molecules.contains(molecule_name))
            {
                seen_molecules.append(molecule_name);
                QString residue_number = line.mid(22, 4).trimmed();
                molecule_atoms molecule_atms;
                molecule_atms.molecule_name = molecule_name;
                while (line.mid(22, 4).trimmed() == residue_number &&
                       !in.atEnd())
                {
                    line_read = false;
                    molecule_atms.atom_names.append(line.mid(12, 4).trimmed());
                    line = in.readLine();
                }
                molecule_list.push_back(molecule_atms);
            }
        }
        if (line_read)
            line = in.readLine();
        line_read = true;
    }
}


bool Pdbreader::getList(std::vector<Molecule> &mlist,
                        QList<int> numbers)
{
    mymol = new Molecule();
    moleculenameold ="old";
    int atomnumber = 0;

    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine();
        if(line.startsWith("ATOM"))
        {
            atomnumber +=1;
            if(!numbers.contains(atomnumber))
            {
                QString atomname=line.mid(12,4).trimmed();
                QString residuename=line.mid(17,3).trimmed();

                int molnumber = line.mid(22,4).trimmed().toInt();
                double xwert= line.mid(30,8).trimmed().toDouble();
                double ywert = line.mid(38,8).trimmed().toDouble();
                double zwert = line.mid(46,8).trimmed().toDouble();

                Atom na;
                na.setName(atomname);
                na.setX(xwert);
                na.setY(ywert);
                na.setZ(zwert);
                na.setNumber(atomnumber);
                na.setResNumber(molnumber);// = molnumber;
                na.setResname(residuename);
                if(molnumber == mymolnumber)
                    mymol->addAtom(na);
                else if(residuename.compare(moleculenameold)!=0)
                {
                    mymolnumber = molnumber;
                    if(known(mlist,*mymol)==false)
                        mlist.push_back(*mymol);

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


void Pdbreader::getWorkingset(std::vector<Atom> &atoms,
                              std::vector<Molecule> &tlist,
                              const QHash<QString, double> &vdwradii)
{
   getResidues(atoms, tlist, vdwradii);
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
            if(numbers.contains(atomnumber))
            {
                QString rname=protein;
                QString atomname=line.mid(12,4).trimmed();
                int molnumber = line.mid(22,4).trimmed().toInt();
                double xwert= line.mid(30,8).trimmed().toDouble();
                double ywert = line.mid(38,8).trimmed().toDouble();
                double zwert = line.mid(46,8).trimmed().toDouble();
                double vdwr = 1.5;
                QString astart = atomname.left(1).toUpper();
                if(vdwradii.find(astart) != vdwradii.end())
                   vdwr = vdwradii.find(astart).value();

                Atom na;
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


void Pdbreader::getProtein(QStringList proteins,
                           std::vector<Molecule> &tlist,
                           const QHash<QString, double> &vdwradii)
{
    mymolnumber = -1;
    mymol = new Molecule();
    int count = 0;
    int atomnumber = 0;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine();
        if(line.startsWith("ATOM"))
        {
            atomnumber++;
            QString rname = line.mid(17,3).trimmed();
            if(proteins.contains(rname))
            {
                QString atomname=line.mid(12,4).trimmed();
                int molnumber = line.mid(22,4).trimmed().toInt();
                double xwert= line.mid(30,8).trimmed().toDouble();
                double ywert = line.mid(38,8).trimmed().toDouble();
                double zwert = line.mid(46,8).trimmed().toDouble();

                QString astart = atomname.left(1).toUpper();
                double vdwr = 1.5;

                if(vdwradii.find(astart) != vdwradii.end())
                    vdwr = vdwradii.find(astart).value();

                Atom na;
                na.setVdw(vdwr);
                na.setProt(true);
                na.setName(atomname);
                na.setX(xwert);
                na.setY(ywert);
                na.setZ(zwert);
                na.setNumber(atomnumber);
                na.setResname(rname);
                na.setResNumber(molnumber);
                na.setTime(0.0);
                na.setThick(100.0);

                if(molnumber == mymolnumber)
                    mymol->addAtom(na);
                else
                {
                    if(count != 0)
                    {
                        count++;
                        tlist.push_back(*mymol);
                        delete(mymol);
                        mymol = new Molecule(rname, molnumber, na);
                        mymolnumber = molnumber;
                    }
                    else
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



void Pdbreader::getResidues(std::vector<Atom> &atoms,
                            std::vector<Molecule> &tlist,
                            const QHash<QString, double> &vdwradii )
{
    mymolnumber = -1;
    mymol = new Molecule();
    int count = 0;
    int atomnumber = 0;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine();
        if(line.startsWith("ATOM"))
        {
            atomnumber++;
            QString atomname = line.mid(12,4).trimmed();
            QString residuename = line.mid(17,3).trimmed();
            if(inreslist(atoms, residuename))
            {
                double vdwr;
                int molnumber = line.mid(22,4).trimmed().toInt();
                double xwert= line.mid(30,8).trimmed().toDouble();
                double ywert = line.mid(38,8).trimmed().toDouble();
                double zwert = line.mid(46,8).trimmed().toDouble();
                QString astart = atomname.left(1).toUpper();
                if(vdwradii.find(astart) != vdwradii.end())
                    vdwr = vdwradii.find(astart).value();
                else
                    vdwr = 1.5;


                Atom na;
                na.setName(atomname);
                na.setVdw(vdwr);
                na.setX(xwert);
                na.setY(ywert);
                na.setZ(zwert);
                na.setNumber(atomnumber);
                na.setResname(residuename);
                na.setResNumber(molnumber);
                na.setTime(0.0);
                na.setThick(100.0);

                if(molnumber == mymolnumber)
                    mymol->addAtom(na);
                else
                {
                    if(count != 0)
                    {
                        count++;
                        tlist.push_back(*mymol);
                        delete(mymol);
                        mymol = new Molecule(residuename, molnumber, na);
                        mymolnumber = molnumber;
                    }
                    else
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
            return true;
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
               return true;
        }
    }
    return false;
}
