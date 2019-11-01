#include <QApplication>
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include "gui/mainwindow.h"
#include "coredata/core.h"
#include "io/apl/conf_parser.hpp"
#include "io/pdb/pdbreader.h"
#include "io/ndx/index_parser.hpp"
#include "io/xvg/xvg_printer.h"


using namespace std;

class CLParser
{
public:

    CLParser(int argc_, char * argv_[],bool switches_on_=false);
    ~CLParser(){}

    string get_arg(int i);
    string get_arg(string s);
    void print_help();


private:

    int argc;
    vector<string> argv;

    bool switches_on;
    map<string,string> switch_map;
};


CLParser::CLParser(int argc_, char *argv_[], bool switches_on)
{
    argc=argc_;
    argv.resize(argc);
    copy(argv_,argv_+argc,argv.begin());

    //map the switches to the actual
    //arguments if necessary
    if (switches_on)
    {
        vector<string>::iterator it1,it2;
        it1=argv.begin();
        it2=it1+1;

        while (true)
        {
            if (it1==argv.end()) break;
            //if (it2==argv.end()) break;

            if ((*it1)[0]=='-')
            {
                switch_map[*it1]="";
                if (it2!=argv.end())
                    switch_map[*it1]=*(it2);
            }

            it1++;
            it2++;
        }
    }
}


string CLParser::get_arg(int i)
{
    if (i>=0&&i<argc)
        return argv[i];

    return "";
}


string CLParser::get_arg(string s)
{
    if (!switches_on)
        return "";

    if (switch_map.find(s)!=switch_map.end())
        return switch_map[s];

    return "not given";
}


void CLParser::print_help()
{
    printf("\n");
    printf("\n");
    printf("************* APL@Voro Version 3.1.0 **************\n");
    printf("\n");
    printf("         :) Written By Gunther Lukat :(          \n");
    printf("\n");
    printf("\n");
    printf("This program is free software; you can redistribute it and/or\n");
    printf(" modify it under the terms of the GNU General Public License\n");
    printf(" as published by the Free Software Foundation; either version 3\n");
    printf("   of the License, or (at your option) any later version.\n");

    printf("\n");
    printf("\n");
    printf("Option      Type         Description\n");
    printf(" ------------------------------------------------------------\n");
    printf("  -f       Input, Opt.   Structure:  pdb\n");
    printf("  -c       Input, Opt.   Configure file: apl\n");
    printf("  -x       Input, Opt.   Trajectory: xtc trr\n");
    printf("  -i       Input, Opt.   Index file: ndx\n");
    printf("  -si      Input, Opt.   selection Index file: ndx\n");
    printf("  -oa      Output, Opt.  XVG file: Average area over frames\n");
    printf("  -ot      Output, Opt.  XVG file: Average thickness over frames\n");
    printf("  -of      Output, Opt.  txt file: Print frames to txt \n");
    printf("  -ofs     Output, Opt.  txt file: Print selection in frames to txt \n");

    printf("\n");
    printf("\n");
    printf("Option     Type         Description\n");
    printf(" ------------------------------------------------------------\n");
    printf("  -pbc     Num          Pbc-offset for Voronoi diagrams\n");
    printf("  -box     Vector       Box dimensions of Structure file in nm\n");
    printf("                        (default : 0 0 0 means detect by CRYST RECORD) \n");
    printf("  -mode    Num          Algorithm for thickness calculation : multi = 1 , single = 2\n");
    printf("  -vdw     Num          ffset for TPIM: -1 = by vdw\n");
    printf("  -from    Num          Print frames to txt starting from this framenumber (-1 = start from first frame (default))\n");
    printf("  -till    Num          Print frames to txt till this framenumber (-1 = till last frame (default)\n");
    printf("  -g       Bool         Display GUI: 1=true, 0=false\n");
    printf("\n");
    printf("\n");
}


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //opengl shall be here
    a.setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);
    a.setQuitOnLastWindowClosed(true);
    std::vector<Atom> atomlist;
    core *mycore = new core;
    QStringList areaplot_lipids,thickplot_lipids, protein_groups;
    QStringList args = a.arguments();
    QString pdb = "NONE";
    QString xtc = "NONE";
    QString index = "NONE";
    QString conf = "NONE";
    QString selectionindex = "NONE";
    QString areaplots  = "Area";
    QString thickplots = "Thick";
    QString framefile = "NONE";
    QString framefileselect = "NONE";
    float vdw = -1.0;
    bool gui = true;
    double box_x, box_y, box_z;
    box_x = 0.0;
    box_y = 0.0;
    box_z = 0.0;
    int pbc = 20;
    int mode = 1;
    int from = -1;
    int till = -1;
    bool xtc_mode = 0;
    bool printframes = false;
    bool printframes_select = false;
    QFile pdbfile, xtcfile, conffile, indexfile, selectionindexfile;

    /*PARSING CMD LINE OPTIONS*/
    if (args.count() >= 2)
    {
        CLParser cmd_line(argc, argv, true);
        string argument;

        argument = cmd_line.get_arg("-help");
        if (argument != "not given")
        {
            cmd_line.print_help();
            exit(1);
        }
        argument = cmd_line.get_arg("-h");
        if (argument != "not given")
        {
            cmd_line.print_help();
            exit(1);
        }

        argument = cmd_line.get_arg("-g");
        if (argument != "not given" && argument!="")
        {
            QString useUI;
            useUI = QString::fromStdString(argument);
            useUI = useUI.simplified();
            useUI.replace(" ","");
            if(useUI == "false" || useUI == "0")
               gui = false;
        }

        argument = cmd_line.get_arg("-f");
        if (argument != "not given" && argument != "")
            pdb = QString::fromStdString(argument);

        argument = cmd_line.get_arg("-c");
        if (argument != "not given" && argument != "")
            conf = QString::fromStdString(argument);

        argument = cmd_line.get_arg("-x");
        if (argument != "not given" && argument != "")
            xtc = QString::fromStdString(argument);

        argument = cmd_line.get_arg("-i");
        if (argument != "not given" && argument != "")
           index = QString::fromStdString(argument);

        argument = cmd_line.get_arg("-si");
        if (argument != "not given" && argument != "")
           selectionindex = QString::fromStdString(argument);

        argument = cmd_line.get_arg("-pbc");
        if (argument != "not given" && argument != "")
        {
            QString pbcstring;
            pbcstring = QString::fromStdString(argument);
            pbc = pbcstring.toInt();
        }

        argument = cmd_line.get_arg("-box");
        if (argument != "not given" && argument != "")
        {
            QString boxstring;
            boxstring = QString::fromStdString(argument);
            QStringList trunc = boxstring.split(QRegExp("\\s+"));
            box_x = trunc[0].toDouble();
            box_y = trunc[1].toDouble();
            box_z = trunc[2].toDouble();
        }

        argument = cmd_line.get_arg("-vdw");
        if (argument != "not given" && argument != "")
        {
            QString vdwstring;
            vdwstring = QString::fromStdString(argument);
            vdw = vdwstring.toFloat();
        }

        argument = cmd_line.get_arg("-mode");
        if (argument != "not given" && argument != "")
        {
            QString modestring;
            modestring = QString::fromStdString(argument);
            mode = modestring.toInt();
        }

        argument=cmd_line.get_arg("-oa");
        if (argument!="not given" && argument!="")
        {
            areaplots = QString::fromStdString(argument);
            areaplots = areaplots.simplified();
            areaplots.replace(" ", "");
            areaplots += "_";
        }

        argument=cmd_line.get_arg("-ot");
        if (argument != "not given" && argument != "")
        {
            thickplots = QString::fromStdString(argument);
            thickplots = thickplots.simplified();
            thickplots.replace(" ", "");
            thickplots += "_";
        }

        argument=cmd_line.get_arg("-of");
        if (argument != "not given" && argument != "")
        {
            printframes = true;
            framefile = QString::fromStdString(argument);
            framefile = framefile.simplified();
            framefile.replace(" ", "");
            framefile += "_";
        }

        argument=cmd_line.get_arg("-ofs");
        if (argument != "not given" && argument != "")
        {
           printframes_select = true;
           framefileselect = QString::fromStdString(argument);
           framefileselect = framefileselect.simplified();
           framefileselect.replace(" ", "");
           framefileselect += "_";
        }
        argument=cmd_line.get_arg("-from");
        if (argument != "not given" && argument != "")
           from=QString::fromStdString(argument).toInt();

        argument=cmd_line.get_arg("-till");
        if (argument!="not given" && argument!="")
           till=QString::fromStdString(argument).toInt();
    }

        /*END PARSING CMD LINE OPTIONS*/
        /*WITHOUT UI*/

        if(!gui)
        {
            if((pdb == "NONE" || conf == "NONE") )
            {
                printf("Error: Running without GUI requires option -f and option -c\n");
                return 0;

            }
            if((pdb == "NONE" && conf == "NONE") )
            {
                printf("Error: Running without GUI requires option -f and option -c\n");
                return 0;

            }
            if(pdb !="NONE")
            {
               pdbfile.setFileName(pdb);
               if(!pdbfile.exists())
               {
                   printf("Error: No such file for option -f %s \n",pdb.toStdString().c_str());
                   return 0;
               }
            }
            if(conf !="NONE")
            {
               conffile.setFileName(conf);
               if(!conffile.exists())
               {
                   printf("Error: No such file for option -c %s \n",conf.toStdString().c_str());
                   return 0;
               }
            }

            /*PDB and CONF was given*/
            if(xtc !="NONE")
            {
                xtcfile.setFileName(xtc);
                if(!xtcfile.exists())
                {
                    printf("Error: No such file for option -x %s \n",xtc.toStdString().c_str());
                    return 0;
                }
                xtc_mode = 1;
                mycore->setPathTrr(xtc);
            }

            if(index !="NONE")
            {
                indexfile.setFileName(index);
                if(!indexfile.exists())
                {
                    printf("Error: No such file for option -i %s \n",index.toStdString().c_str());
                    return 0;
                }

            }

            if(selectionindex !="NONE")
            {
                selectionindexfile.setFileName(selectionindex);
                if(!selectionindexfile.exists())
                {
                    printf("Error: No such file for option -si %s \n",selectionindex.toStdString().c_str());
                    return 0;
                }

            }
            if(from >=0 && till >=0)
            {

                if(from > till)
                {
                    printf("Error:Framenumbers for option -from must <= option -till \n");
                    return 0;
                }

            }

            if(selectionindex =="NONE" && printframes_select==true)
            {

                    printf("Error: No such file for option -si %s \n",selectionindex.toStdString().c_str());
                    return 0;


            }
            /*ALL RELEVANT OPTIONS ARE VALID*/
            /*START PARSING CONF FILE*/
            conf_parser *cparse = new conf_parser(conffile);

            if (!cparse->get_Lipids())
               {
                printf("Error: No lipid names from %s\n",conf.toStdString().c_str());
                  return 0;
               }
            if (! cparse->get_Lipid_atomnames(&atomlist))
            {
             printf("Error:: No lipid atom names from %s\n",conf.toStdString().c_str());
               return 0;
            }
            if (! cparse->get_Area_plotnames(&areaplot_lipids))
            {
             printf("No lipid names found for plotting the area!\n");

            }
            if (! cparse->get_Thick_plotnames(&thickplot_lipids))
            {
             printf("No lipid names found for plotting the thickness!\n");

            }
            if(index !="NONE")
            {
                if (!cparse->get_Protein_index_group(&protein_groups))
               {
               printf("Error: No protein group names found in %s\n",conf.toStdString().c_str());
                  return 0;
               }

            }
            else
             {
                 index_parser *ip = new index_parser(indexfile);
                 QHash<QString,QList<int> > *intlist = &(mycore->peptides);
                 for (int i = 0 ; i < protein_groups.size(); i++)
                   {

                     ip->get_content_section(intlist,protein_groups[i]);
                     if(!mycore->peptides.contains(protein_groups[i]))
                     {
                     printf("Error: Protein group %s not found in %s\n",protein_groups[i].toStdString().c_str(),index.toStdString().c_str());
                        return 0;
                     }
                     if(mycore->peptides.contains(protein_groups[i]) && mycore->peptides[protein_groups[i]].size() < 1 )
                     {
                         printf("Error: Protein group %s is empty in %s\n",protein_groups[i].toStdString().c_str(),index.toStdString().c_str());
                            return 0;
                     }

                   }

                 delete(ip);
             }
            if(selectionindex !="NONE")
            {


                 index_parser *ip = new index_parser(selectionindexfile);
                 QHash<int,QList<int> > *intlist = &(mycore->selectionIndex);

                     ip->get_index_selection(intlist,selectionindexfile,mycore->framemembrans.size());
                     delete(ip);


             }


            mycore->setPath(pdb);
            mycore->thickmode = mode;
            mycore->offset = pbc;

            if(!atomlist.size() >0 )
            {
                printf("Error: Defined atoms not found in %s\n",pdb.toStdString().c_str());
                return 0;
            }
            else//atoms in conf are valid
            {
                if(box_x == box_y == box_z == 0.0)
                {
                    Pdbreader *pread = new Pdbreader();
                    pread->setPath(pdb);

                    pread->getBox(box_x,box_y,box_z);

                    delete(pread);

                }

                /*CALC VORONOI*/
                if(!xtc_mode)
                  {

                    mycore->makeWorkingSet(&atomlist,box_x*10,box_y*10,box_z*10) ;
                  }
                else{
                      printf("Reading Trajectory file....\n");
                      mycore->makeWorkingSetTrr(&atomlist,box_x*10,box_y*10,box_z*10) ;
                      }

                int size = mycore->framemembrans.size();
                printf("Calculating Voronoi diagrams for %d frames.....\n",size);
                #pragma omp parallel for
                   for(int i = 0 ; i< size; i++)
                    {
                     mycore->framemembrans[i].makeVoronoi(mycore->offset,mycore->thickmode, mycore->vdwcheck, mycore->uprighttpm, mycore->downrighttpm);
                    }


                   if(till == -1)
                       till = mycore->framemembrans.size();
                   if(from == -1)
                       from = 0;
                /*Now print plots if defined*/
                QVector <double> up_result;
                QVector <double> down_result;
                QString lipid;
                QString file_name;
                xvg_printer *xprint = new xvg_printer();
                if(areaplot_lipids.size()>0)
                {

                  printf("Generating %d plots of the average lateral area.....\n",areaplot_lipids.size()*2);
                  for(int i = 0 ; i < areaplot_lipids.size(); i++)
                     {
                      lipid =areaplot_lipids[i];
                      for (int j = 0 ; j <  mycore->framemembrans.size();j++)
                          {
                          if(lipid == "select")
                            {
                              up_result.push_back(mycore->framemembrans[j].leaflets["upside"]->getAreaForIndexList(mycore->selectionIndex[j]));
                              down_result.push_back(mycore->framemembrans[j].leaflets["downside"]->getAreaForIndexList(mycore->selectionIndex[j]));
                             }
                          else{
                          up_result.push_back(mycore->framemembrans[j].leaflets["upside"]->getAreaForResidue(lipid));
                          down_result.push_back(mycore->framemembrans[j].leaflets["downside"]->getAreaForResidue(lipid));
                           }
                          }
                      file_name = xprint->setPath(areaplots,lipid,"upper_layer");
                      xprint->print_file(up_result,1);
                      printf("Saved lateral average area for '%s' in the upper leaflet to file %s\n",lipid.toStdString().c_str(),file_name.toStdString().c_str());
                      file_name = xprint->setPath(areaplots,lipid,"lower_layer");
                      xprint->print_file(down_result,1);
                      printf("Saved lateral average area for '%s' in the lower leaflet to file %s\n",lipid.toStdString().c_str(),file_name.toStdString().c_str());
                      up_result.clear();
                      down_result.clear();
                     }

                }

                if(thickplot_lipids.size()>0)
                {

                  printf("Generating %d plots of the average thickness.....\n",thickplot_lipids.size()*2);
                  for(int i = 0 ; i < thickplot_lipids.size(); i++)
                     {
                      lipid = thickplot_lipids[i];

                      for (int j = 0 ; j <  mycore->framemembrans.size();j++)
                          {
                          if(lipid == "select")
                            {
                            up_result.push_back(mycore->framemembrans[j].leaflets["upside"]->getThickForIndexList(mycore->selectionIndex[j]));
                            down_result.push_back(mycore->framemembrans[j].leaflets["downside"]->getThickForIndexList(mycore->selectionIndex[j]));
                            }
                            else
                            {
                             up_result.push_back(mycore->framemembrans[j].leaflets["upside"]->getThickForResidue(lipid));
                             down_result.push_back(mycore->framemembrans[j].leaflets["downside"]->getThickForResidue(lipid));
                            }
                         }

                      file_name = xprint->setPath(thickplots,lipid,"upper_layer");
                      xprint->print_file(up_result,0);
                      printf("Saved average thickness for %s in the upper leaflet to file %s\n",lipid.toStdString().c_str(),file_name.toStdString().c_str());
                      file_name = xprint->setPath(thickplots,lipid,"lower_layer");
                      xprint->print_file(down_result,0);
                      printf("Saved average thickness for %s in the lower leaflet to file %s\n",lipid.toStdString().c_str(),file_name.toStdString().c_str());
                      up_result.clear();
                      down_result.clear();
                     }

                }

                if(printframes)
                {

                   QString framefile2 = framefile + "upper_layer.txt";
                    QFile file(framefile2);
                    if (!file.open(QFile::WriteOnly | QFile::Text))
                    {

                            return 0;
                    }
                    QHash<int,Atom>::iterator it;

                    QTextStream out(&file);
                    printf("Printing %d frames to file %s for the upper leaflet \n",(till-from),framefile2.toStdString().c_str());
                    out <<"#VLayers"<<"\n";
                     out << "#Number"<<"  "<<"Name"<<"  "<<"Residue"<<"  "<<"ResidueID"<<"  "<<"X"<<"  "<<"Y"<<"  "<<"Z"<<"  "<<"Time"<<"  "<<"Area"<<"  "<<"Thick"<<"\n";


                                            for(int l = till; l <from;l++)
                                            {
                                                out <<"#Framenumber"<<" "<<l<<"\n";




                                                 for(it = mycore->framemembrans[l].leaflets["upside"]->QHside.begin(); it != mycore->framemembrans[l].leaflets["upside"]->QHside.end(); it++)
                                                   {
                                                    out <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX() <<"  "<<it.value().getY() <<"  "<<it.value().getZ() <<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                                   }



                                            }


                   framefile2 = framefile + "lower_layer.txt";
                   printf("Printing %d frames to file %s for the upper leaflet \n",(till-from),framefile2.toStdString().c_str());
                   QFile file2(framefile2);
                    if (!file2.open(QFile::WriteOnly | QFile::Text))
                        {

                           return 0;
                        }


                        QTextStream out2(&file2);
                        out2 <<"#VLayers"<<"\n";
                        out2 << "#Number"<<"  "<<"Name"<<"  "<<"Residue"<<"  "<<"ResidueID"<<"  "<<"X"<<"  "<<"Y"<<"  "<<"Z"<<"  "<<"Time"<<"  "<<"Area"<<"  "<<"Thick"<<"\n";


                        for(int l = from; l < till;l++)
                             {
                              out2 <<"#Framenumber"<<" "<<l<<"\n";




                              for(it = mycore->framemembrans[l].leaflets["downside"]->QHside.begin(); it != mycore->framemembrans[l].leaflets["downside"]->QHside.end(); it++)
                                   {
                                    out2 <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX() <<"  "<<it.value().getY() <<"  "<<it.value().getZ() <<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                   }


                             }




                }

                if(printframes_select)
                {

                   QString framefile2_select = framefileselect + "UPPER_LAYER.txt";
                    QFile file2(framefile2_select);
                    if (!file2.open(QFile::WriteOnly | QFile::Text))
                    {

                            return 0;
                    }
                    QHash<int,Atom>::iterator it;

                    QTextStream out(&file2);
                    printf("Printing %d frames to file %s for selected indices in the upper leaflet \n",(till-from),framefile2_select.toStdString().c_str());
                    out <<"#VLayers"<<"\n";
                     out << "#Number"<<"  "<<"Name"<<"  "<<"Residue"<<"  "<<"ResidueID"<<"  "<<"X"<<"  "<<"Y"<<"  "<<"Z"<<"  "<<"Time"<<"  "<<"Area"<<"  "<<"Thick"<<"\n";


                      for(int l = from; l < till;l++)
                                            {
                                                out <<"#Framenumber"<<" "<<l<<"\n";



                                                    for(it = mycore->framemembrans[l].leaflets["upside"]->QHside.begin(); it != mycore->framemembrans[l].leaflets["upside"]->QHside.end(); it++)
                                                    {
                                                        if(mycore->selectionIndex[l].contains(it.value().getNumber()))
                                                       out <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX() <<"  "<<it.value().getY() <<"  "<<it.value().getZ() <<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                                      }




                                            }


                   framefile2_select = framefileselect + "LOWER_LAYER.txt";
                   printf("Printing %d frames to file %s for selected indices in the lower leaflet \n",(till-from),framefile2_select.toStdString().c_str());
                   QFile file3(framefile2_select);
                    if (!file3.open(QFile::WriteOnly | QFile::Text))
                        {

                           return 0;
                        }


                        QTextStream out2(&file3);
                        out2 <<"#VLayers"<<"\n";
                        out2 << "#Number"<<"  "<<"Name"<<"  "<<"Residue"<<"  "<<"ResidueID"<<"  "<<"X"<<"  "<<"Y"<<"  "<<"Z"<<"  "<<"Time"<<"  "<<"Area"<<"  "<<"Thick"<<"\n";


                        for(int l = from; l < till;l++)
                             {
                              out2 <<"#Framenumber"<<" "<<l<<"\n";

                               for(it = mycore->framemembrans[l].leaflets["downside"]->QHside.begin(); it != mycore->framemembrans[l].leaflets["downside"]->QHside.end(); it++)
                                  {
                                      if(mycore->selectionIndex[l].contains(it.value().getNumber()))
                                     out2 <<it.value().getNumber()<<"  "<<it.value().getName()<<"  "<<it.value().getResname()<<"  "<<it.value().getResNumber()<<"  "<<it.value().getX() <<"  "<<it.value().getY() <<"  "<<it.value().getZ() <<"  "<<it.value().getTime()<<"  "<<it.value().getArea()<<"  "<<it.value().getThick()<<"\n";
                                    }




                             }




            }







          }
        }





        else/*WITH UI*/
        {
            MainWindow apl_voro_main_window;
            apl_voro_main_window.showMaximized();

            //printf("GUI MODE: Ignoring output files and dynamic index!");



            if((pdb == "NONE" && conf != "NONE") )
            {
                printf("Error: Option -c requires option -f\n");
                return 0;

            }
            if((pdb != "NONE" && conf == "NONE") )
            {
                printf("Error: Option -f requires option -c\n");
                return 0;

            }
            if(pdb !="NONE")
            {
               pdbfile.setFileName(pdb);
               if(!pdbfile.exists())
               {
                   printf("Error: No such file for option -f %s \n",pdb.toStdString().c_str());
                   return 0;
               }
            }
            if(conf !="NONE")
            {
               conffile.setFileName(conf);
               if(!conffile.exists())
               {
                   printf("Error: No such file for option -c %s \n",conf.toStdString().c_str());
                   return 0;
               }

            }

            /*PDB and CONF was given*/
            if(xtc !="NONE")
            {
                xtcfile.setFileName(xtc);
                if(!xtcfile.exists())
                {
                    printf("Error: No such file for option -x %s \n",xtc.toStdString().c_str());
                    return 0;
                }
                xtc_mode = 1;
                mycore->setPathTrr(xtc);
            }

            if(index !="NONE")
            {
                indexfile.setFileName(index);
                if(!indexfile.exists())
                {
                    printf("Error: No such file for option -i %s \n",index.toStdString().c_str());
                    return 0;
                }

            }
            if(pdb != "NONE" && conf != "NONE")
            {

            /*ALL RELEVANT OPTIONS ARE VALID*/
            /*START PARSING CONF FILE*/

            conf_parser *cparse = new conf_parser(conffile);

            if (!cparse->get_Lipids())
               {
                printf("Error: No lipid names from %s\n",conf.toStdString().c_str());
                  return 0;
               }
            if (! cparse->get_Lipid_atomnames(&atomlist))
            {
             printf("Error:: No lipid atom names from %s\n",conf.toStdString().c_str());
               return 0;
            }
            if (! cparse->get_Area_plotnames(&areaplot_lipids))
            {
             printf("Warning: No lipid names found for plotting!");

            }
            if (! cparse->get_Thick_plotnames(&thickplot_lipids))
            {
             printf("Warning: No lipid names found for plotting!");

            }
            if(index !="NONE")
            {
                if (!cparse->get_Protein_index_group(&protein_groups))
               {
               printf("Error: No protein group names found in %s\n",conf.toStdString().c_str());
                  return 0;
               }
              else
                {
                 index_parser *ip = new index_parser(indexfile);
                 QHash<QString,QList<int> > *intlist = &(mycore->peptides);
                 for (int i = 0 ; i < protein_groups.size(); i++)
                   {

                     ip->get_content_section(intlist,protein_groups[i]);
                     if(!mycore->peptides.contains(protein_groups[i]))
                     {
                     printf("Error: Protein group %s not found in %s\n",protein_groups[i].toStdString().c_str(),index.toStdString().c_str());
                        return 0;
                     }
                     if(mycore->peptides.contains(protein_groups[i]) && mycore->peptides[protein_groups[i]].size() < 1 )
                     {
                         printf("Error: Protein group %s is empty in %s\n",protein_groups[i].toStdString().c_str(),index.toStdString().c_str());
                            return 0;
                     }

                   }


             }
            }
            mycore->setPath(pdb);
            mycore->thickmode = mode;
            mycore->offset = pbc;
            if(!atomlist.size() >0 )
               {
                        printf("Error: Defined atoms not found in %s\n",pdb.toStdString().c_str());
                           return 0;
                 }
            else
            {
                if(box_x == box_y == box_z == 0.0)
                {
                    Pdbreader *pread = new Pdbreader();
                    pread->setPath(pdb);

                    pread->getBox(box_x,box_y,box_z);

                    delete(pread);

                }


                /*Now set UI and CALC VORONOI*/

                if(!xtc_mode)
                  {
                    apl_voro_main_window.display_fromTerminal(atomlist,box_x*10,box_y*10,box_z*10, 0);
                  }
                else{
                    apl_voro_main_window.display_fromTerminal(atomlist,box_x*10,box_y*10,box_z*10, 1);
                    }
/*
                QVector <double> up_result;
                QVector <double> down_result;
                xvg_printer *xprint = new xvg_printer();

                if(areaplot_lipids.size()>0)
                {


                  for(int i = 0 ; i < areaplot_lipids.size(); i++)
                     {
                      for (int j = 0 ; j <  mycore->framemembrans.size();j++)
                          {
                          up_result.push_back(mycore->framemembrans[j].upside->getAreaForResidue(areaplot_lipids[i]));
                          down_result.push_back(mycore->framemembrans[j].downside->getAreaForResidue(areaplot_lipids[i]));
                         }
                      xprint->setPath(areaplots,areaplot_lipids[i],"upper_layer");
                      xprint->print_file(up_result,1);
                      xprint->setPath(areaplots,areaplot_lipids[i],"lower_layer");
                      xprint->print_file(down_result,1);
                      up_result.clear();
                      down_result.clear();
                     }

                }
                if(thickplot_lipids.size()>0)
                {


                  for(int i = 0 ; i < thickplot_lipids.size(); i++)
                     {
                      for (int j = 0 ; j <  mycore->framemembrans.size();j++)
                          {
                          up_result.push_back(mycore->framemembrans[j].upside->getThickForResidue(thickplot_lipids[i]));
                          down_result.push_back(mycore->framemembrans[j].downside->getThickForResidue(thickplot_lipids[i]));
                         }
                      xprint->setPath(thickplots,thickplot_lipids[i],"upper_layer");
                      xprint->print_file(up_result,0);
                      xprint->setPath(thickplots,thickplot_lipids[i],"lower_layer");
                      xprint->print_file(down_result,0);
                      up_result.clear();
                      down_result.clear();
                     }

                }

*/
           }

            }
        if(pdb != "NONE") //
            apl_voro_main_window.addcore(*mycore);

        return a.exec();
        }//WITH GUI




}


