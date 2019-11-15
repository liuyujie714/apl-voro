#include "commandlineparser.hpp"

CommandLineParser::CommandLineParser(int argc_, char *argv_[], bool switches_on)
{
    argc = unsigned(long(argc_));
    argv.resize(argc);
    copy(argv_,argv_+argc,argv.begin());

    //map the switches to the actual
    //arguments if necessary
    if (switches_on)
    {
        vector<string>::iterator it1,it2;
        it1 = argv.begin();
        it2 = it1 + 1;

        while (true)
        {
            if (it1==argv.end())
                break;

            if ((*it1)[0] == '-')
            {
                switch_map[*it1] = "";
                if (it2!=argv.end())
                    switch_map[*it1]=*(it2);
            }
            it1++;
            it2++;
        }
    }
}


string CommandLineParser::get_arg(int i)
{
    if (i >= 0 && i < argc)
        return argv[i];

    return "";
}


string CommandLineParser::get_arg(string s)
{
    if (!switches_on)
        return "";

    if (switch_map.find(s)!=switch_map.end())
        return switch_map[s];

    return "not given";
}


void CommandLineParser::print_help()
{
    printf("\n");
    printf("\n");
    printf("************* APL@Voro Version 3.1.0 **************\n");
    printf("\n");
    printf("  :) Written By Gunther Lukat and Martin Kern :(   \n");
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
