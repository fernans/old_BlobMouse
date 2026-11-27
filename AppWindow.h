#ifndef APPWINDOW_H_INCLUDED
#define APPWINDOW_H_INCLUDED

//#include <FL/Fl.H>
//#include <FL/Fl_Window.H>
//#include <FL/Fl_Button.H>

#include <iostream>
#include <stdio.h>

//#include "cv.h"
//#include "highgui.h"



#include "config.h"

class AppWindow : public Fl_Window {
    public:
        AppWindow(const char*);
        ~AppWindow();

    static void callback(void* v);

    private:
        Fl_Button button;
        Config conf;
};

#endif // APPWINDOW_H_INCLUDED
