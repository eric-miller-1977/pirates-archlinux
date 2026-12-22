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
inline void CollisionTestStatic::Translate(NiAVObject* pkObject, 
    const NiPoint3& kAxis, float fSpeed)
{
    const char* pcName = pkObject->GetName();
    if (strstr(pcName,"Bip0"))
    {
        // Bipeds have extra rotation and on different coord. axis.
        NiPoint3 kAxis2;
        kAxis2.x = kAxis.x;
        kAxis2.y = kAxis.z;
        kAxis2.z = -kAxis.y;
        //pkObject->SetTranslate(pkObject->GetTranslate() + kAxis2 * fSpeed);
        pkObject->GetParent()->SetTranslate(pkObject->GetParent()->GetTranslate() + kAxis2 * fSpeed);

        pkObject->GetParent()->UpdateSelected(m_fAccumTime);
    }
    else
    {
        pkObject->SetTranslate(pkObject->GetTranslate() + kAxis * fSpeed);
        pkObject->UpdateSelected(m_fAccumTime);
    }
}
//---------------------------------------------------------------------------
inline void CollisionTestStatic::RotateX(NiAVObject* pkObject, 
    NiMatrix3& kMatrix, float fSpeed)
{
    kMatrix.MakeXRotation(fSpeed);
    pkObject->SetRotate(pkObject->GetRotate() * kMatrix);
    pkObject->UpdateSelected(m_fAccumTime);
}
//---------------------------------------------------------------------------
inline void CollisionTestStatic::RotateY(NiAVObject* pkObject, 
    NiMatrix3& kMatrix, float fSpeed)
{
    kMatrix.MakeYRotation(fSpeed);
    pkObject->SetRotate(pkObject->GetRotate() * kMatrix);
    pkObject->UpdateSelected(m_fAccumTime);
}
//---------------------------------------------------------------------------
inline void CollisionTestStatic::RotateZ(NiAVObject* pkObject, 
    NiMatrix3& kMatrix, float fSpeed)
{
    kMatrix.MakeZRotation(fSpeed);
    pkObject->SetRotate(pkObject->GetRotate() * kMatrix);
    pkObject->UpdateSelected(m_fAccumTime);
}
//---------------------------------------------------------------------------
