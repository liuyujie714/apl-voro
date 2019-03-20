//**************************************************************
//                  Molecule.h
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

#include "atom.h"
#include <vector>
#include <string>
#include <QHash>
#ifndef Molecule_h
#define Molecule_h 1

/*!
 \brief

*/
class Molecule{

private:
        //const char *molname;

        //int *number;

public:
    QHash<int,Atom> list; /*!< TODO */
    QString molname;  /*!< TODO */
    QVector<int>included;  /*!< TODO */
    int number;  /*!< TODO */
    int sideindex; /*!< TODO */

/*!
 \brief

*/
    Molecule();

/*!
 \brief

 \param _name
 \param num
 \param x
*/
    Molecule(QString _name,int num,Atom x);

/*!
 \brief

 \param name
 \param atomlist
 \param a
*/
    Molecule(std::string name, std::vector<Atom> atomlist,int a);

   /*!
    \brief

   */
   virtual ~Molecule();


    /*!
     \brief

     \param x
    */
    virtual void addAtom(Atom x);

    /*!
     \brief

     \param name
    */
    void setName(QString name);

    /*!
     \brief

     \return QString
    */
    QString getName();

    /*!
     \brief

     \return int
    */
    virtual int getSize();

    /*!
     \brief

     \return QString
    */
    virtual QString getMolname();

    /*!
     \brief

     \return int
    */
    virtual int getMolnumber();

    /*!
     \brief

     \param n
     \return Atom
    */
    virtual Atom& getAtom(int n);

    /*!
     \brief

     \return Atom
    */
    virtual Atom& getFirst();

    /*!
     \brief

     \return Atom
    */
    virtual Atom& getLast();

     /*!
      \brief

      \return int
     */
     int detectSide();
   };
#endif
