#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

#include <iostream>
#include <stdio.h>

//#include "cv.h"

// Configuracion del sistema

typedef struct {
//    CvScalar HSVmin, HSVmax;
    unsigned int minArea;
    int camNumber;
    int camW, camH, camFPS;
    int viewW, viewH;
    float px[4], py[4];
    std::string mascaraUrl;
//    IplImage* mascara;
    std::string stkPack;
    std::string stkStartup;
    bool fullscreen;
} Config;


// ***************** CONFIGURACION POR DEFECTO
void initConfig(Config &conf);
void loadConfig(Config &conf, std::string file);
void saveConfig(Config &conf, std::string file);

#endif // CONFIG_H_INCLUDED
