// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com

#include <NiApplication.h>
#include <NiTSet.h>

class NiPS2Console;
NiSmartPointer(NiTextureModeProperty);

class PS2MipMap : public NiApplication
{
public:
    PS2MipMap();
    virtual bool Initialize();
    virtual void Terminate();
    virtual void OnIdle();
    virtual void ProcessInput();

protected:
    // scene creation
    bool CreateScene();
    void ShowString(unsigned int uiX, unsigned int uiY, const char* pcString);

    char m_acLString[256];
    char m_acKString[256];
    char m_acZString[256];
    char m_acLODString[256];
    NiTexturingPropertyPtr m_spTexProp;
    int m_iConsole;
};
