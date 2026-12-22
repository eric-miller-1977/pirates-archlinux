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

#include "NiSceneGraphPrinter.h"

#include <NiAnimation.h>
#include <NiCollision.h>
#include <NiPortal.h>
#include <NiParticle.h>
#include <NiOldParticle.h>

char* gpcInFile = NULL;

//---------------------------------------------------------------------------
void PrintUsage()
{
    fputs(
        "Usage: sgp -in input_filename\n"
        "    [-ts integer_tabstop_width]\n"
        "    [-ac (show application culled status)]\n"
        "    [-bs (show bounding sphere data)]\n"
        "    [-mem (show memory address)]\n"
        "    [-prop (list object properties)]\n"
        "    [-trans (show transforms)]\n"
        "    [-extra (list extra data)]\n"
        "    [-geom (show geometry data)]\n\n", stderr);
}
//---------------------------------------------------------------------------
bool CheckArguments(int argc, char** argv)
{
    //
    // Command line argument checking 
    // 
    for (int i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-')
        {
            char* pc = argv[i];
            while (*pc)
            {
                *pc = tolower(*pc); 
                pc++;
            }
        }

        if (!strcmp("-in", argv[i]))
        {
            if ((i + 1) >= argc)
                return false;

            gpcInFile = new char[strlen(argv[i + 1]) + 1];
            if (gpcInFile == NULL)
                return false;
            strcpy(gpcInFile, argv[i + 1]);
            i++;
        }

        if (!strcmp("-ts", argv[i]))
        {
            if ((i + 1) >= argc)
                return false;

            int ts = atoi(argv[i + 1]);
            if (ts >= 0)
                NiSceneGraphPrinter::ms_usTabStop = ts;                
            i++;
        }

        if (!strcmp("-ac", argv[i]))
            NiSceneGraphPrinter::ms_bShowAppCulled = true;

        if (!strcmp("-bs", argv[i]))
            NiSceneGraphPrinter::ms_bShowBoundingSpheres = true;

        if (!strcmp("-mem", argv[i]))
            NiSceneGraphPrinter::ms_bShowMemoryAddress = true;

        if (!strcmp("-prop", argv[i]))
            NiSceneGraphPrinter::ms_bShowProperties = true;

        if (!strcmp("-trans", argv[i]))
            NiSceneGraphPrinter::ms_bShowTransforms = true;

        if (!strcmp("-extra", argv[i]))
            NiSceneGraphPrinter::ms_bShowExtraData = true;

        if (!strcmp("-geom", argv[i]))
            NiSceneGraphPrinter::ms_bShowGeometryData = true;
    }

    if (gpcInFile == NULL)
    {
        PrintUsage();
        return false;
    }
    
    return true;
}
//---------------------------------------------------------------------------
void Cleanup()
{
    delete[] gpcInFile;
}
//---------------------------------------------------------------------------
int Process(int argc, char** argv)
{
    if (!CheckArguments(argc, argv))
    {
        return 1;
    }

    //
    // Load nif file
    //
    NiStream kStream;

    if (!kStream.Load(gpcInFile))
    {
        fputs("Error loading stream.\n", stderr);
        return 1;
    }

    int iCount = kStream.GetObjectCount();
    
    if (iCount < 1) 
    {
        fputs("No top-level file objects.\n", stderr);
        return 0;
    }
    
    for (int i = 0; i < iCount; i++)
    {
        NiObject* pkObject = kStream.GetObjectAt(i);

        if (NiIsKindOf(NiAVObject, pkObject))
            ((NiAVObject*) pkObject)->Update(0.0f);

        NiSceneGraphPrinter::RecursivePrint(pkObject, 0);
    }

    puts("\n\n");
    puts(gpcInFile);
    unsigned int uiLength = strlen(gpcInFile);
    for (unsigned int ui = 0; ui < uiLength; ui++) 
    {
        putchar('-');
    }
    puts("\n");
    fflush(stdout);
    NiSceneGraphPrinter::SummaryPrint();

    return 0;

}
//---------------------------------------------------------------------------
int main(int argc, char** argv)
{
    NiInit();

    int iRetValue = Process(argc, argv);

    Cleanup();

    NiShutdown();

    return iRetValue;
}
//---------------------------------------------------------------------------
