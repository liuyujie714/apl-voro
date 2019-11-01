//**************************************************************
//                  Core.h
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


#ifndef CORE_H
#define CORE_H
#include "atom.h"
#include "io/pdb/pdbreader.h"
#include "molecule.h"
#include "membran.h"
#include <QDataStream>
#include <QVector>
#include <QProgressBar>



/*!
 \brief The Core of APLVoro: The frames are stored here.

*/
class core
{
public:


/*!
 \brief Constructor

*/
    core();

    /*!
     \brief All datafields wil be cleared and/or deleted.

    */
    void clear();

    /*!
     \brief

     \param stream
     \param c
     \return QDataStream &operator
    */
    friend QDataStream &operator<<(QDataStream &stream, const core &c)
    {

        stream << c.framemembrans<<c.ALLupsideAnumbers<<c.ALLdownsideAnumbers<<c.residues["upside"]<<c.residues["downside"];
        stream << c.max_thickness["upside"] << c.min_thickness["upside"] << c.max_area["upside"] << c.min_area["upside"]
                << c.max_thickness["downside"] << c.min_thickness["downside"] << c.max_area["downside"] << c.min_area["downside"];
        return stream;
    }

    /*!
     \brief

     \param stream
     \param c
     \return QDataStream &operator >>
    */
    friend QDataStream &operator>>(QDataStream &stream,core &c)
    {
        stream  >> c.framemembrans>>c.ALLupsideAnumbers>>c.ALLdownsideAnumbers>>c.residues["upside"]>>c.residues["downside"];
        stream >> c.max_thickness["upside"] >> c.min_thickness["upside"] >> c.max_area["upside"] >> c.min_area["upside"]
                >> c.max_thickness["downside"] >> c.min_thickness["downside"] >> c.max_area["downside"] >> c.min_area["downside"];

        return stream;
    }


    int offset;  /*!< The pbc offset used for the calculation of the  Delaunay triangulation */
    Pdbreader *reader; /*!< The PDB Reading class */
    int vdwcheck;  /*!< Indicator if van der Waals radii are used */
    double uprighttpm, downrighttpm;   /*!< Absolute values if not vdwcheck */
    QHash<int,Membran> framemembrans;   /*!< Absolute values if not vdwcheck */
    QHash<int,QList<int> > selectionIndex;
    std::vector<Molecule> mlist;   /*!< TODO */
    QList<int> ALLupsideAnumbers;   /*!< TODO */
    QList<int> ALLdownsideAnumbers;   /*!< TODO */
    QStringList Upresidues;   /*!< TODO */
    QStringList Downresidues;   /*!< TODO */

    QHash<QString, QStringList> residues;

    QStringList UpLipids;   /*!< TODO */
    QStringList DownLipids;   /*!< TODO */

    QHash<QString, QStringList> lipids;

    QStringList peptidenames;   /*!< TODO */
    QHash<QString,QList<int> > peptides;   /*!< TODO */
    QHash<QString, QHash<int, Atom> >protein;   /*!< TODO */
    QHash<QString, double> vdwradii;   /*!< TODO */
    int firstFrame, stride, lastFrame;
    /*!
     \brief Depecated

    */
    void precalculate3dplots();
    void setPreselection();

    const char *pathline;   /*!< TODO */
    char* trrpath;   /*!< TODO */
    int thickmode;   /*!< TODO */
    QHash<QString, double> max_thickness,
                           min_thickness,
                           max_area,
                           min_area; /*!< TODO */
    std::string gracepath;   /*!< TODO */

    /*!
     \brief

    */
    void getAtoms();

    /*!
     \brief

     \param residuename
     \return bool
    */
    bool known(QString residuename);

    /*!
     \brief

     \param atomnames
     \param maxX
     \param maxY
     \param maxZ
    */
    void makeWorkingSet(std::vector<Atom> *atomnames,
                        double maxX,
                        double maxY,
                        double maxZ);

    /*!
     \brief

     \param atoms
     \param molecules
     \param mem
    */
    void fillLayers(std::vector<Atom> &atoms,std::vector<Molecule> &molecules, Membran &mem);

    /*!
     \brief

     \param atomnames
     \param _maxX
     \param _maxY
     \param _maxZ
    */
    void makeWorkingSetTrr(std::vector<Atom> *atomnames, double _maxX, double _maxY, double _maxZ);

    /*!
     \brief

     \return bool
    */
    bool getcontent( );

    /*!
     \brief

    */
    void setGlobals();
    void set_leaflet_globals(QString leaflet_name);

    /*!
     \brief

     \param fullpath
    */
    void setPath(QString fullpath);

    /*!
     \brief

     \param Path
    */
    void setPathTrr(QString Path);

    void setTrrLoadParameters(int firstFrame,
                              int stride,
                              int lastFrame);

    unsigned int* get_sync_frames();
    void set_sync_frames(unsigned int frame1,
                         unsigned int frame2);

    QStringList get_leaflet_names();

private:
    unsigned int sync_frames[2];
    QStringList leaflet_names;
};

#endif
