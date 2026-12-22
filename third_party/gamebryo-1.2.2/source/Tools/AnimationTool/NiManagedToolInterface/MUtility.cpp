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

#include "stdafx.h"
#include "MUtility.h"
#include "MSceneObject.h"
#include <NiVersion.h>
#include "MFramework.h"

using namespace NiManagedToolInterface;
//---------------------------------------------------------------------------
float MUtility::GetCurrentTimeInSec()
{
    return NiGetCurrentTimeInSec();   
}
//---------------------------------------------------------------------------
String* MUtility::GetGamebryoVersion()
{
    return new String(GAMEBRYO_SDK_VERSION_STRING);
}
//---------------------------------------------------------------------------
int MUtility::GetVersionFromString(String* strVersion)
{
    const char* pcVersionString = MStringToCharPointer(strVersion);
    int iVersion = NiStream::GetVersionFromString(pcVersionString);
    MFreeCharPointer(pcVersionString);
    return iVersion;
}
//---------------------------------------------------------------------------
void MUtility::ScaleToFit(NiAVObject* pkObjToScale, NiAVObject* pkObjToMatch,
    float fPercentage, bool bAllowHiddenBoundsForToScale,
    bool bAllowHiddenBoundsForToMatch)
{
    if (pkObjToScale == NULL || pkObjToMatch == NULL)
        return;
    
    if (fPercentage <= 0.0f)
        return;

    float fTime = MFramework::Instance->Clock->CurrentTime;
    pkObjToMatch->Update(fTime);
    pkObjToScale->Update(fTime);

    NiBound kMatchBound;
    GetWorldBounds(pkObjToMatch, kMatchBound, bAllowHiddenBoundsForToMatch);
    NiBound kCurBound;
    GetWorldBounds(pkObjToScale, kCurBound, bAllowHiddenBoundsForToScale);

    float fTargetRadius = fPercentage * kMatchBound.GetRadius();
    float fScale = fTargetRadius / kCurBound.GetRadius();
    pkObjToScale->SetScale(fScale);
}
//---------------------------------------------------------------------------
void MUtility::GetWorldBounds(NiAVObject* pkObj, NiBound& kBound, 
    bool bAllowHiddenBounds)
{
    kBound.SetRadius(0.0f);

    if (!bAllowHiddenBounds && MSceneObject::IsToolOnlyObject(pkObj))
        return;

    if (!bAllowHiddenBounds && pkObj->GetAppCulled())
        return;

    if (NiIsKindOf(NiNode, pkObj))
    {
        GetWorldBoundsNode((NiNode*)pkObj, kBound, bAllowHiddenBounds);
    }
    else if (NiIsKindOf(NiTriBasedGeom, pkObj))
    {
        NiGeometry* pkGeom = (NiGeometry*) pkObj;
        NiPoint3* pkVerts = pkGeom->GetVertices();

        NiBound kChildBound;
        kChildBound.ComputeFromData(pkGeom->GetVertexCount(), pkVerts);

        NiSkinInstance* pkSkin = pkGeom->GetSkinInstance();
        if (pkSkin != NULL)
        {
            pkSkin->UpdateModelBound(kChildBound);
        }

        kBound.Update(kChildBound, pkGeom->GetWorldTransform());
    }
}
//---------------------------------------------------------------------------
void MUtility::GetWorldBoundsNode(NiNode* pkObj, NiBound& kBound, 
    bool bAllowHiddenBounds)
{
    NiBound kWorldBound;
    kWorldBound.SetRadius(0.0f);

    for (unsigned int i = 0; i < pkObj->GetArrayCount(); i++)
    {
        NiAVObject* pkChild = pkObj->GetAt(i);
        if (pkChild)
        {
            NiBound kChildBound;
            GetWorldBounds(pkChild, kChildBound, bAllowHiddenBounds);
            
            if (kChildBound.GetRadius() > 0.0f)
            {
                if (kWorldBound.GetRadius() == 0.0f)
                {
                    kWorldBound = kChildBound;
                }
                else
                {
                    kWorldBound.Merge(&kChildBound);
                }
            }
        }
    }

    kBound = kWorldBound;
}
//---------------------------------------------------------------------------
void MUtility::SetImageSubFolder(String* strPath)
{
    const char* pcPath = MStringToCharPointer(strPath);
    NiDevImageConverter::SetPlatformSpecificSubdirectory(pcPath);
    MFreeCharPointer(pcPath);
    
}
//---------------------------------------------------------------------------
