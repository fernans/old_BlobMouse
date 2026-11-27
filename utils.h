
#include "FreeImage.h"

/**************************** SEND CURRENT CONFIG VALUES TO SHIVA **********************/
void swapCalibrate() {
    bCalibrando=!bCalibrando;
    std::cout << "Calibrando: " << (bCalibrando?"ON":"OFF") << std::endl;
    ShivaSendUserEvent("aiCalibrate","onSetCalibrate",(bCalibrando?1:0));
    if (bCalibrando) { //informar de la configuracion actual
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 0, (float)(conf.HSVmin.val[2]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 1, (float)(conf.minArea));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 2, (float)(conf.px[0]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 3, (float)(conf.py[0]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 4, (float)(conf.px[1]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 5, (float)(conf.py[1]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 6, (float)(conf.px[2]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 7, (float)(conf.py[2]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 8, (float)(conf.px[3]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 9, (float)(conf.py[3]));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 10, (float)(conf.camW));
        ShivaSendUserEvent("aiCalibrate", "onSetValue", 11, (float)(conf.camH));
    } else { //guardar la configuracion resultante
        imageInput=0;   //dejar de enviar imagen a shiva
        saveConfig(conf, "config.xml");
    }
}

/****************** APLICAR MASCARA A LA IMAGEN DE ENTRADA */
void applyMask(IplImage* orig, IplImage* mask) {
    if (orig==NULL || mask==NULL) return;
    char* porig= orig->imageData;
    char* pmask= mask->imageData;
    for (int y=0;y<orig->height;y++) {
        for (int x=0;x<orig->width;x++) {
            *porig=(*porig)-(*pmask);
            porig++; pmask++;
        }
        porig+=(orig->widthStep)-(orig->width);
        pmask+=(mask->widthStep)-(mask->width);
    }
}


/*************************** HOMOGRAFIAS **********************/
CvMat calcHomografia(double* h) {
    CvMat _h = cvMat(3, 3, CV_64F, h);

    vector<CvPoint2D32f> origin, dest;
    CvMat _origin, _dest;
    origin.resize(4);
    for (int i=0;i<4;i++) origin[i]=cvPoint2D32f(conf.px[i],conf.py[i]);
    dest.resize(4);
    dest[0]=cvPoint2D32f(0,0);
    dest[1]=cvPoint2D32f(1,0);
    dest[2]=cvPoint2D32f(0,1);
    dest[3]=cvPoint2D32f(1,1);
    _origin = cvMat(1, 4, CV_32FC2, &origin[0] );
    _dest = cvMat(1, 4, CV_32FC2, &dest[0] );

    if( !cvFindHomography( &_origin, &_dest, &_h, CV_RANSAC, 5 )) std::cout << "homography error!!" << std::endl;

    return _h;
}

void aplyHomografia(float &rX,float &rY, CvMat homo) {
    //aplica la homografia
        double* h=(double*)homo.data.db;
        double x = rX, y = rY;
        double Z = 1./(h[6]*x + h[7]*y + h[8]);
        double X = (h[0]*x + h[1]*y + h[2])*Z;
        double Y = (h[3]*x + h[4]*y + h[5])*Z;
        rX=X; rY=Y;
}


/******************************* SHIVA EVENT HOOKUPS *****************************/
void externSetCalibrate ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    swapCalibrate();
}

void externQuit ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    bRunning=false;
}

void externFullscreen ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    conf.fullscreen=!conf.fullscreen;
    if (conf.fullscreen) ShivaSetFullscreen();
    else ShivaSetWindowed(0,0,conf.viewW,conf.viewH);

}

void externImageInput ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    if ( _pArguments && ( _iArgumentCount == 1 ) ) {
        const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
        imageInput = pVariables[0].GetNumberValue();
        if (imageInput>2) imageInput=0;
    }
}

void externCalibrateUmbral ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    if ( _pArguments && ( _iArgumentCount == 1 ) ) {
        const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
        //((AppWindow*)_pUserData);
        //AppWindow* THIS=((AppWindow*)_pUserData);
        float newUmbral = pVariables[0].GetNumberValue();
        std::cout << "umbral: " << newUmbral << std::endl;
        conf.HSVmin.val[2]=(int)newUmbral;//=cvScalar(0,0,(int)newUmbral);
        blober.HSVmin=conf.HSVmin;
    }
}

void externCalibrateSize ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    if ( _pArguments && ( _iArgumentCount == 1 ) ) {
        const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
        //((AppWindow*)_pUserData);
        //AppWindow* THIS=((AppWindow*)_pUserData);
        float newSize = pVariables[0].GetNumberValue();
        std::cout << "size: " << newSize << std::endl;
        conf.minArea = (int)newSize;
        blober.minArea=conf.minArea;
    }
}

void externCalibratePoint ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    if ( _pArguments && ( _iArgumentCount == 3 ) ) {
        const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
        //((AppWindow*)_pUserData);
        //AppWindow* THIS=((AppWindow*)_pUserData);
        int point = pVariables[0].GetNumberValue();
        float x = pVariables[1].GetNumberValue();
        float y = pVariables[2].GetNumberValue();
        std::cout << "punto: " << point << " (" << x << ", " << y <<")" << std::endl;
        conf.px[point-1]=x;
        conf.py[point-1]=y;
        calcHomografia(homoDbl);
    }
}

void externSetFondo ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    if ( _pArguments && ( _iArgumentCount == 1 ) ) {
        const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
        std::string url=pVariables[0].GetStringValue();
        std::cout << "fondo: " << url << std::endl;
        unsigned int hFinal = S3DClient_GetPixelMapHandle("imagenFinal");
        FIBITMAP* fondo= FreeImage_Load(FIF_JPEG,url.c_str());
        FIBITMAP* bigFondo = FreeImage_Rescale(fondo, 1024, 1024, FILTER_BICUBIC);
        if (S3DClient_LockPixelMap(hFinal) && fondo && bigFondo) {
            unsigned int w = S3DClient_GetPixelMapWidth(hFinal);
            unsigned int h = S3DClient_GetPixelMapHeight(hFinal);
            unsigned char r,g,b,a;
            // Calculate the number of bytes per pixel (3 for 24-bit or 4 for 32-bit)
            int bytespp = FreeImage_GetLine(bigFondo) / FreeImage_GetWidth(bigFondo);
            for (unsigned int y=0;y<h;y++) {
                BYTE *bits = FreeImage_GetScanLine(bigFondo, y);
                for (unsigned int x=0;x<w;x++) {
                    S3DClient_SetPixelMapPixel(hFinal,x,y,bits[FI_RGBA_RED],bits[FI_RGBA_GREEN],bits[FI_RGBA_BLUE],255);
                    // jump to next pixel
                    bits += bytespp;
                    //S3DClient_SetPixelMapPixel(hFinal,x,y,255,255,255,255);
                }
            }
            //copiar imagen
            S3DClient_UnlockPixelMap(hFinal);
            FreeImage_Unload(bigFondo);
            FreeImage_Unload(fondo);
        }
    }
}

/************************ COPIAR COLOR+ALFA en FINAL *******************/
void aplicarAlfa() {
    unsigned int hColor=S3DClient_GetPixelMapHandle("imagenColor");
    unsigned int hAlfa=S3DClient_GetPixelMapHandle("imagenAlfa");
    unsigned int hFinal=S3DClient_GetPixelMapHandle("imagenFinal");
    if (S3DClient_LockPixelMap(hColor) && S3DClient_LockPixelMap(hAlfa) && S3DClient_LockPixelMap(hFinal)) {
        //copiar pixels
        unsigned int w = S3DClient_GetPixelMapWidth(hFinal);
        unsigned int h = S3DClient_GetPixelMapHeight(hFinal);
        unsigned char rc,gc,bc,ac;
        unsigned char ra,ga,ba,aa;
        for (unsigned int y=0;y<h;y++) {
            for (unsigned int x=0;x<w;x++) {
                //S3DClient_GetPixelMapPixel(hColor,x,y,&rc,&gc,&bc,&ac);
                //S3DClient_GetPixelMapPixel(hAlfa,x,y,&ra,&ga,&ba,&aa);
                //S3DClient_SetPixelMapPixel(hFinal,x,y,255,255,255,255);
                //S3DClient_SetPixelMapPixel(hFinal,x,y,rc,gc,bc,ra); //tomo el canal rojo de imagenAlfa... como alfa final
            }
        }
        S3DClient_UnlockPixelMap(hFinal);
        S3DClient_UnlockPixelMap(hAlfa);
        S3DClient_UnlockPixelMap(hColor);
    } else std::cout << "error en LockPixelMap" << std::endl;

}
