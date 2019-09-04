//**************************************************************
//                  membrane.h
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

#ifndef MEMBRAN_H
#define MEMBRAN_H
#include "atom.h"
#include "molecule.h"
#include "layer.h"
#include <QDataStream>




/*!
 \brief

*/
class Membran
{
public:

/*!
 \brief

*/
    Membran();

    /*!
     \brief

     \param stream
     \param c
     \return QDataStream &operator
    */
    friend QDataStream &operator<<(QDataStream &stream, const Membran &c)
    {

        stream << *(c.upside) << *(c.downside)<<c.maxX<<c.maxY<<c.maxZ;
        return stream;
    }

    /*!
     \brief

     \param stream
     \param c
     \return QDataStream &operator >>
    */
    friend QDataStream &operator>>(QDataStream &stream,Membran &c)
    {


        stream >> *(c.upside) >> *(c.downside)>>c.maxX>>c.maxY>>c.maxZ;

        return stream;

    }

    /*!
     \brief

     \param alist
     \param a
    */
    void addSites(std::vector<Atom> alist, int &a);

    /*!
     \brief

     \param a
     \param mode
     \param vdwcheck
     \param upright
     \param downright
    */
    void makeVoronoi(int &a,int mode, bool vdwcheck, double upright, double downright);


    /*!
     \brief

     \param mode
    */
    void calcThickness(int mode, Layer *upside, Layer *downside);

    /*!
     \brief

     \param a
     \param b
     \return int
    */
//    int compare_doub(const void* a, const void* b);

    /*!
     \brief

     \param a
     \param b
     \return double
    */
    double BinPolygonsOfA(Atom *a, Atom *b);

    /*!
     \brief

    */
    void calculate3dplots();

    /*!
     \brief

     \return Layer
    */
    Layer& getUP();


    /*!
     \brief

     \return Layer
    */
    Layer& getDOWN();


    Layer *upside ; /*!< TODO */
    Layer *downside; /*!< TODO */
    QHash<QString, Layer*> leaflets;
    QHash<QString, QHash<int, Atom> >protein;  /*!< TODO */
    double maxX,maxY,maxZ; /*!< TODO */
    int framenr;  /*!< TODO */
    double time;  /*!< TODO */


};
#endif
