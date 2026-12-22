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
    delete m_pkAM;
    m_pkAM = 0;
    delete[] m_pkECArray;
    m_pkECArray = 0;
    m_uiNumCodes = 0;
}
//---------------------------------------------------------------------------
