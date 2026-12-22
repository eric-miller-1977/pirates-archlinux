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
//  NiMatrix3 inline functions

//---------------------------------------------------------------------------
// The following macros are supplied only because the Visual C++ optimizer
// does a poor job in many situations of inlining the matrix operations.  The
// input parameters should be single identifiers (to avoid side effects by
// the textual substitution).

#define NiMatrixTimesPoint(result,mat,pt) { result = mat * pt; }
#define NiMatrixTimesPointPlusPoint(result,mat,pt0,pt1) \
    { result = mat*pt0+pt1; }
#define NiPointTimesMatrix(result,pt,mat) { result = pt * mat; }

//---------------------------------------------------------------------------
inline NiMatrix3::NiMatrix3( )
{
#ifdef USEQUAD
    // We only need to initialize w to 0, but MakeZero is faster than SetW.
    m_pEntry[0].MakeZero();
    m_pEntry[1].MakeZero();
    m_pEntry[2].MakeZero();
#else
    m_pEntry[0].SetW(0.0f);
    m_pEntry[1].SetW(0.0f);
    m_pEntry[2].SetW(0.0f);
#endif
}
//---------------------------------------------------------------------------
//  Row access functions
inline void NiMatrix3::GetRow( unsigned int uiRow, NiPoint3& row ) const
{
    GetRow(uiRow, row.x, row.y, row.z);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetRow( unsigned int uiRow, const NiPoint3& row )
{
    SetRow(uiRow, row.x, row.y, row.z);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::GetRow( unsigned int uiRow, float& f0, float& f1, 
    float& f2 ) const
{
    assert(uiRow <= 2);

#ifdef USEQUAD
    switch (uiRow)
    {
        case 0:
            f0 = m_pEntry[0].X();
            f1 = m_pEntry[1].X();
            f2 = m_pEntry[2].X();
            break;
        case 1:
            f0 = m_pEntry[0].Y();
            f1 = m_pEntry[1].Y();
            f2 = m_pEntry[2].Y();
            break;
        default:
            f0 = m_pEntry[0].Z();
            f1 = m_pEntry[1].Z();
            f2 = m_pEntry[2].Z();
            break;
    }
#else
    f0 = m_pEntry[0].m_afPt[uiRow];
    f1 = m_pEntry[1].m_afPt[uiRow];
    f2 = m_pEntry[2].m_afPt[uiRow];
#endif
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetRow( unsigned int uiRow, float f0, float f1, 
    float f2 )
{
    assert(uiRow <= 2);

#ifdef USEQUAD
    switch (uiRow)
    {
        case 0:
            m_pEntry[0].SetX(f0);
            m_pEntry[1].SetX(f1);
            m_pEntry[2].SetX(f2);
            break;
        case 1:
            m_pEntry[0].SetY(f0);
            m_pEntry[1].SetY(f1);
            m_pEntry[2].SetY(f2);
            break;
        default:
            m_pEntry[0].SetZ(f0);
            m_pEntry[1].SetZ(f1);
            m_pEntry[2].SetZ(f2);
            break;
    }
#else
    m_pEntry[0].m_afPt[uiRow] = f0;
    m_pEntry[1].m_afPt[uiRow] = f1;
    m_pEntry[2].m_afPt[uiRow] = f2;
#endif
}
//---------------------------------------------------------------------------
inline void NiMatrix3::GetRow( unsigned int uiRow, float* pRow ) const
{
    GetRow(uiRow, pRow[0], pRow[1], pRow[2]);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetRow( unsigned int uiRow, const float* pRow )
{
    SetRow(uiRow, pRow[0], pRow[1], pRow[2]);
}

//---------------------------------------------------------------------------
//  Column access functions
inline void NiMatrix3::GetCol( unsigned int uiCol, NiPoint3& col ) const
{
    GetCol(uiCol, col.x, col.y, col.z);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetCol( unsigned int uiCol, const NiPoint3& col )
{
    SetCol(uiCol, col.x, col.y, col.z);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::GetCol( unsigned int uiCol, float& f0, float& f1, 
    float& f2 ) const
{
    assert( uiCol <= 2 );

    f0 = m_pEntry[uiCol].X();
    f1 = m_pEntry[uiCol].Y();
    f2 = m_pEntry[uiCol].Z();
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetCol( unsigned int uiCol, float f0, float f1, 
    float f2 )
{
    assert( uiCol <= 2 );

    m_pEntry[uiCol].SetVector(f0, f1, f2);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::GetCol( unsigned int uiCol, float* pCol ) const
{
    GetCol(uiCol, pCol[0], pCol[1], pCol[2]);
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetCol( unsigned int uiCol, const float* pCol )
{
    SetCol(uiCol, pCol[0], pCol[1], pCol[2]);
}

//---------------------------------------------------------------------------
//  Entry access functions
inline float NiMatrix3::GetEntry( unsigned int uiRow, 
    unsigned int uiCol ) const
{
    assert(uiCol <= 2 && uiRow <= 2);

#ifdef USEQUAD
    switch (uiRow)
    {
        case 0:
            return m_pEntry[uiCol].X();
            break;
        case 1:
            return m_pEntry[uiCol].Y();
            break;
        default:
            return m_pEntry[uiCol].Z();
            break;
    }
#else
    return m_pEntry[uiCol].m_afPt[uiRow];
#endif
}
//---------------------------------------------------------------------------
inline void NiMatrix3::SetEntry( unsigned int uiRow, unsigned int uiCol, 
    float fEntry )
{
    assert(uiCol <= 2 && uiRow <= 2);

#ifdef USEQUAD
    switch (uiRow)
    {
        case 0:
            m_pEntry[uiCol].SetX(fEntry);
            break;
        case 1:
            m_pEntry[uiCol].SetY(fEntry);
            break;
        default:
            m_pEntry[uiCol].SetZ(fEntry);
            assert(uiRow == 2);
            break;
    }
#else
    m_pEntry[uiCol].m_afPt[uiRow] = fEntry;
#endif
}
//---------------------------------------------------------------------------
inline void NiMatrix3::MakeZero ()
{
    m_pEntry[0].MakeZero();
    m_pEntry[1].MakeZero();
    m_pEntry[2].MakeZero();
}
//---------------------------------------------------------------------------
inline void NiMatrix3::MakeRotation (float fAngle, const NiPoint3& axis)
{
    MakeRotation(fAngle,axis.x,axis.y,axis.z);
}
//---------------------------------------------------------------------------
