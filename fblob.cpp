#include "fblob.h"
#include <exception>

FBlober::FBlober() {
    minArea=30;
    labels=NULL;
    imgHSV=NULL;
    imgThreshed=NULL;
    std::cout << "FBlobler created" << std::endl;
}

FBlober::~FBlober() {
    if (labels!=NULL) delete labels;//cvReleaseImage(&labels);
    if (imgHSV!=NULL) cvReleaseImage(&imgHSV);
    if (imgThreshed!=NULL) cvReleaseImage(&imgThreshed);
    std::cout << "FBlober deleted" << std::endl;
}

IplImage* FBlober::GetThresholdedImage(IplImage* img)
{
    // Convert the image into an HSV image
    if (imgHSV==NULL) imgHSV = cvCreateImage(cvGetSize(img), 8, 3);
    cvCvtColor(img, imgHSV, CV_BGR2HSV);

    if (imgThreshed==NULL) imgThreshed = cvCreateImage(cvGetSize(img), 8, 1);
    cvInRangeS(imgHSV, HSVmin, HSVmax, imgThreshed);
    //cvInRangeS(img, cvScalar(0,0,128), cvScalar(255,255,255), imgThreshed);

    return imgThreshed;
}

FBlob* FBlober::FindBlobs(IplImage* img) {    //busca blobs, distintos de 0
    if (img->nChannels!=1) return NULL;    //obligado 1 solo canal (escala de grises)

    // reset contadores
    for (long i=0;i<FBLOB_MAXBLOBS;i++) {
        acumX[i]=0;
        acumY[i]=0;
        acumArea[i]=0;
        equiv[i]=i;
    }
    //reset imagen/tabla con etiquetas asignadas
    if (labels==NULL) {
        labels_size = img->height*img->width;
        labels = new unsigned long[labels_size];
    } else {
        for (unsigned long t=0;t<labels_size;t++) labels[t]=0;
    }

    //punteros a pixeles/etiquetas
    char* current;  //pixel a examinar
    char* izquierdo;    // pixel izquierdo
    char* arriba;       // pixel fila superior
    unsigned long* lcurrent;    //etiqueta en posicion actual
    unsigned int lizq;          //etiqueta en pixel izquierdo
    unsigned int lup;           //etiqueta en pixel fila superior
    unsigned int currentLabel=1;    // proxima etiqueta nueva a utilizar

    //me salto la primera (y ultima linea)
    // y la primera (y ultima) columna
    for (int i=1;i<(img->height)-1;i++) {   // para todas las filas (excepto fila 0, y ultima)
        current=img->imageData+(img->widthStep*i)+1;    //apunta al pixel inicial
        izquierdo=current-1;                            //apunta al pixel izquierdo
        arriba=current-img->widthStep;                  //apunta al pixel fila superior
        for (int j=1;j<(img->width-1);j++) { // para todas las columnas (excepto columna 0, y ultima)
            if (*current) { //la imagen tiene valor
                // get top & left labels
                lcurrent = (unsigned long *)(labels+(img->width*i)+j);  //apunta a etiqueta en posicion actual
                lizq = equiv[*(lcurrent-1)];                // etiqueta pixel izquierdo
                lup = equiv[*(lcurrent-img->width)];        // etiqueta pixel fila superior

                if (lizq==0 && lup==0) { // nueva etiqueta
                    *lcurrent=currentLabel;
                    currentLabel++;
                    if (currentLabel>=FBLOB_MAXBLOBS) currentLabel=FBLOB_MAXBLOBS-1;
                } else { // etiqueta adyacente existen (?cual)
                    if (lizq==0) { // (si no ex izquierda) tomar etiqueta de arriba
                        *lcurrent=lup;
                    } else if (lup==0) { //si no ex. superior) tomar etiqueta de izquierda
                        *lcurrent=lizq;
                    } else { //ambos con etiqueta
                        if (lizq==lup) {// iguales (tomar una cualquiera, izquierda)
                            *lcurrent=lizq;
                        } else {// ambos con etiquetas distintas, tomar la menor, y anotar equivalencia
                            if (lizq<lup) {
                                *lcurrent=lizq;
                                equiv[lup]=equiv[lizq];
                            } else {
                                *lcurrent=lup;
                                equiv[lizq]=equiv[lup];
                            }
                        }//fin ambos con etiquetas
                    } //fin cascada de comprobaciones
                } // fin etiqueda adyacente
                // acumular momentos
                acumX[equiv[*lcurrent]]+=j;
                acumY[equiv[*lcurrent]]+=i;
                acumArea[equiv[*lcurrent]]++;
            }// fin la imagen tiene valor
            //avanzar punteros de imagen
            current++;
            izquierdo++;
            arriba++;
        } // fin columna (j)
    } // fin filas (i)
    //sumar equivalencias
    for (unsigned long e=0;e<currentLabel;e++) { //solo hasta numeroEtiquetas usadas
        if (equiv[e]!=e) { //solo si no equivale a si mismo
            acumArea[equiv[e]]+=acumArea[e]; acumArea[e]=0;
            acumX[equiv[e]]+=acumX[e]; acumX[e]=0;
            acumY[equiv[e]]+=acumY[e]; acumY[e]=0;
        }
    }

    //filtrar blobs por area (y buscar el mejor)
    int numBlobs=0;
    unsigned long bestArea=0;
    unsigned int bestBlob=0;

    for (unsigned int e=0;e<currentLabel;e++) {
        if (acumArea[e]>minArea) {
            numBlobs++;
            if (acumArea[e]>bestArea || bestBlob==0) {
                bestArea=acumArea[e];
                bestBlob=e;
            }
        }
    }

    //devolver el mejor, si lo hay
    if (numBlobs>0) {
        unsigned long bx=acumX[bestBlob]/bestArea;
        unsigned long by=acumY[bestBlob]/bestArea;
        return new FBlob(bx,by,bestArea);
    }

    //no hay blobs, que pasen el filtro de area
    return NULL;
}


FBlob::FBlob() {
};

FBlob::FBlob(unsigned long _x, unsigned long _y, unsigned long _area) {
    x=_x;
    y=_y;
    area=_area;
}
