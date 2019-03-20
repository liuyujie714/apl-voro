#ifndef WRITESAVEXML_H
#define WRITESAVEXML_H
#include <QXmlStreamWriter>
#include "coredata/core.h"

/**
 * @brief
 *
 */
/*!
 \brief

*/
class writeSaveXML :public QXmlStreamWriter
{
public:
/**
 * @brief
 *
 * @param lay
 */
/*!
 \brief

 \param lay
*/
    writeSaveXML(Layer *lay);
    /**
     * @brief
     *
     * @param device
     * @return bool
     */
    /*!
     \brief

     \param device
     \return bool
    */
    bool writeFile(QIODevice *device);
private:
    Layer *mc; /**< TODO */ /*!< TODO */
    QString thefile; /**< TODO */ /*!< TODO */
    int num; /**< TODO */ /*!< TODO */
};

#endif // WRITESAVEXML_H
