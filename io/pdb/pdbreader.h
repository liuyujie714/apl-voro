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
#include <QTextStream>



/**
 * @brief
 *
 */
/*!
 \brief

*/
class Pdbreader{

private:
        std::string linestartA;//= "ATOM"; /**< TODO */ /*!< TODO */
        std::string linestartB;// = "HETATOM"; /**< TODO */ /*!< TODO */
        QString path; /**< TODO */ /*!< TODO */
        /**
         * @brief
         *
         * @param atoms
         * @param resname
         * @return bool
         */
        /*!
         \brief

         \param atoms
         \param resname
         \return bool
        */
        bool inreslist(std::vector<Atom> &atoms,QString resname);
        /**
         * @brief
         *
         * @param QHash<int
         * @param proteins
         * @param resname
         * @return bool
         */
        /*!
         \brief

         \param QHash<int
         \param proteins
         \param resname
         \return bool
        */
        bool inProtlist(QHash<int,QVector<Atom> > &proteins,QString resname);




public:

       // std::vector<Molecule> mols;
       // std::vector<std::string> names;
        int mymolnumber; /**< TODO */ /*!< TODO */
        Molecule *mymol; /**< TODO */ /*!< TODO */
        QString moleculenamenew, moleculenameold; /**< TODO */ /*!< TODO */

/**
 * @brief
 *
 */
/*!
 \brief

*/
        Pdbreader();
/**
 * @brief
 *
 * @param path
 */
/*!
 \brief

 \param path
*/
        Pdbreader(QString path);
        /**
         * @brief
         *
         * @param maxX
         * @param maxY
         * @param maxZ
         * @return bool
         */
        /*!
         \brief

         \param maxX
         \param maxY
         \param maxZ
         \return bool
        */
        bool getBox(double &maxX, double &maxY,double &maxZ);
        /**
         * @brief
         *
         * @param path
         */
        /*!
         \brief

         \param path
        */
        void setPath(QString path);
        /**
         * @brief
         *
         * @param mlist
         * @param numbers
         * @return bool
         */
        /*!
         \brief

         \param mlist
         \param numbers
         \return bool
        */
        bool getList(std::vector<Molecule> &mlist, QList<int> numbers);
        /**
         * @brief
         *
         * @param sets
         * @param mem
         * @param QHash<QString
         * @param vdwradii
         */
        /*!
         \brief

         \param sets
         \param mem
         \param QHash<QString
         \param vdwradii
        */
        void getWorkingset(std::vector<Atom> &sets, std::vector<Molecule> &mem, const QHash<QString, double> &vdwradii);
        /**
         * @brief
         *
         * @param list
         * @param m
         * @return bool
         */
        /*!
         \brief

         \param list
         \param m
         \return bool
        */
        bool known(std::vector<Molecule> &list,Molecule &m);
        /**
         * @brief
         *
         * @param atoms
         * @param tlist
         * @param QHash<QString
         * @param vdwradii
         */
        /*!
         \brief

         \param atoms
         \param tlist
         \param QHash<QString
         \param vdwradii
        */
        void getResidues(std::vector<Atom> &atoms, std::vector<Molecule> &tlist, const QHash<QString, double> &vdwradii);
        /**
         * @brief
         *
         * @param proteins
         * @param tlist
         * @param QHash<QString
         * @param vdwradii
         */
        /*!
         \brief

         \param proteins
         \param tlist
         \param QHash<QString
         \param vdwradii
        */
        void getProtein(QStringList proteins, std::vector<Molecule> &tlist, const QHash<QString, double> &vdwradii);
        /**
         * @brief
         *
         * @param protein
         * @param numbers
         * @param QHash<int
         * @param atomlist
         * @param id
         * @param QHash<QString
         * @param vdwradii
         */
        /*!
         \brief

         \param protein
         \param numbers
         \param QHash<int
         \param atomlist
         \param id
         \param QHash<QString
         \param vdwradii
        */
        void getIndexedProtein(QString protein, QList<int> numbers , QHash<int,Atom> &atomlist, const QHash<QString, double> &vdwradii);



};
#endif
