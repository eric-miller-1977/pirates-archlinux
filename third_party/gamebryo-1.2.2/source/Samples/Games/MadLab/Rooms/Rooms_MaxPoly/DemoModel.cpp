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
//---------------------------------------------------------------------------
#include "DemoModel.h"
#include "PerformanceOptimizing.h"

#include <NiAVObject.h>
#include <NiGeometry.h>

//---------------------------------------------------------------------------
DemoModel::~DemoModel()
{
    Terminate();
}
//---------------------------------------------------------------------------
void DemoModel::Terminate()
{
    m_spModel = 0;
}
//---------------------------------------------------------------------------
void DemoModel::InitializeModel(bool bDynamicLighting, bool bPrecache)
{
    m_spModel = 0;
    // copy model from original
    NiObjectPtr spObject = m_spOriginalModel->CreateDeepCopy();
    m_spModel = NiSmartPointerCast(NiAVObject, spObject);

    if (!bDynamicLighting)
        RemoveNormalsAndSetApplyReplace(m_spModel);

    // precache geometry
    if (bPrecache)
    {
        NiAVObject* pkAVObject = m_spModel;
        NiNode* pkNode = (NiNode*)pkAVObject;
        PerformanceOptimizing::ms_pfnPrecacheGeom(pkNode);
    }

}
//---------------------------------------------------------------------------
void DemoModel::RemoveNormalsAndSetApplyReplace(NiAVObject* pkObject)
{
    NiTexturingProperty* pkTP = (NiTexturingProperty*)pkObject->GetProperty(
        NiProperty::TEXTURING);
    if (pkTP)
        pkTP->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);

    NiGeometry* pkGeom = NiDynamicCast(NiGeometry, pkObject);
    if (pkGeom)
    {
        NiGeometryData* pkData = pkGeom->GetModelData();

        delete[] pkData->GetNormals();
        unsigned short usTextureSets = pkData->GetTextureSets();

        pkData->SetData(pkData->GetVertexCount(), pkData->GetVertices(),
            0, pkData->GetColors(), pkData->GetTextures(), usTextureSets,
            pkData->GetNormalBinormalTangentMethod());
    }
    else 
    {
        NiNode* pkNode = NiDynamicCast(NiNode, pkObject);
        if (pkNode)
        {
            for(unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                NiAVObject* pkChild = pkNode->GetAt(ui);
                if(pkChild)
                    RemoveNormalsAndSetApplyReplace(pkChild);
            }
        }
    }

}
//---------------------------------------------------------------------------
