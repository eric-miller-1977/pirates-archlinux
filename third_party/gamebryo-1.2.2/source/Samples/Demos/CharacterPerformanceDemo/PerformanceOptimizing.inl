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
// PerformanceOptimizing inline functions
//---------------------------------------------------------------------------
inline PerformanceOptimizing::Demo::Demo() :
    m_fModelCurrentScaleFactor(1.0f), m_uiNumMeshes(0), m_uiNumModels(0),
    m_pkDemoModel(0), m_uiCurrentModel(0), 
    m_kMeshContainerCells(0.0f, 0.0f, 0.0f), m_bDynamicLighting(true)
{
}
//---------------------------------------------------------------------------
inline const NiPoint3& PerformanceOptimizing::GetCenter() const
{
    return m_spMeshContainer->GetWorldBound().GetCenter();
}
//---------------------------------------------------------------------------
inline DemoModel* PerformanceOptimizing::GetCurrentModel()
{
    return &m_kDemo.m_pkDemoModel[m_kDemo.m_uiCurrentModel];
}
//---------------------------------------------------------------------------
