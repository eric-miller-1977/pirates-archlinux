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
//  NiMAXMaterialConverter inline

//---------------------------------------------------------------------------
inline NiMAXMaterialConverter::NiMAXMaterialConverter(TimeValue animStart,
                                                      TimeValue animEnd)
{
    m_animStart = animStart;
    m_animEnd = animEnd;
}

//---------------------------------------------------------------------------
inline bool NiMAXMaterialConverter::IsSceneTrans()
{
    return ms_bSceneIsTrans;
}
//---------------------------------------------------------------------------

inline void NiMAXMaterialConverter::Init()
{
    assert(!ms_bSceneIsTrans);
    
}
//---------------------------------------------------------------------------
inline void NiMAXMaterialConverter::Shutdown()
{
    ms_bSceneIsTrans = false;

    
    
}
//---------------------------------------------------------------------------
inline void NiMAXMaterialConverter::AssignFlipController(
    NiFlipController* pkFlipper, NiTexturingProperty* pkTex, 
    NiTexturingProperty::Map* pkMap)
{
    if (pkFlipper)
    {
        pkFlipper->SetTarget(pkTex);
        pkFlipper->SetAffectedMap(pkMap);
    }
}
//---------------------------------------------------------------------------
