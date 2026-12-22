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
#include <iostream>

#include <NiMain.h>
#include <NiAnimation.h>
#include <NiCollision.h>
#include <NiExportPlatformGeometry.h>
#include <NiOldParticle.h>
#include <NiOldParticleConversion.h>
#include <NiParticle.h>
#include <NiPortal.h>

//---------------------------------------------------------------------------
int Convert(const char* pcInFile, const char* pcOutFile)
{
    NiStream kStream;

    std::cerr << pcInFile << " -> " << pcOutFile << std::endl;

    if (!kStream.Load(pcInFile))
    {
        std::cerr << "NiStream::Load(\"" << pcInFile << "\") failed."
            << std::endl;
        return 1;
    }

    if (!kStream.Save(pcOutFile))
    {
        std::cerr << "NiStream::Save(\"" << pcOutFile << "\") failed."
            << std::endl;
        return 1;
    }

    return 0;
}

//---------------------------------------------------------------------------
int main(int argc, char *argv[])
{
    if (argc != 2 && argc != 3)
    {
        std::cerr << "usage:  NifConvert infile [outfile]" << std::endl;
        return 1;
    }

    NiInit();

    const char* pcInFile = argv[1];
    const char* pcOutFile = argv[(argc == 2) ? 1 : 2];

    int iConvert = Convert(pcInFile, pcOutFile);

    NiShutdown();

    return iConvert;
}
