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

#include <NiApplication.h>

#include "FlightController.h"

NiImplementRTTI(FlightController, NiTimeController);

//---------------------------------------------------------------------------
FlightController::FlightController(float fVelocity)
{
    m_fVelocity = fVelocity;
    m_fLastUpdateTime = 0.0f;
    m_fRotationIncrement = NI_PI / 64.0f;

    // fInnerBounds = Radius which FlightController attempts to turn heli
    //      so that it stays within bounds.
    float fInnerBounds = 150.0f;

    // fLeedTime = The leed time given before more drastic actions are taken.
    // fOuterBounds = Radius which FlightController turns heli around 180
    //      degrees because it has strayed too far.
    float fLeedTime = 5.0f;
    float fOuterBounds = fInnerBounds + m_fVelocity * fLeedTime;
    
    m_fInnerBoundSqr = fInnerBounds * fInnerBounds;
    m_fOuterBoundSqr = fOuterBounds * fOuterBounds;
}
//---------------------------------------------------------------------------
void FlightController::SetApplication(NiApplication *pkApp)
{
    m_pkGameApp = pkApp;
}
//---------------------------------------------------------------------------
bool FlightController::TargetIsRequiredType () const
{
    return NiIsKindOf(NiAVObject,m_pTarget);
}
//---------------------------------------------------------------------------
void FlightController::Update (float fTime)
{
    float fDeltaTime = NiAbs(fTime - m_fLastUpdateTime);

    if (fDeltaTime > 1.0f)
    {
        m_fLastUpdateTime = fTime;
        return;
    }

    if ( m_pTarget )    // if there is an object, rotate it
    {
        NiAVObject *pkObject = (NiAVObject*)m_pTarget;
        assert(NiIsKindOf(NiAVObject, pkObject));

        NiPoint3 kTrans = pkObject->GetTranslate();
        NiMatrix3 kRotation = pkObject->GetRotate();

        // Check the gamepad exists
        NiInputGamePad* pkGamePad = NULL; 
        NiInputKeyboard* pkKeyboard = NULL;
        if (m_pkGameApp->GetInputSystem())
        {
            pkGamePad = m_pkGameApp->GetInputSystem()->GetGamePad(0,0);
            pkKeyboard = m_pkGameApp->GetInputSystem()->GetKeyboard();
        }

        int iHorz = 0;

        if (pkGamePad != NULL)
        { 
            int iVert = 0;
            pkGamePad->GetStickValue(NiInputGamePad::NIGP_STICK_LEFT, iHorz,
                iVert);
        }

        if (pkKeyboard != NULL)
        {
            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LEFT))
                iHorz = 127;

            if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RIGHT))
                iHorz = -127;
        }

        if (iHorz)
        {
            float fZ = iHorz * (1.0f / 127.0f);
            float fZRot = m_fRotationIncrement * fZ;
            NiMatrix3 kIncRototation;
            kIncRototation.MakeZRotation(fZRot);
            kRotation = kIncRototation * kRotation;
            pkObject->SetRotate(kRotation);
        }


        UpdatePositionAndOrientation(pkObject, kRotation, kTrans,
            fDeltaTime);
    }

    m_fLastUpdateTime = fTime;
}
//---------------------------------------------------------------------------
void FlightController::UpdatePositionAndOrientation(NiAVObject* pkObject,
    NiMatrix3& kRotation, NiPoint3& kTrans, float fDeltaTime)
{    
    NiPoint3 kHeading;
    kRotation.GetCol(1, kHeading);
    kHeading = m_fVelocity * fDeltaTime * -kHeading;
    pkObject->SetTranslate(kHeading + kTrans);

    float fDistSqr = kTrans.SqrLength();

    // If we are beyond our bounds, we consider changing our orientation
    if (fDistSqr > m_fInnerBoundSqr)
    {
        NiPoint3 kDirToRemote = -kTrans; 

        // Use dot product between our current heading and the direction
        // to the remote control in order to see if we need to turn. If
        // the result is less than zero, then the angle is greater than
        // 90 degrees and we need to turn.
        if (kDirToRemote.Dot(kHeading) < 0)
        {
            NiPoint3 kLeeside;
            kRotation.GetCol(0, kLeeside);
            NiMatrix3 kIncRototation;

            // Now we check our outer distance. If we have exceeded it,
            // we turn 180 degrees right away. Otherwise we use the dot
            // product to decide if we turn left or right one degree.
            if (fDistSqr > m_fOuterBoundSqr) 
                kIncRototation.MakeZRotation(NI_PI);
            else if (kDirToRemote.Dot(kLeeside) < 0)
                kIncRototation.MakeZRotation(NI_PI * 0.002f);
            else 
                kIncRototation.MakeZRotation(NI_PI * -0.002f);

            kRotation = kIncRototation * kRotation;
            pkObject->SetRotate(kRotation);
        }
    }
}
//---------------------------------------------------------------------------
