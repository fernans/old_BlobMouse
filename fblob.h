#ifndef FBLOB_H_INCLUDED
#define FBLOB_H_INCLUDED

#include "cv.h"
#include "highgui.h"
#include <iostream>

#define FBLOB_MAXBLOBS  1000

class FBlob {
    public:
        FBlob();
        FBlob(unsigned long _x, unsigned long _y, unsigned long _area);
        unsigned long x,y,area;
};

class FBlober {
public:
    FBlober();
    ~FBlober();
    IplImage* GetThresholdedImage(IplImage* img);
    FBlob* FindBlobs(IplImage* img);

    CvScalar HSVmin, HSVmax;
    unsigned long minArea;

private:
    unsigned long acumX[FBLOB_MAXBLOBS], acumY[FBLOB_MAXBLOBS], acumArea[FBLOB_MAXBLOBS], equiv[FBLOB_MAXBLOBS];
    unsigned long* labels;
    unsigned long labels_size;
    IplImage* imgHSV;
    IplImage* imgThreshed;
};



#endif // FBLOB_H_INCLUDED
