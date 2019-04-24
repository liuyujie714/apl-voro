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
void  VT::CalcColors(QColor rescolor,
                     double globalmaxarea,
                     double globalminarea,
                     double maxarea,
                     double minarea,
                     double globalmaxthick,
                     double globalminthick,
                     double maxthick,
                     double minthick,
                     bool useglobminArea,
                     bool useglobmaxArea,
                     bool useglobminThick,
                     bool useglobmaxThick)
{
    Residuecolor = rescolor;
    double atomarea = atom->getArea();
    double atomthick = atom->getThick();
    int atomneighbors = atom->getNeighbors();
    double maxareaintern,maxthickintern;
    double minareaintern,minthickintern;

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

  // Areacolor = Qt::green;
   if(atom->isProt())
      {
       Areacolor= Qt::white;
   }
   else{
       Areacolor = ColorGradients::colorAtValue(atomarea, minareaintern, maxareaintern);
     }

  Thickcolor = ColorGradients::colorAtValue(atomthick, minthickintern, maxthickintern);

  if (atom->isProt())
      NcColor= Qt::white;
  else {
      NcColor = ColorGradients::colorAtValue(atomneighbors, 3, 10);
  }

}
