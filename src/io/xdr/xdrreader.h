#ifndef XDRREADER_H
#define XDRREADER_H
#include <QtGlobal>

#include <mutex>
#include <thread>
#include <condition_variable>
#include <memory>
#include <iostream>
#include <vector>
//#include <omp.h>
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
#include "data/simulation.hpp"
#include "logic/leafletdetector.hpp"
#include "data/simulation.hpp"

using namespace std;

struct Frame
{
    Membran mem;
    QVector<QVector3D> vec;
    int nr;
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


class Xdrreader
{
public:
    Xdrreader(char *pathline, int firstFrame, int stride, int lastFrame);

//    static bool read(QString xdr_path, Simulation *simulation);


    void read(QHash<int,Membran> *_tlist, std::vector<Molecule> *_molecules, QHash<QString, QHash<int, Atom> > *_protein);
    int result;
    int natoms;
    int nframes;
    float time;
    XDRFILE *xd;
    rvec *x;
    int step;
    float lambda;
    matrix box;
    QHash<QString,QHash< int, Atom> > *protein;
    std::vector<Molecule> *molecules;

private:
//    static bool producer_2(threadsafe_queue<SimulationFrame> &frame_queue, Simulation *simulation);
//    static bool consumer_2(threadsafe_queue<SimulationFrame> &queue, Simulation &out);

    char *path;
    int framenumber;
    int notified;
    int firstFrame, stride, lastFrame;
    void producer(threadsafe_queue<Frame> &queue, QString ending);
    void consumer(threadsafe_queue<Frame> &queue, QHash<int,Membran> &out);
    void processdata(Frame &frame, QHash<int,Membran> &out);
    double Round(double Zahl, int Stellen) ;
};
#endif // XDRREADER_H
