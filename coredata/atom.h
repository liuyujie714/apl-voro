//**************************************************************
//                  Atom.h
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


#ifndef Atom_h
#define Atom_h 1


#include <string>

#include <QPointF>
#include <QPolygonF>
#include <QPair>
#include <iostream>
#include <QDataStream>



/*!

 \brief This structure is helper structure for queries made in the Voronoi views.

 */
struct Criterion
{

    bool isnot; /*!<  True if the criteria shoud be negated */

    bool name,area,neighb,thick,select;  /*!< Identifier which kind of criterias schould be matched */

    QString resname; /*!<  residue name (Atom.getresname()) that should be matched */

    double d_val;  /*!< Thickness or area that shoud be matched */

    int intval;  /*!< number of neighbors that should be matched */

    bool boolval;

    /*!
     \brief constructor

     */
    Criterion() : isnot(false), name(false), area(false), neighb(false), thick(false),select(false)
            {
            }
};
/*!
 \brief  This structure is helper structure for queries made in the Voronoi views.

 */
struct Critall
{

   bool and_or;  /*!< True if all criteria in the list schould be matched. False if only one needs to be matched. */
   QList<Criterion> critlist; /*!< TODO */
};

/*!

 \brief This structure is helper structure for generating periodic images of atoms.

 */
struct PBCA
{

    class QPointF p; /*!< The x/y position of an atom */

    class Atom *a; /*!< pointer to an atom the periodic image was created for */


    int number; /*!< atomnumber of the atom. */

    bool virtu; /*!< True if the position p is a periodic image */


};

/*!
 *
  \brief This class stores all information available for an atom.
 */
class Atom
{

public:
    /*!
      \brief contructor
     */
    Atom();
    /*!
      \brief contructor
      \param a X Value
      \param b Y Value
     */

  Atom(const double &a,const double &b);


/*!
 \brief contructor

      \param a X Value
      \param b Y Value
*/
    Atom(const float &a,const float &b);

     /*!
      \brief destructor

     */
     ~Atom();


    /*!
     \brief   operator used to store atom in a binary file.
     \param stream
     \param c
     \return QDataStream &operator
    */
    friend QDataStream &operator<<(QDataStream &stream, const Atom &c)
    {
        stream <<c.id;
        stream << c.area;
        stream << c.name;
        stream<< c.resname;
        stream << c.x;
        stream << c.y;
        stream << c.z;
        stream << c.thick;
        stream << c.atomnumber;
        stream << c.molnumber;
        stream << c.time;
        stream << c.side;
        //stream << c.neighbours;
        stream << c.poly;
        return stream;
    }

    /*!
      \brief operator used to read atom from a binary file.
      \param stream
      \param c
      \return QDataStream &operator
     */

    friend QDataStream &operator>>(QDataStream &stream, Atom &c)
    {   stream >> c.id;
        stream >> c.area;
        stream >> c.name;
        stream >> c.resname;
        stream >> c.x;
        stream >> c.y;
        stream >> c.z;
        stream >> c.thick;
        stream >> c.atomnumber;
        stream >> c.molnumber;
        stream >> c.time;
        stream >> c.side;
        stream >> c.poly;
        return stream;
    }


    /*!
     \brief get x value (Coordinate) of the atom.

     \return double
    */
    double getX() const;


    /*!
     \brief set x value (Coordinate) of the atom.

     \param a
    */
    void setX(const double &a);


     /*!
      \brief get y value (Coordinate) of the atom.

      \return double
     */
     double getY() const;


    /*!
     \brief set y value (Coordinate) of the atom.

     \param a
    */
    void setY(const double &a);


     /*!
      \brief get z value (Coordinate) of the atom.

      \return double
     */
     double getZ() const;


    /*!
     \brief set z value (Coordinate) of the atom.

     \param a
    */
    void setZ(const double &a);


     /*!
      \brief get the time (ps) of the atom.

      \return double
     */
     double getTime() const;


    /*!
     \brief set the time (ps) of the atom.

     \param t
    */
    void setTime(const double &t);


    /*!
     \brief get the area value (nm^2) of the atom.

     \return double
    */
    double getArea() const;


    /*!
     \brief set the area value (nm^2) of the atom.

     \param t
    */
    void setArea(const double &t);


     /*!
      \brief get the van der Waals radius (nm) of the atom.

      \return double
     */
     double getVdw() const;

     /*!
      \brief sets the van der Waals radius (nm) of the atom.

      \return double
     */
    void setVdw(const double &t);


     /*!
      \brief get the local thickness (nm) of the atom.

      \return double
     */
     double getThick() const;


    /*!
     \brief sets the local thickness (nm) of the atom.

     \param t
    */
    void setThick(const double &t);


    /*!
     \brief get the residue name of the atom.

     \return const QString
    */
    const QString &getResname() const;


   /*!
    \brief sets the residue name of the atom.

    \param _resname
   */
   void setResname(const QString &_resname);


   /*!
    \brief get the number of the atom.

    \return int
   */
   int getNumber() const;


    /*!
     \brief set the number of the atom.

     \param a
    */
    void setNumber(const int &a);



  /*!
   \brief get the side of the lipid the atom belongs to.

   \return int
  */
  int getSide() const;


   /*!
    \brief set the side of the lipid the atom belongs to.

    \param a
   */
   void setSide(const int &a);


   /*!
    \brief get the residue number of the atom.

    \return int
   */
   int getResNumber() const;


    /*!
     \brief set the residue number of the atom.

     \param a
    */
    void setResNumber(const int &a);


    /*!
     \brief get the name of the atom.

     \return const QString
    */
    const QString &getName()const;


     /*!
      \brief set the name of the atom.

      \param _name
     */
     void setName(const QString &_name);


     /*!
      \brief get the protein's name the atom belongs to.

      \return const QString
     */
     const QString &getProteinName()const;


      /*!
       \brief set the protein's name the atom belongs to.

       \param _name
      */
      void setProteinName(const QString &_name);



      /*!
       \brief Is this Atom part of a protein? default no

       \return const bool
      */
      const bool &isProt()const;


       /*!
        \brief If this atom is part of a protein setProt(true) must be called.

        \param _protein
       */
       void setProt(const bool &_protein);



       /*!
        \brief the Voronoi Cell for this Atom

        \return const QVector<QPointF>
       */
       const  QVector<QPointF> &getVcell()const;


        /*!
         \brief Set the Voronoi Cell for this Atom

         \param _cell
        */
        void setVcell(const QVector< QPointF > &_cell);


      /*!
       \brief The Number of neighbors for this atom. The number of Edges of the Voronoi Cell

       \return int
      */
      int getNeighbors() const;


       /*!
        \brief  For Convenience

        \param qpoly
       */
       void makeQpolygon(QPolygonF &qpoly);


      /*!
       \brief  This will add the points p1, p2 to the Polygon. No check for correctnes. Just add.

       \param p1
       \param p2
      */
      void addPoints(const QPointF p1, const QPointF p2);



      /*!
       \brief used for debugging

      */
      void printAtom();


      /*!
       \brief  Will return true if this atom matches the given criterion

       \param crit
       \return bool
      */
      bool matchCriterion(const Criterion crit);

      /*!
       \brief  Will return true if this atom matches ALL the given criteria.

       \param critlist
       \return bool
      */
      bool matchCriterion_list_all(const QList<Criterion> critlist);

      /*!
       \brief Will return true if this atom matches ONE of the given criteria.

       \param critlist
       \return bool
      */
      bool matchCriterion_list_single(const QList<Criterion> critlist);

      bool preselect;
      void setpreselect(bool a);

private:
    double vdw; /*!< Van der Waals radius of this atom */
    double area;  /*!< the calculated area of this Atom */
    QString name;  /*!< Name  (C, P, N, ....)  */
    QString resname;  /*!< Name of the molecule this Atom belongs to */
    QString proteinName; /*!< The name of the protein this atom belpongs to. (If the Atom is part of a protein) */
    float x;  /*!< X Position */
    float y;  /*!< Y Position */
    float z;  /*!< Z Poition */
    int atomnumber;  /*!< The number of this atom as it appears in the PDB file */
    int molnumber; /*!< The moleculen number of this atom as it appears in the PDB file */
    float time; /*!< The timestamp for this atom as appeared in the trajectory */
    double thick;  /*!< The calculated thickness */
    int side; /*!< 0 = bottom, 1 = top */
    QVector< QPointF > poly; /*!< the Polygon/Voronoi cell created for this atom */
    int id;  /*!< TODO */
    bool prot; /*!< TODO */


    /*!
     \brief

     \param a
    */
    void toQpoint(QPointF &a);


    /*!
     \brief

    */
    void constructthepolygon();

    /*!
     \brief

    */
    void polyArea();

    /*!
     \brief

     \param a
     \return double
    */
    double distance(Atom &a);





};
#endif
