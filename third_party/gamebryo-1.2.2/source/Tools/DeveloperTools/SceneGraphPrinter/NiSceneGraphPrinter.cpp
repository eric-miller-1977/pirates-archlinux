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
#include <NiMain.h>

bool NiSceneGraphPrinter::ms_bShowAppCulled = false;
bool NiSceneGraphPrinter::ms_bDropAppCulled = false;
bool NiSceneGraphPrinter::ms_bShowBoundingSpheres = false;
bool NiSceneGraphPrinter::ms_bShowMemoryAddress = false;
bool NiSceneGraphPrinter::ms_bShowProperties = false;
bool NiSceneGraphPrinter::ms_bShowTransforms = false;
bool NiSceneGraphPrinter::ms_bShowExtraData = false;
bool NiSceneGraphPrinter::ms_bShowGeometryData = false;
unsigned short NiSceneGraphPrinter::ms_usTabStop = 2;
unsigned int NiSceneGraphPrinter::ms_uiObjectCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiDepth = 0;

unsigned int NiSceneGraphPrinter::ms_uiTriShapeCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriShape_TriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriShape_LowTriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriShape_HighTriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriShape_ZeroTriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriStripsCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriStrips_TriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriStrips_LowTriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriStrips_HighTriCount = 0;
unsigned int NiSceneGraphPrinter::ms_uiTriStrips_ZeroTriCount = 0;

bool NiSceneGraphPrinter::ms_bFirstTriShape = true;
bool NiSceneGraphPrinter::ms_bFirstTriStrips = true;

std::ostream* NiSceneGraphPrinter::ms_pkOstr = &std::cout;

#define PRINT_INDENT(X) \
    { for (unsigned short i = 0; i < (X); i++) *ms_pkOstr << " "; }

//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintID(NiObject* pkObject, unsigned short usIndent)
{
    PRINT_INDENT(usIndent * ms_usTabStop);

    //
    // Print level
    //
    *ms_pkOstr << usIndent << " - ";

    //
    // Print type
    //
    *ms_pkOstr << pkObject->GetRTTI()->GetName();

    NiObjectNET *pNET = NiDynamicCast(NiObjectNET, pkObject);
    if (pNET != NULL)
    {
        //
        // Print name
        //
        *ms_pkOstr << ":<";
        
        if (pNET->GetName())
            *ms_pkOstr << pNET->GetName();
        
        *ms_pkOstr << ">";
    }

    if (ms_bShowMemoryAddress)
        *ms_pkOstr << " <0x" << pkObject << ">";

    *ms_pkOstr << std::endl;

    ms_uiObjectCount++;
    if (usIndent > ms_uiDepth)
        ms_uiDepth = usIndent;
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintAppCulled(NiObject* pkObject,
    unsigned short usIndent)
{
    if (! NiIsKindOf(NiAVObject, pkObject))
        return;

    if (((NiAVObject*)pkObject)->GetAppCulled())
    {
        PRINT_INDENT((usIndent + 2) * ms_usTabStop);
        *ms_pkOstr << "CULLED (including sub-tree) by Application" << std::endl;
    }
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintTransforms(NiObject* pkObject, 
    unsigned short usIndent)
{
    if (! NiIsKindOf(NiAVObject, pkObject))
        return;

    NiAVObject* pAV = (NiAVObject*)pkObject;
    NiPoint3 row;
    unsigned int i;

    for (i = 0; i < 3; i ++)
    {
        PRINT_INDENT((usIndent + 2) * ms_usTabStop);
        pAV->GetRotate().GetRow(i, row);
        *ms_pkOstr << "Rotate: <" << row.x << "," << row.y 
            << "," << row.z << ">" << std::endl;
    }
    
    PRINT_INDENT((usIndent + 2) * ms_usTabStop);
    *ms_pkOstr << "Translate: <" << pAV->GetTranslate().x
        << "," << pAV->GetTranslate().y << "," << pAV->GetTranslate().z << ">"
        << std::endl;

    PRINT_INDENT((usIndent + 2) * ms_usTabStop);
    *ms_pkOstr << "Scale: " << pAV->GetScale() << std::endl;
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintBoundingSpheres(NiObject* pkObject, 
    unsigned short usIndent)
{
    if (! NiIsKindOf(NiAVObject, pkObject))
        return;

    NiBound bound = ((NiAVObject*)pkObject)->GetWorldBound();
    PRINT_INDENT((usIndent + 2) * ms_usTabStop);
    *ms_pkOstr << "World Bound: C <" << bound.GetCenter().x << ","
        << bound.GetCenter().y << "," << bound.GetCenter().z 
        << ">, R " << bound.GetRadius() << std::endl;
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintProperties(NiObject* pkObject, 
    unsigned short usIndent)
{
    if (! NiIsKindOf(NiAVObject, pkObject))
        return;

    NiTListIterator kPos = ((NiAVObject*)pkObject)->GetPropertyList().
        GetHeadPos();

    while (kPos)
    {
        NiProperty* pkProp = ((NiAVObject*)pkObject)->GetPropertyList().
            GetNext(kPos);

        if (pkProp)
        {
            PRINT_INDENT((usIndent + 2) * ms_usTabStop);
            *ms_pkOstr << pkProp->GetRTTI()->GetName() << std::endl;
        }

    }
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintExtraData(NiObject* pkObject, unsigned short 
    usIndent)
{
    if (! NiIsKindOf(NiObjectNET, pkObject))
        return;

    NiObjectNET *pkObjectNET = (NiObjectNET *) pkObject;

    for (unsigned int i=0; i < pkObjectNET->GetExtraDataSize(); i++)
    {
        NiExtraData* pkData = pkObjectNET->GetExtraDataAt(i);

        PRINT_INDENT((usIndent + 2) * ms_usTabStop);
        *ms_pkOstr << pkData->GetRTTI()->GetName() << std::endl;
    }
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintGeometryData(NiObject* pkObject, 
    unsigned short usIndent)
{
    if (! NiIsKindOf(NiGeometry, pkObject))
        return;

    NiGeometry* pkGeometry = (NiGeometry*)pkObject;
    NiGeometryData* pkGeomData = pkGeometry->GetModelData();

    PRINT_INDENT((usIndent + 2) * ms_usTabStop);
    *ms_pkOstr << "NiGeometryData ";
    if (ms_bShowMemoryAddress)
        *ms_pkOstr << "<0x" << pkGeomData << "> ";

    if (pkGeometry->GetSkinInstance())
    {
        *ms_pkOstr << "SKINNED ";
    }
    else
    {
        *ms_pkOstr << "        ";
    }

    if (pkGeomData)
    {
        unsigned short usVertCount = pkGeomData->GetVertexCount();
        unsigned short usActiveVertCount = pkGeomData->GetActiveVertexCount();

        *ms_pkOstr << "Vertex Count: " << usVertCount << "(" << 
            usActiveVertCount << ")" << std::endl;

        PRINT_INDENT((usIndent + 2) * ms_usTabStop);

        if (pkGeomData->GetNormals())
            *ms_pkOstr << "NORMALS  ";
        else
            *ms_pkOstr << "         ";
        if (pkGeomData->GetColors())
            *ms_pkOstr << "COLORS   ";
        else
            *ms_pkOstr << "         ";
        if (pkGeomData->GetTextures())
        {
            *ms_pkOstr << "UVS (" <<
                pkGeomData->GetTextureSets() << ")";
        }
        *ms_pkOstr << std::endl;

        if (NiIsKindOf(NiTriBasedGeomData, pkGeomData))
        {
            NiTriBasedGeomData* pkTBGD = (NiTriBasedGeomData*)pkGeomData;

            unsigned short usTriCount = pkTBGD->GetTriangleCount();
            unsigned short usActiveTriCount = pkTBGD->GetActiveTriangleCount();

            PRINT_INDENT((usIndent + 2) * ms_usTabStop);
            *ms_pkOstr << "Triangle Count: " << usTriCount << 
                "(" << usActiveTriCount << ")" << std::endl;

            if (NiIsKindOf(NiTriShapeData, pkGeomData))
            {
                ms_uiTriShapeCount++;

                ms_uiTriShape_TriCount += usTriCount;
                if (ms_bFirstTriShape)
                {
                    ms_uiTriShape_LowTriCount = usTriCount;
                    ms_bFirstTriShape = false;
                }
                else if (usTriCount < ms_uiTriShape_LowTriCount)
                    ms_uiTriShape_LowTriCount = usTriCount;
                if (usTriCount > ms_uiTriShape_HighTriCount)
                    ms_uiTriShape_HighTriCount = usTriCount;
                if (usTriCount == 0)
                    ms_uiTriShape_ZeroTriCount++;
            }
            else if (NiIsKindOf(NiTriStripsData, pkGeomData))
            {
                ms_uiTriStripsCount++;

                ms_uiTriStrips_TriCount += usTriCount;
                if (ms_bFirstTriStrips)
                {
                    ms_uiTriStrips_LowTriCount = usTriCount;
                    ms_bFirstTriStrips = false;
                }
                else if (usTriCount < ms_uiTriStrips_LowTriCount)
                    ms_uiTriStrips_LowTriCount = usTriCount;
                if (usTriCount > ms_uiTriStrips_HighTriCount)
                    ms_uiTriStrips_HighTriCount = usTriCount;
                if (usTriCount == 0)
                    ms_uiTriStrips_ZeroTriCount++;
            }
        }
    }
    else
        *ms_pkOstr << std::endl;
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::RecursivePrint(NiObject* pkObject, unsigned short 
    usIndent)
{
    //
    // Print current node
    // 
    PrintID(pkObject, usIndent);

    if (ms_bShowAppCulled)
        PrintAppCulled(pkObject, usIndent);

    if (ms_bShowTransforms)
        PrintTransforms(pkObject, usIndent);

    if (ms_bShowBoundingSpheres)
        PrintBoundingSpheres(pkObject, usIndent);

    if (ms_bShowProperties)
        PrintProperties(pkObject, usIndent);

    if (ms_bShowExtraData)
        PrintExtraData(pkObject, usIndent);

    if (ms_bShowGeometryData)
        PrintGeometryData(pkObject, usIndent);

    if (NiIsKindOf(NiObjectNET, pkObject))
    {
        NiTimeController* pControl = 
            ((NiObjectNET *) pkObject)->GetControllers();

        for (/**/; pControl; pControl = pControl->GetNext())
            RecursivePrint(pControl, usIndent+1);
    }

    //  Don't print AppCulled subtree if ms_bDropAppCulled is true
    if (ms_bDropAppCulled && NiIsKindOf(NiAVObject, pkObject) &&
            ((NiAVObject*)pkObject)->GetAppCulled())
    {
        return;
    }

    if (NiIsKindOf(NiNode, pkObject))
    {
        NiNode* pNode = (NiNode*)pkObject;

        //
        // Iterate over all children
        //
        for (unsigned int i = 0; i < pNode->GetArrayCount(); i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);

            if (pChild)
                RecursivePrint(pChild, usIndent + 1);
        }
    }
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::SummaryPrint()
{
    *ms_pkOstr << "Total Object Count: " << ms_uiObjectCount 
        << ", Tree Depth: " << (ms_uiDepth + 1) << "\n\n";

    if (ms_bShowGeometryData)
        PrintTriSummary();

    InitStats();
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::PrintTriSummary()
{
    *ms_pkOstr << "TriShape:" << std::endl;
    *ms_pkOstr << "    Data objects = " << ms_uiTriShapeCount << std::endl;
    *ms_pkOstr << "    TriCount     = " << ms_uiTriShape_TriCount << 
        std::endl;
    *ms_pkOstr << "    Avg Ratio    = ";
    *ms_pkOstr << (((float)(ms_uiTriShape_TriCount) /
        (float)ms_uiObjectCount)) << std::endl;
    *ms_pkOstr << "    Low TriCount = " << ms_uiTriShape_LowTriCount << 
        std::endl;
    *ms_pkOstr << "    High TriCount= " << ms_uiTriShape_HighTriCount << 
        std::endl;
    *ms_pkOstr << "    Zero         = " << ms_uiTriShape_ZeroTriCount << 
        std::endl;
    *ms_pkOstr << "TriStrips:" << std::endl;
    *ms_pkOstr << "    Data objects = " << ms_uiTriStripsCount << std::endl;
    *ms_pkOstr << "    TriCount     = " << ms_uiTriStrips_TriCount << 
        std::endl;
    *ms_pkOstr << "    Avg Ratio    = ";
    *ms_pkOstr << (((float)(ms_uiTriStrips_TriCount) /
        (float)ms_uiObjectCount)) << std::endl;
    *ms_pkOstr << "    Low TriCount = " << ms_uiTriStrips_LowTriCount << 
        std::endl;
    *ms_pkOstr << "    High TriCount= " << ms_uiTriStrips_HighTriCount << 
        std::endl;
    *ms_pkOstr << "    Zero         = " << ms_uiTriStrips_ZeroTriCount << 
        std::endl;

}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::InitStats()
{
    // reset summary statistics
    ms_uiObjectCount = ms_uiDepth = ms_uiTriShapeCount = 
        ms_uiTriShape_TriCount = ms_uiTriShape_HighTriCount = 
        ms_uiTriShape_ZeroTriCount = ms_uiTriStripsCount = 
        ms_uiTriStrips_TriCount = ms_uiTriStrips_HighTriCount =
        ms_uiTriStrips_ZeroTriCount = 0;

    ms_uiTriShape_LowTriCount = ms_uiTriStrips_LowTriCount = 0;

    ms_bFirstTriShape = ms_bFirstTriStrips = true;
}

//---------------------------------------------------------------------------
void NiSceneGraphPrinter::OpenLog()
{
    if (ms_pkOstr == &std::cout)
    {
#if defined(_XBOX)
        ms_pkOstr = new std::ofstream("D:\\NiSceneGraph.txt", std::ios::app);
#else   //#if defined(_XBOX)
        ms_pkOstr = new std::ofstream("NiSceneGraph.txt", std::ios::app);
#endif  //#if defined(_XBOX)
    }

    InitStats();
}
//---------------------------------------------------------------------------
void NiSceneGraphPrinter::CloseLog()
{
    if (ms_pkOstr != &std::cout)
        delete ms_pkOstr;
    ms_pkOstr = &std::cout;
}
//---------------------------------------------------------------------------

