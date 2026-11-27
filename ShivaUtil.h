#ifndef SHIVAUTIL_H_INCLUDED
#define SHIVAUTIL_H_INCLUDED

#include "S3DClient/S3DClient_Wrapper.h"
#include "S3DX/S3DXAIVariable.h"

void ShivaInit() {
    if ( S3DClient_LoadDLL ( ) ) {
        if (S3DClient_Init ( "." )) {
            S3DClient_SetFullscreen( false ) ;
            //S3DClient_SetClientType( S3DClient_Type_StandAlone ) ;
            S3DClient_SetClientType( S3DClient_Type_Embedded );
            //S3DClient_InstallCurrentUserEventHook( "TEST_SDK", "onMouseMove", MyMouseMoveCallback, NULL );
            std::cout << "Shiva DLL instalada\n";
            S3DClient_SetGraphicContainer( NULL, 0,0, 320,240);
            S3DClient_SetInputContainer( NULL, 0,0, 320,240);
        } else std::cout << "Error shivaINIT\n";
    } else std::cout << "Error shivaDLL\n";
}

void ShivaEnd() {
    // -SHIVA- desinstalar DLL
    S3DClient_Shutdown  ( ) ;
    S3DClient_FreeDLL   ( ) ;
}

void ShivaLoadPack(std::string startup="S3DStartup.stk", std::string pack="main.stk") {
     //S3DClient_LoadPack( "file://S3DStartup.stk","file://main.stk", NULL); // "file://TEST_SDK.stk", NULL);
     S3DClient_LoadPack( ("file://"+startup).c_str(),("file://"+pack).c_str(), NULL); // "file://TEST_SDK.stk", NULL);
}

/*
void ShivaSendUserEvent(std::string ai="aiMain", std::string event="onSetId", int value=0) {
    int nArguments=1;
    S3DX::AIVariable aArguments[nArguments] ;
    aArguments[0].SetNumberValue( value );
    S3DClient_SendEventToCurrentUser(ai.c_str(),event.c_str(),nArguments,(const void *)aArguments);
}
//*/

void ShivaSendUserEvent(std::string ai="aiMain", std::string event="onSetPos", float x=0, float y=0) {
    int nArguments=2;
    S3DX::AIVariable aArguments[nArguments];
    aArguments[0].SetNumberValue( x );
    aArguments[1].SetNumberValue( y );
    S3DClient_SendEventToCurrentUser(ai.c_str(), event.c_str(), nArguments,aArguments);
}

void ShivaGetUserEvent(std::string ai="aiMain", std::string event="onQuit", S3DClient_EventHookCallback callback=NULL, void* userObject=NULL) {
    S3DClient_InstallCurrentUserEventHook( ai.c_str(), event.c_str(), callback, userObject );
}

/* CALLBACK PROTOTYPE
void MyQuitCallback ( unsigned char _iArgumentCount, const void *_pArguments, void *_pUserData )
{
    //if ( _pArguments && ( _iArgumentCount == 10 ) )
    //const S3DX::AIVariable *pVariables = (const S3DX::AIVariable *)_pArguments ;
    //((AppWindow*)_pUserData);
    //AppWindow* THIS=((AppWindow*)_pUserData);
}
//*/

void ShivaSetFullscreen(int x=0, int y=0, int w=640, int h=480) {
    S3DClient_SetFullscreen( true ) ;
    S3DClient_SetGraphicContainer(NULL, x, y, x+w, y+h);
    S3DClient_SetInputContainer(NULL, x, y, x+w, y+h);
}

void ShivaSetWindowed(int x, int y, int w, int h) {
    //HWND hWnd=(HWND)this->Shiva->GetHWND();
    S3DClient_SetFullscreen( false );
    S3DClient_SetGraphicContainer(NULL, x, y, x+w, y+h);
    S3DClient_SetInputContainer(NULL, x, y, x+w, y+h);
}

void ShivaPaint()
{
    S3DClient_RunOneFrame();
}


#endif // SHIVAUTIL_H_INCLUDED
