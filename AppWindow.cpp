#include "AppWindow.h"

//#include "ShivaUtil.h"

AppWindow::AppWindow(const char* label=0) : Fl_Window(300,180,label),
    button(20,40,260,100,"Calibrate")
{
  button.box (FL_UP_BOX);
  button.labelsize (36);
  button.labelfont (FL_BOLD+FL_ITALIC);
  button.labeltype (FL_SHADOW_LABEL);

    initConfig(conf);
    loadConfig(conf, "config.xml");

    //InitFLTK();
    //InitShiva();
    //InitAR();

    Fl::add_timeout(1.0, callback, (void*)this);
}

AppWindow::~AppWindow() {
    //EndShiva();
    //EndAR();
}

void AppWindow::callback(void* v) {
      AppWindow* THIS=((AppWindow*)v);
      //THIS->UpdateAR();
      //THIS->PaintShiva();
      Fl::repeat_timeout(1/30, callback, v);
}
