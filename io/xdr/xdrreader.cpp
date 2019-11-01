
#include "io/xdr/xdrreader.h"


Xdrreader::Xdrreader(char* pathline, int firstFrame, int stride, int lastFrame)
{
    path = pathline;
    result = 0;
    natoms = 0;
    nframes = 0;
    this->firstFrame = firstFrame;
    this->stride = stride;
    this->lastFrame = lastFrame;
}
double Xdrreader::Round(double Zahl, int Stellen)
{
    double v[] = { 1, 10, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8 };
    return floor(Zahl * v[Stellen] + 0.5) / v[Stellen];
}



void Xdrreader::read(QHash<int, Membran> *_tlist, std::vector<Molecule> *_molecules, QHash< QString, QHash< int, Atom> > *_protein)
{



    //tlist =_tlist;
    molecules = _molecules;
    protein = _protein;
    QFileInfo fi(path);
    QString ending = fi.suffix();
    threadsafe_queue<Frame> queue;

    int num = std::thread::hardware_concurrency()-1;
    if (num <=0)
         num =1;
      std::thread t[num];
      for(int i = 0; i < num; i++ )
          t[i] = std::thread(&Xdrreader::consumer,this ,std::ref(queue), std::ref(*_tlist));


      std::thread pt(&Xdrreader::producer, this ,std::ref(queue),ending);


      for(int i = 0; i < num ; i++ )
          t[i].join();

          pt.join();










  // _tlist->resize(nframes);



}



void Xdrreader::producer(threadsafe_queue<Frame> &queue, QString ending)
{
    xd = xdrfile_open(path, "r");
    float prec = 1000;
    
    if (ending.compare("xtc") == 0)
        result = read_xtc_natoms(path,&natoms);
   
    if (ending.compare("trr") == 0)
        result = read_trr_natoms(path,&natoms);
    
    x = (float(*)[3])calloc(natoms, sizeof(x[0]));
    xd = xdrfile_open(path,"r");

    int currentFrame = 0;

    while (result == 0 && (lastFrame == -1 || currentFrame <= lastFrame))
    {
        if (ending.compare("xtc") == 0)
            result = read_xtc(xd,natoms,&step,&time,box,x,&prec);

        if (ending.compare("trr") == 0)
            result = read_trr(xd,natoms,&step,&time,&lambda,box,x,NULL,NULL);

        //Only load frame if it is within the specified range and account for stride
        if (currentFrame >= firstFrame
                && ((currentFrame - firstFrame) % stride) == 0)
        {
            Membran mem;
            nframes ++;
            double boxx = box[0][0];
            boxx = boxx*10;

            double boxx4 = box[1][1];
            boxx4 = boxx4*10;

            double boxx5 = box[2][2];
            boxx5 = boxx5*10;
            mem.maxX = Round(boxx,3);
            mem.maxY = Round(boxx4,3);
            mem.maxZ = Round(boxx5,3);
            Frame frame;
            mem.framenr = nframes;

            frame.nr = nframes;

            for (int i = 0; i< natoms; i++)
            {
                double px = x[i][0] * 10;
                double py = x[i][1] * 10;
                double pz = x[i][2] * 10;
                QVector3D pkt(Round(px,3),Round(py,3),Round(pz,3));
                frame.vec.push_back(pkt);
            }


            frame.molecules = *molecules;
            mem.protein = *protein;
            frame.mem = mem;
            frame.res = result;

            queue.push(frame);
        }
        currentFrame++;
    }
     queue.notified = true;
     queue.notifyall();




}


void  Xdrreader::consumer(threadsafe_queue<Frame> &queue, QHash<int,Membran> &out)
{
    while(true)
    {
        Frame data;// = data_queue.front();
        if(queue.wait_and_pop(data))
        {
          processdata(data, out);
        }
        else /*if(data.res !=0)*/
        {
            break;
        }
    }
}


void Xdrreader::processdata(Frame &frame, QHash<int,Membran> &out)
{
    QHash<QString,QHash<int,Atom> >::iterator it;
    QHash<int,Atom>::iterator it2;

    for(it = frame.mem.protein.begin() ; it != frame.mem.protein.end(); it++)
    {
        for (it2 = it.value().begin(); it2 != it.value().end(); ++it2 )
        {
            Atom a = it2.value();
            int num = a.getNumber();
            a.setX(double(frame.vec[num-1].x()));
            a.setY(double(frame.vec[num-1].y()));
            a.setZ(double(frame.vec[num-1].z()));
            a.setTime(double(time));
            a.setThick(100);

            frame.mem.protein[it.key()][num]=a;
        }
    }


    for(unsigned int i=0; i<frame.molecules.size(); i++)
    {
        Molecule mol;
        QList<int> keys = frame.molecules[i].list.keys();

        for (int j = 0; j < keys.size(); j++)
        {
            int num = keys[j];
            Atom a = frame.molecules[i].list[num];
            a.setX(double(frame.vec[num-1].x()));
            a.setY(double(frame.vec[num-1].y()));
            a.setZ(double(frame.vec[num-1].z()));
            a.setTime(double(time));
            a.setThick(100);
            mol.list[num] = a;
        }

        if(mol.detectSide())
        {
            for (int k = 0 ; k < frame.molecules[i].included.size();k++)
            {
                int number = frame.molecules[i].included[k];
                frame.mem.leaflets["upside"]->QHside.insert(number,mol.list[number]);
                frame.mem.leaflets["upside"]->QHside[number].setSide(1);
            }

        }
        else
        {
            for (int k = 0 ; k < frame.molecules[i].included.size();k++)
            {
                frame.mem.leaflets["downside"]->QHside[frame.molecules[i].included[k]] = mol.getAtom(frame.molecules[i].included[k]);
                frame.mem.leaflets["downside"]->QHside[frame.molecules[i].included[k]].setSide(0);
            }
        }
    }

    frame.mem.leaflets["upside"]->framenr = frame.nr;
    frame.mem.leaflets["downside"]->framenr = frame.nr;
    frame.mem.time = double(time);
    // qDebug()<<frame.nr;
    out.insert(frame.nr,frame.mem);
}

//EOF
