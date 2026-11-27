#include "config.h"

#include "tinyxml/tinyxml.h"

void initConfig(Config &conf) {
    conf.stkPack="none.stk";
    conf.stkStartup="S3DStartup.stk";
//    conf.HSVmin=cvScalar(0,0,0); // brillo min
//    conf.HSVmax=cvScalar(255,255,255); // brillo max
    conf.minArea=30;
    conf.camNumber=0;
    conf.camW=640;
    conf.camH=480;
    conf.camFPS=30;
    conf.viewW=640;
    conf.viewH=480;
    conf.px[0]=0; conf.py[0]=0;
    conf.px[1]=1; conf.py[1]=0;
    conf.px[2]=0; conf.py[2]=1;
    conf.px[3]=1; conf.py[3]=1;
//    conf.mascara = cvCreateImage(cvSize(conf.camW, conf.camH), 8, 3);
    conf.fullscreen = false;
}

// ********************* LOAD CONFIG FROM XML
void loadConfig(Config &conf, std::string file) {
    TiXmlDocument doc(file.c_str());
	bool loadOkay = doc.LoadFile();
	if (loadOkay)
	{
	    TiXmlElement* root = doc.RootElement(); // <config />
	    std::string name;
	    std::string sValue;
	    int nValue;
	    float fValue;

	    for (TiXmlElement* current=root->FirstChildElement();current;current=current->NextSiblingElement()) {
            // para cada nodo
            std::string name = current->ValueStr();
            if (name=="stk") {
                if ((current->QueryStringAttribute("pack", &sValue))==TIXML_SUCCESS) conf.stkPack=sValue;
                if ((current->QueryStringAttribute("startup", &sValue))==TIXML_SUCCESS) conf.stkStartup=sValue;
            } else if (name=="camara") {
                if ((current->QueryIntAttribute("id", &nValue))==TIXML_SUCCESS) conf.camNumber=nValue;
                if ((current->QueryIntAttribute("width", &nValue))==TIXML_SUCCESS) conf.camW=nValue;
                if ((current->QueryIntAttribute("height", &nValue))==TIXML_SUCCESS) conf.camH=nValue;
                if ((current->QueryIntAttribute("fps", &nValue))==TIXML_SUCCESS) conf.camFPS=nValue;
            } else if (name=="blob") {
/*
                if ((current->QueryIntAttribute("area", &nValue))==TIXML_SUCCESS) conf.minArea=nValue;
                if ((current->QueryIntAttribute("Hmin", &nValue))==TIXML_SUCCESS) conf.HSVmin.val[0]=nValue;
                if ((current->QueryIntAttribute("Hmax", &nValue))==TIXML_SUCCESS) conf.HSVmax.val[0]=nValue;
                if ((current->QueryIntAttribute("Smin", &nValue))==TIXML_SUCCESS) conf.HSVmin.val[1]=nValue;
                if ((current->QueryIntAttribute("Smax", &nValue))==TIXML_SUCCESS) conf.HSVmax.val[1]=nValue;
                if ((current->QueryIntAttribute("Vmin", &nValue))==TIXML_SUCCESS) conf.HSVmin.val[2]=nValue;
                if ((current->QueryIntAttribute("Vmax", &nValue))==TIXML_SUCCESS) conf.HSVmax.val[2]=nValue;
//*/
            } else if (name=="vista") {
                if ((current->QueryStringAttribute("fullscreen", &sValue))==TIXML_SUCCESS) conf.fullscreen=(sValue=="true");
                if ((current->QueryIntAttribute("width", &nValue))==TIXML_SUCCESS) conf.viewW=nValue;
                if ((current->QueryIntAttribute("height", &nValue))==TIXML_SUCCESS) conf.viewH=nValue;
            } else if (name=="calibracion") {
                if ((current->QueryFloatAttribute("p1x", &fValue))==TIXML_SUCCESS) conf.px[0]=fValue;
                if ((current->QueryFloatAttribute("p1y", &fValue))==TIXML_SUCCESS) conf.py[0]=fValue;
                if ((current->QueryFloatAttribute("p2x", &fValue))==TIXML_SUCCESS) conf.px[1]=fValue;
                if ((current->QueryFloatAttribute("p2y", &fValue))==TIXML_SUCCESS) conf.py[1]=fValue;
                if ((current->QueryFloatAttribute("p3x", &fValue))==TIXML_SUCCESS) conf.px[2]=fValue;
                if ((current->QueryFloatAttribute("p3y", &fValue))==TIXML_SUCCESS) conf.py[2]=fValue;
                if ((current->QueryFloatAttribute("p4x", &fValue))==TIXML_SUCCESS) conf.px[3]=fValue;
                if ((current->QueryFloatAttribute("p4y", &fValue))==TIXML_SUCCESS) conf.py[3]=fValue;
            } else if (name=="mascara") {
                std::cout << "Nodo 'mascara' reconocido, pero ignorado." << std::endl;
                if ((current->QueryStringAttribute("url", &sValue))==TIXML_SUCCESS) conf.mascaraUrl=sValue;
            }
	    }
	} else std::cout << "Error abriendo el archivo XML!" << std::endl;
}

// ********************* LOAD CONFIG FROM XML
void saveConfig(Config &conf, std::string file) {
    TiXmlDocument doc;

    	// Make xml: <?xml ..><Hello>World</Hello>

	TiXmlElement *root = new TiXmlElement( "config" );

	TiXmlElement *stk = new TiXmlElement( "stk" );
	stk->SetAttribute("pack",conf.stkPack);
	stk->SetAttribute("startup",conf.stkStartup);
    root->LinkEndChild( stk );

    TiXmlElement *mascara = new TiXmlElement( "mascara" );
    mascara->SetAttribute("url",conf.mascaraUrl);
    root->LinkEndChild( mascara );

    TiXmlElement *camara = new TiXmlElement( "camara" );
    camara->SetAttribute( "id", conf.camNumber);
    camara->SetAttribute( "width", conf.camW );
    camara->SetAttribute( "height", conf.camH );
    camara->SetAttribute( "fps", conf.camFPS );
    root->LinkEndChild( camara );
/*
    TiXmlElement *blob = new TiXmlElement( "blob" );
    blob->SetAttribute( "area", conf.minArea );
    blob->SetAttribute( "Hmin", conf.HSVmin.val[0] );
    blob->SetAttribute( "Hmax", conf.HSVmax.val[0] );
    blob->SetAttribute( "Smin", conf.HSVmin.val[1] );
    blob->SetAttribute( "Smax", conf.HSVmax.val[1] );
    blob->SetAttribute( "Vmin", conf.HSVmin.val[2] );
    blob->SetAttribute( "Vmax", conf.HSVmax.val[2] );
    root->LinkEndChild( blob );
//*/
    TiXmlElement *vista = new TiXmlElement( "vista" );
    vista->SetAttribute( "fullscreen", ((conf.fullscreen)?"true":"false") );
    vista->SetAttribute( "width", conf.viewW );
    vista->SetAttribute( "height", conf.viewH );
    root->LinkEndChild( vista );

    TiXmlElement *calibracion = new TiXmlElement( "calibracion" );
    calibracion->SetDoubleAttribute( "p1x", conf.px[0] );
    calibracion->SetDoubleAttribute( "p1y", conf.py[0] );
    calibracion->SetDoubleAttribute( "p2x", conf.px[1] );
    calibracion->SetDoubleAttribute( "p2y", conf.py[1] );
    calibracion->SetDoubleAttribute( "p3x", conf.px[2] );
    calibracion->SetDoubleAttribute( "p3y", conf.py[2] );
    calibracion->SetDoubleAttribute( "p4x", conf.px[3] );
    calibracion->SetDoubleAttribute( "p4y", conf.py[3] );
    root->LinkEndChild( calibracion );

    doc.LinkEndChild( root );
    doc.SaveFile(file);
}
