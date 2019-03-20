//**************************************************************
//                  vt.cpp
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
/*!
 * ... text ...
 */
#include "vt.h"

VT::VT()
{
}
void  VT::CalcColors(QColor rescolor, double globalmaxarea, double globalminarea, double maxarea, double minarea, double globalmaxthick, double globalminthick, double maxthick, double minthick, bool useglobminArea, bool useglobmaxArea, bool useglobminThick, bool useglobmaxThick)
{
    Residuecolor = rescolor;
    double atomarea = atom->getArea();
    double atomthick = atom->getThick();
    int atomneighbors = atom->getNeighbors();
    double maxareaintern,maxthickintern;
    double minareaintern,minthickintern;
    int rgbarea[3];
    int rgbthick[3];
    double colorperc;

    if(useglobmaxArea)
    {
        maxareaintern = globalmaxarea;
    }
    else
    {
        maxareaintern = maxarea;
    }
    if(useglobminArea)
    {
        minareaintern = globalminarea;
    }
     else
    {
      minareaintern = minarea;
    }

    if(useglobmaxThick)
    {
        maxthickintern = globalmaxthick;
    }
    else
    {
        maxthickintern = maxthick;
    }
    if(useglobminThick)
    {
        minthickintern = globalminthick;
    }
     else
    {
      minthickintern = minthick;
    }

   colorperc = interpColor(minareaintern, maxareaintern, atomarea);
   setMColor(colorperc,rgbarea);
  // Areacolor = Qt::green;
   if(atom->isProt())
      {
       Areacolor= Qt::white;
   }
   else{

  Areacolor = QColor(rgbarea[0],rgbarea[1],rgbarea[2]);//fromRgb(rgbarea[0],rgbarea[1],rgbarea[2]);
     }
  colorperc = interpColor(minthickintern, maxthickintern, atomthick);
  setMColor(colorperc,rgbthick);
  Thickcolor = QColor(rgbthick[0],rgbthick[1],rgbthick[2]);

           if(atom->isProt())
                   NcColor= Qt::white;
           else if (atomneighbors > 10)
                     NcColor =  QColor(255,125,0);
            else if (atomneighbors > 9)
                      NcColor =  QColor(255,255,0);
            else if (atomneighbors > 8)
                      NcColor =  QColor(125,255,0);
            else if (atomneighbors > 7)
                       NcColor = QColor(0,255,0);
            else if (atomneighbors > 6)
                       NcColor = QColor(0,255,125);
            else if (atomneighbors > 5)
                       NcColor = QColor(0,255,255);
            else if (atomneighbors > 4)
                       NcColor = QColor(0,125,255);
            else if (atomneighbors >= 3)
                       NcColor = QColor(0,0,255);






}
void  VT::setMColor(double distoff, int *rgb)
{

    int val = distoff/256;
  //  qDebug()<<val;
     if(val < 1)
        {
           //int val2= 256-distoff;
           rgb[0]=0; rgb[1]= distoff; rgb[2]= 255;
        }
    if(val == 1)
    {
        int val2= distoff - 256;
        rgb[0]=0; rgb[1]= 255; rgb[2]= 255-val2;
    }
   else if(val == 2)
    {
        int val2= distoff - 512;
        rgb[0]=val2; rgb[1]= 255; rgb[2]= 0;
    }
   else if(val == 3)
    {
        int val2= distoff - 768;
        rgb[0]=255; rgb[1]= 255-val2; rgb[2]= 0;
    }
  else  if(val == 4)
    {
        //int val2= distoff - 1024;
        rgb[0]=255; rgb[1]=0; rgb[2]= 0;
    }
}
double VT::interpColor(double minv, double maxv, double val)
{
    int fmin = 0;
    int fmax = 1024;

    return (0 + ( (fmax-fmin) / (maxv-minv) ) * (val-minv) );
}
