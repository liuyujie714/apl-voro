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
#include <QDataStream>
#include <QVector>
#include <QProgressBar>
#include <QFile>
#include "atom.h"
#include "io/pdb/pdbreader.h"
#include "io/ndx/index_parser.hpp"
#include "molecule.h"
#include "membran.h"
#include "data/setup_parameters.hpp"


/*!
 \brief The Core of APLVoro: The frames are stored here.

*/
class core
{
public:
    core(setup_parameters setup_params);
    ~core();

    friend QDataStream &operator<<(QDataStream &stream, const core &c)
    {
        stream << c.framemembrans<<c.ALLupsideAnumbers<<c.ALLdownsideAnumbers<<c.residues["upside"]<<c.residues["downside"];
        stream << c.max_thickness["upside"] << c.min_thickness["upside"] << c.max_area["upside"] << c.min_area["upside"]
                << c.max_thickness["downside"] << c.min_thickness["downside"] << c.max_area["downside"] << c.min_area["downside"];
        return stream;
    }

    friend QDataStream &operator>>(QDataStream &stream,core &c)
    {
        stream  >> c.framemembrans>>c.ALLupsideAnumbers>>c.ALLdownsideAnumbers>>c.residues["upside"]>>c.residues["downside"];
        stream >> c.max_thickness["upside"] >> c.min_thickness["upside"] >> c.max_area["upside"] >> c.min_area["upside"]
                >> c.max_thickness["downside"] >> c.min_thickness["downside"] >> c.max_area["downside"] >> c.min_area["downside"];

        return stream;
    }

    QString name() const {return setup_params_.name;}
    setup_parameters setup_params() const {return setup_params_;}


    Pdbreader *reader;
    int vdwcheck;  /*!< Indicator if van der Waals radii are used */
    double uprighttpm, downrighttpm;   /*!< Absolute values if not vdwcheck */
    QHash<int, Membran> framemembrans;   /*!< Absolute values if not vdwcheck */
    QHash<int, QList<int> > selectionIndex;
    std::vector<Molecule> mlist;
    QList<int> ALLupsideAnumbers;
    QList<int> ALLdownsideAnumbers;
    QStringList Upresidues;
    QStringList Downresidues;
    QHash<QString, QStringList> residues;
    QStringList UpLipids;
    QStringList DownLipids;
    QHash<QString, QStringList> lipids;
    QStringList peptidenames;
    QHash<QString,QList<int> > peptides;
    QHash<QString, QHash<int, Atom> >protein;
    QHash<QString, double> vdwradii;
    int firstFrame, stride, lastFrame;
    /*!
     \brief Depecated

    */
    void setPreselection();

    const char *pathline;
    char* trrpath;
    int thickmode;
    QHash<QString, double> max_thickness,
                           min_thickness,
                           max_area,
                           min_area;
    std::string gracepath;

    void getAtoms();
//    void makeWorkingSet(std::vector<Atom> *atomnames,
//                        double maxX,
//                        double maxY,
//                        double maxZ);
    void fillLayers(std::vector<Atom> &atoms, std::vector<Molecule> &molecules, Membran &mem);
    void makeWorkingSetTrr(std::vector<Atom> *atomnames,
                           double _maxX,
                           double _maxY,
                           double _maxZ);
    bool getcontent( );
    void setGlobals();
    void set_leaflet_globals(QString leaflet_name);


    int offset;  /*!< The pbc offset used for the calculation of the  Delaunay triangulation */

    void setPathTrr(QString Path);
    unsigned int* get_sync_frames();
    void set_sync_frame_1(unsigned int sync_frame);
    void set_sync_frame_2(unsigned int sync_frame);
    QStringList get_leaflet_names();

    static void make_working_set_2(setup_parameters setup_params);

private:
    setup_parameters setup_params_;
    unsigned int sync_frames[2];
    QStringList leaflet_names;
};

#endif
