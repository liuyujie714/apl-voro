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
    molecules = _molecules;
    protein = _protein;
    QFileInfo fi(path);
    QString ending = fi.suffix();
    threadsafe_queue<Frame> queue;

    int num = signed(thread::hardware_concurrency()) - 1;
    if (num <= 0)
         num = 1;
    thread t[num];
    for (int i = 0; i < num; i++)
        t[i] = thread(&Xdrreader::consumer, this ,ref(queue), ref(*_tlist));

    thread pt(&Xdrreader::producer, this, ref(queue), ending);
    for (int i = 0; i < num ; i++)
        t[i].join();

    pt.join();
}


void Xdrreader::producer(threadsafe_queue<Frame> &queue, QString ending)
{
    xd = xdrfile_open(path, "r");
    float prec = 1000;
    
    if (ending.compare("xtc") == 0)
        result = read_xtc_natoms(path,&natoms);
   
    if (ending.compare("trr") == 0)
        result = read_trr_natoms(path, &natoms);
    
    x = (float(*)[3])calloc(natoms, sizeof(x[0]));


    int currentFrame = 0;

    while (result == 0 && (lastFrame == -1 || currentFrame <= lastFrame))
    {
        if (ending.compare("xtc") == 0)
            result = read_xtc(xd, natoms, &step, &time, box, x, &prec);

        if (ending.compare("trr") == 0)
            result = read_trr(xd, natoms, &step, &time, &lambda, box, x, nullptr, nullptr);

        //Only load frame if it is within the specified range and account for stride
        if (currentFrame >= firstFrame && ((currentFrame - firstFrame) % stride) == 0)
        {
            Membran *mem = new Membran();
            nframes ++;
            double boxx = double(box[0][0]);
            boxx = boxx*10;

            double boxx4 = double(box[1][1]);
            boxx4 = boxx4*10;

            double boxx5 = double(box[2][2]);
            boxx5 = boxx5*10;
            mem->maxX = Round(boxx,3);
            mem->maxY = Round(boxx4,3);
            mem->maxZ = Round(boxx5,3);
            Frame frame;
            mem->framenr = nframes;

            frame.nr = nframes;

            for (int i = 0; i< natoms; i++)
            {
                double px = double(x[i][0]) * 10;
                double py = double(x[i][1]) * 10;
                double pz = double(x[i][2]) * 10;
                QVector3D pkt(float(Round(px,3)), float(Round(py,3)), float(Round(pz,3)));
                frame.vec.push_back(pkt);
            }

            frame.molecules = *molecules;
            mem->protein = *protein;
            frame.mem = *mem;
            frame.res = result;

            queue.push(frame);
            delete  mem;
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
            processdata(data, out);
        else
            break;
    }
}


void Xdrreader::processdata(Frame &frame, QHash<int,Membran> &out)
{
    QHash<QString,QHash<int,Atom> >::iterator it;
    QHash<int,Atom>::iterator it2;

    for (it = frame.mem.protein.begin() ; it != frame.mem.protein.end(); it++)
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

    for (unsigned int i=0; i<frame.molecules.size(); i++)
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

        // Assign molecule to leaflet
        if (mol.detectSide())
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
    out.insert(frame.nr,frame.mem);
}


//bool Xdrreader::read(QString xdr_path, Simulation *simulation)
//{
//    threadsafe_queue<SimulationFrame> frame_queue;
//    unsigned int thread_number = thread::hardware_concurrency();
//    if (thread_number == 0)
//         thread_number = 1;

//    vector<thread> consumer_threads;
//    for (int i = 0; i < thread_number; i++)
//    {
//        thread t;
//        t.join();
//    }
//    char *c_xdr_path = xdr_path.toLocal8Bit().data();
//    XDRFILE *xdr_file = xdrfile_open(c_xdr_path, "r");


//    return true;
//}


//bool Xdrreader::producer_2(threadsafe_queue<SimulationFrame> &frame_queue, Simulation *simulation)
//{
//    setup_parameters setup_params = simulation->setup_params();
//    char *c_xdr_path = setup_params.trj.toLocal8Bit().data();
//    int atom_number;
//    int err;
//    if (setup_params.trj.endsWith(".xtc"))
//        err = read_xtc_natoms(c_xdr_path, &atom_number);
//    else if (setup_params.trj.endsWith(".trr"))
//        err = read_trr_natoms(c_xdr_path, &atom_number);
//    else
//        return false;

//    int step;
//    float box[3][3];
//    float precision;
//    float lambda;
//    rvec *atom_coordinates = static_cast<float(*)[3]>(calloc(unsigned(atom_number), sizeof(x[0])));
//    XDRFILE *xdr_file = xdrfile_open(c_xdr_path, "r");
//    int current_frame = 0;
//    while (err == 0 && (setup_params.last_frame == -1 || current_frame <= setup_params.last_frame))
//    {
//        float time;
//        if (setup_params.trj.endsWith(".xtc"))
//            err = read_xtc(xdr_file, atom_number, &step, &time, box, atom_coordinates, &precision);
//        else if (setup_params.trj.endsWith(".trr"))
//            err = read_trr(xdr_file, atom_number, &step, &time, &lambda, box, atom_coordinates, nullptr, nullptr);

//        //Only load frame if it is within the specified range and account for stride
//        if (current_frame >= setup_params.first_frame && ((current_frame - setup_params.first_frame) % setup_params.stride) == 0)
//        {
//            SimulationFrame simulation_frame;
//            simulation_frame.timestamp = time;
//            simulation_frame.box_x = box[0][0];
//            simulation_frame.box_y = box[1][1];
//            simulation_frame.box_z = box[2][2];
//            for (unsigned int i = 0; i <= simulation->atom_meta_information()->size(); i++)
//            {
//                int atom_id = simulation->atom_meta_information()->at(i).atom_number;
//                QVector3D coordinate(atom_coordinates[atom_id][0] * 10,
//                                     atom_coordinates[atom_id][1] * 10,
//                                     atom_coordinates[atom_id][2] * 10);
//                simulation_frame.atom_coordinates.push_back(coordinate);
//            }
//            frame_queue.push(simulation_frame);
//        }
//    }
//    frame_queue.notified = true;
//    frame_queue.notifyall();
//}


//bool Xdrreader::consumer_2(threadsafe_queue<SimulationFrame> &queue, Simulation &out)
//{
//    SimulationFrame frame;
//    while (queue.wait_and_pop(frame))
//    {
//        vector<QVector3D> molecule;
//        int molecule_id = (*out.atom_meta_information())[0].molecule_number;
//        molecule.push_back(QVector3D(frame.atom_coordinates[0]));
//        for (unsigned int i = 1; i < out.atom_meta_information()->size(); i++)
//        {
//            if (molecule_id == (*out.atom_meta_information())[i].molecule_number)
//                molecule.push_back(QVector3D(frame.atom_coordinates[i]));
//            else
//            {
////                LeafletDetector::lipid_orientation(molecule);
//            }
//        }
//    }
//    return true;
//}
