#include "writesavexml.h"

writeSaveXML::writeSaveXML(Layer *lay)
{
    mc = lay;

 }
bool writeSaveXML::writeFile(QIODevice *device)
{
     setDevice(device);
     setAutoFormatting(true);
     writeStartDocument();
     writeStartElement("LAYER");



     writeAttribute("Time",QString::number(mc->QHside.begin().value().getTime()));




     QHash<int,Atom>::Iterator it;
     for(it= mc->QHside.begin() ; it != mc->QHside.end(); it++)
     {

                 Atom *a = &it.value();
                 writeStartElement("Atom");
                 writeAttribute("Number",QString::number((a->getNumber())));
                 writeAttribute("Atomname",QString((a->getName())));
                 writeAttribute("Resname",QString(a->getResname()));
                 writeAttribute("ResNumber",QString::number(a->getResNumber()));
                 writeTextElement("X",QString::number((a->getX())));
                 writeTextElement("Y",QString::number(a->getY()));
                 writeTextElement("Z",QString::number(a->getZ()));
                 writeTextElement("Area",QString::number(a->getArea()));
                 writeTextElement("Thick",QString::number(a->getThick()));
                 writeEndElement();//Atom



            }

     writeEndElement();//Frame
     writeEndDocument();


return true;
}
