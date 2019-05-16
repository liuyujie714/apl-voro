#ifndef XDRREADER_H
#define XDRREADER_H
#include <QtGlobal>



#include <mutex>
#include <thread>
#include <condition_variable>
#include <memory>
#include <iostream>
#include <queue>
#include <omp.h>
#include <math.h>
#include <queue>
#include <QHash>
#include <QVector3D>
#include <QFileInfo>

#include "io/xdr/xdrfile.h"
#include "io/xdr/xdrfile_trr.h"
#include "io/xdr/xdrfile_xtc.h"

#include "coredata/atom.h"
#include "coredata/molecule.h"
#include "coredata/membran.h"

#include "io/xdr/ThreadQueue.h"




struct Frame
{
    Membran mem; /**< TODO */ /*!< TODO */
    QVector<QVector3D> vec; /**< TODO */ /*!< TODO */
    int nr; /**< TODO */ /*!< TODO */
    std::vector<Molecule> molecules;
    int res;
    qreal getX(int num)
    {
        return double(vec[num-1].x());
    }
    qreal getY(int num)
    {
        return double(vec[num-1].y());
    }
    qreal getZ(int num)
    {
        return double(vec[num-1].z());
    }
};

/**
 * @brief
 *
 */
/*!
 \brief

*/
class Xdrreader
{
public:
/**
 * @brief
 *
 * @param pathline
 */
/*!
 \brief

 \param pathline
*/
    Xdrreader(char *pathline, int firstFrame, int stride, int lastFrame);

    /*!
     \brief

     \param _tlist
     \param _molecules
     \param QHash<QString
     \param QHash<int
     \param _protein
    */
    void read(QHash<int,Membran> *_tlist, std::vector<Molecule> *_molecules, QHash<QString, QHash<int, Atom> > *_protein);


    /*!
     \brief

     \param Zahl
     \param Stellen
     \return double
    */
    double Round(double Zahl, int Stellen) ;

    char *path; /*!< TODO */
    int result;  /*!< TODO */
    int natoms; /*!< TODO */
    int nframes;  /*!< TODO */
    float time; /*!< TODO */
    XDRFILE *xd; /*!< TODO */
    rvec *x; /*!< TODO */
    int step;  /*!< TODO */
    float lambda;  /*!< TODO */
    matrix box; /*!< TODO */





   // QHash<int,Membran> *tlist; /*!< TODO */
    QHash<QString,QHash< int, Atom> > *protein; /*!< TODO */
    std::vector<Molecule> *molecules; /*!< TODO */
private:

    int framenumber; /**< TODO */ /*!< TODO */
    int notified;
    int firstFrame, stride, lastFrame;
    void producer(threadsafe_queue<Frame> &queue, QString ending);
    void consumer(threadsafe_queue<Frame> &queue, QHash<int,Membran> &out);

/**
 * @brief
 *
 * @param frame
 */
/*!
 \brief

 \param frame
*/
void processdata(Frame &frame, QHash<int,Membran> &out);

/*
void preparedata(std::string ending);
*/


};
#endif // XDRREADER_H
