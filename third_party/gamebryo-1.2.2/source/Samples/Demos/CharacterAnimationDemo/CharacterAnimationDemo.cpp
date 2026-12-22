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

#include "CharacterAnimationDemo.h"
#include "LM_Anim.h"
#include "NiScreenText.h"

static const unsigned int guiLODLevels = 3;
static const char gaacBoneLODStrings[guiLODLevels][32] = 
{
    "BoneLOD 0, 28 Bones",
    "BoneLOD 1, 16 Bones",
    "BoneLOD 2, 5 Bones"
};

//---------------------------------------------------------------------------
NiApplication* NiApplication::Create()
{
    return new CharacterAnimationDemo;
}
//---------------------------------------------------------------------------
CharacterAnimationDemo::CharacterAnimationDemo() : 
    NiApplication("CharacterAnimationDemo", 640, 480),
    m_pkBoneLOD(NULL), m_iLOD(0), m_fTime(0.0f),
    m_fLastTime(-1.0f), m_bIsIdling(true), m_pkMommaCallback(0), m_pkText(0)
{
    m_kSpeed = NiPoint2::ZERO;
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::Terminate()
{
    delete m_pkText;
    delete m_pkMommaCallback;
    m_spAM = 0;
    m_spWireframe = 0;
    NiApplication::Terminate();
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::QuitCharacterAnimationDemo()
{
    QuitApplication();
}
//---------------------------------------------------------------------------
bool CharacterAnimationDemo::CreateScreenSpaceCamera()
{
    m_spScreenSpaceCamera = new NiScreenSpaceCamera();

    m_spScreenSpaceCamera->SetRenderer(m_spRenderer);
    m_spScreenSpaceCamera->UpdateRenderTargetBounds();
    m_spScreenSpaceCamera->Update(0.0f);

    return true;
}
//---------------------------------------------------------------------------
bool CharacterAnimationDemo::CreateScene()
{
    // Set media path.
#if defined(WIN32) && !defined(_XBOX)
    SetMediaPath("../../DATA/WIN32/");
#elif defined(_XBOX)
    SetMediaPath("D:\\DATA\\XBOX\\");
#elif defined(PS2)
    SetMediaPath("../DATA/PS2/");
#endif

    m_spScene = new NiNode;
    assert(m_spScene);

    // Load the KFM
    m_spAM = NiActorManager::Create(ConvertMediaFilename("LM.kfm"));
    if (!m_spAM)
    {
        NiOutputDebugString("Momma KFM Load Failed\n");
        return false;
    }

    // Manage the root node of Momma's character
    NiNode* pkMomma = NiDynamicCast(NiNode, m_spAM->GetNIFRoot());
    assert(pkMomma);
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(NI_PI * 0.5f);
    kYRot.MakeYRotation(NI_PI * 0.35f);
    kZRot.MakeZRotation(NI_PI * -0.1f);
    pkMomma->SetRotate(kZRot * kYRot * kXRot);
    m_spScene->AttachChild(pkMomma);

    // Initialize an array of actor manager event codes for the random
    // idle animations, then choose the base idle as the initial default
    InitializeRandomIdle();
    m_spAM->SetTargetAnimation(LM_Anim::IDLE01BASE); 
    m_spAM->Update(0.0f);

    // Initialize text-key callbacks from the actor manager
    InitializeCallbacks(); 

    // Light Momma with a directional light
    NiDirectionalLight* pkDirLight = new NiDirectionalLight;
    pkDirLight->SetAmbientColor(NiColor::BLACK);
    pkDirLight->SetDiffuseColor(NiColor(0.7f, 0.7f, 0.85f));
    pkDirLight->AttachAffectedNode(pkMomma);
    m_spScene->AttachChild(pkDirLight);

    // Attach a wireframe property
    m_spWireframe = new NiWireframeProperty;
    m_spScene->AttachProperty(m_spWireframe);

    // Locate BoneLOD controller
    m_pkBoneLOD = m_spAM->GetBoneLODController();
    assert(m_pkBoneLOD);
    m_pkBoneLOD->SetBoneLOD(m_iLOD);

    // Center camera on scene 
    m_spCamera->SetTranslate(NiPoint3(-400.0f, 50.0f, 0.0f));

    // Attach the footprint quads used during animation callbacks
    pkMomma->AttachChild(CreateFootprintQuads());

    // Create the screen text object
    // Set initial string to match default LOD
    m_pkText = new NiScreenText(32, m_spScreenSpaceCamera,
        NiColorA::WHITE, "COURIER16.TGA", 11, 21, 23);
#if defined(_XBOX)
    m_pkText->SetTextOrigin(40, 32);
#else   //#if defined(_XBOX)
    m_pkText->SetTextOrigin(32, 32);
#endif  //#if defined(_XBOX)
    m_pkText->SetVisible(true);
    m_pkText->SetString(gaacBoneLODStrings[0]);

    // Perform initial updates -- required for UpdateSelected.
    m_spScene->Update(0.0f);
    m_spScene->UpdateNodeBound();
    m_spScene->UpdateProperties();
    m_spScene->UpdateEffects();

    return true;
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::InitializeRandomIdle()
{
    // Initialize an array of event codes that can be chosen randomly
    m_kRandomIdle.SetSize(10);
    m_kRandomIdle.SetAt(0, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(1, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(2, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(3, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(4, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(5, LM_Anim::IDLE01BASE);
    m_kRandomIdle.SetAt(6, LM_Anim::IDLE02LOOKBACK);
    m_kRandomIdle.SetAt(7, LM_Anim::IDLE03SHIVER);
    m_kRandomIdle.SetAt(8, LM_Anim::IDLE04ITCH);
    m_kRandomIdle.SetAt(9, LM_Anim::IDLE05TURNAROUND);
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::InitializeCallbacks()
{
    // Setup callbacks for footsteps -- the callback object is derived
    // from NiActorManager::CallbackObject
    //
    // This code only sets up callbacks for the walk and run cycles so 
    // footprints will not appear from the idle sequences
    m_pkMommaCallback = new MommaCallbackObject;
    assert(m_pkMommaCallback);
    m_spAM->SetCallbackObject(m_pkMommaCallback);

    m_spAM->RegisterCallback(NiActorManager::TEXT_KEY_EVENT, 
        LM_Anim::WALKFORWARD, "rfd");
    m_spAM->RegisterCallback(NiActorManager::TEXT_KEY_EVENT, 
        LM_Anim::WALKFORWARD, "lfd");
    m_spAM->RegisterCallback(NiActorManager::TEXT_KEY_EVENT, 
        LM_Anim::RUN_V2, "rfd");
    m_spAM->RegisterCallback(NiActorManager::TEXT_KEY_EVENT, 
        LM_Anim::RUN_V2, "lfd");
}
//---------------------------------------------------------------------------
NiNode* CharacterAnimationDemo::CreateFootprintQuads()
{
    unsigned int uiNumVerts = 4;
    NiPoint3* pkVerts = new NiPoint3[uiNumVerts];
    NiColorA* pkColor = new NiColorA[uiNumVerts];
    NiPoint2* pkTexture = new NiPoint2[uiNumVerts];
    unsigned short usTriangles = 2;
    unsigned short* pusTriList = new unsigned short[3 * usTriangles];

    float fHalfWidth = 10.0f;
    float fHalfLength = 20.0f;
    pkVerts[0] = NiPoint3(-fHalfWidth, -fHalfLength, 0.0f);
    pkVerts[1] = NiPoint3(fHalfWidth, -fHalfLength, 0.0f);
    pkVerts[2] = NiPoint3(-fHalfWidth, fHalfLength, 0.0f);
    pkVerts[3] = NiPoint3(fHalfWidth, fHalfLength, 0.0f);

    pkColor[0] = NiColorA::WHITE;
    pkColor[1] = NiColorA::WHITE;
    pkColor[2] = NiColorA::WHITE;
    pkColor[3] = NiColorA::WHITE;

    // The layout of each quad:
    //     3---1
    //     |  /|
    //     | / |
    //     |/__|
    //     2   0
    pkTexture[0] = NiPoint2(0.0f, 0.0f);
    pkTexture[1] = NiPoint2(0.0f, 1.0f);
    pkTexture[2] = NiPoint2(1.0f, 0.0f);
    pkTexture[3] = NiPoint2(1.0f, 1.0f);

    // Connectivity for the two triangles: 0,1,2, and 0,3,1
    pusTriList[0] = 0;
    pusTriList[1] = 1;
    pusTriList[2] = 2;

    pusTriList[3] = 2;
    pusTriList[4] = 1;
    pusTriList[5] = 3;

    MommaCallbackObject* pkMommaCallback = (MommaCallbackObject*)
        m_spAM->GetCallbackObject();
    assert(pkMommaCallback);

    NiTriShape* pkLeft = 
        new NiTriShape(uiNumVerts, pkVerts, 0, pkColor, pkTexture, 
        1, NiGeometryData::NBT_METHOD_NONE, usTriangles, pusTriList);
    NiTriShape* pkRight = (NiTriShape*)pkLeft->Clone();
    pkLeft->SetTranslate(NiPoint3(18.0f, 0.0f, -2.0f));
    pkLeft->SetAppCulled(true); 
    pkRight->SetTranslate(NiPoint3(-18.0f, 0.0f, -2.0f));
    pkRight->SetAppCulled(true); 

    pkMommaCallback->m_spLeftFootprint = pkLeft;
    pkMommaCallback->m_spRightFootprint = pkRight;

    NiNode* pkParent = new NiNode;
    assert(pkParent);
    pkParent->AttachChild(pkLeft);
    pkParent->AttachChild(pkRight);

    NiTexturingProperty* pkTex = 
        new NiTexturingProperty(ConvertMediaFilename("FOOTPRINT.TGA"));
    assert(pkTex);
    pkTex->SetApplyMode(NiTexturingProperty::APPLY_REPLACE);
    pkParent->AttachProperty(pkTex);

    NiAlphaProperty* pkAlpha = new NiAlphaProperty;
    pkAlpha->SetAlphaBlending(true);
    pkParent->AttachProperty(pkAlpha);

    pkParent->UpdateProperties();

    return pkParent;
}
//---------------------------------------------------------------------------
NiActorManager::EventCode CharacterAnimationDemo::InterpretInput(
    const NiPoint2& kDir, float fTime)
{
    float fLength = kDir.SqrLength();
    NiActorManager::EventCode eMove;

    const float fZeroVelocityMaximum = 1e-1f;

    if (fLength < fZeroVelocityMaximum)
    {
        // Cull the footprints during idles 
        m_pkMommaCallback->m_spLeftFootprint->SetAppCulled(true);
        m_pkMommaCallback->m_spRightFootprint->SetAppCulled(true);

        // No significant movement
        float fEndTime = 
            m_spAM->GetNextEventTime(NiActorManager::TEXT_KEY_EVENT,
            m_spAM->GetTargetAnimation(), "end");

        if (fEndTime < fTime || !m_bIsIdling)
        {
            // done with current idle loop, or not yet idling at all
            float fRandomIdle = NiUnitRandom() * m_kRandomIdle.GetSize();
            if (fRandomIdle == (float)m_kRandomIdle.GetSize())
                fRandomIdle = (float)(m_kRandomIdle.GetSize() - 1);

            // Cast float to int before conversion to avoid software
            // conversion on PS2:
            unsigned int uiWhichIdle = (int) fRandomIdle;
            assert(uiWhichIdle < m_kRandomIdle.GetSize());

            eMove = m_kRandomIdle.GetAt(uiWhichIdle);
        }
        else
        {
            // already idling, but not yet done with current loop
            eMove = m_spAM->GetTargetAnimation();
        }

        m_bIsIdling = true;
    }
    else if (fLength < 0.45f)
    {
        eMove = LM_Anim::WALKFORWARD;
        m_bIsIdling = false;
    }
    else
    {
        eMove = LM_Anim::RUN_V2;
        m_bIsIdling = false;
    }

    return eMove;
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::OnIdle()
{
    // Update time.
    float fCurrentTime = NiGetCurrentTimeInSec();
    if (m_fLastTime == -1.0f)
    {
        m_fLastTime = fCurrentTime;
    }

    float fDelta = fCurrentTime - m_fLastTime;
    m_fTime += fDelta;
    m_fLastTime = fCurrentTime;


    // Always update the input system
    UpdateInput();

    // Always handle User Input
    ProcessInput();

    // Interpret any user input to determine current animation event 
    // code -- no input causes an idle sequence to be chosen randomly
    NiActorManager::EventCode eCode = 
        InterpretInput(m_kSpeed, m_fTime);
    m_spAM->SetTargetAnimation(eCode);

    // Update ActorManager and Scene
    m_spAM->Update(m_fTime);
    m_spScene->UpdateSelected(m_fTime);

    // Do basic rendering.
    m_spCamera->Clear(NiRenderer::CLEAR_BACKBUFFER |
        NiRenderer::CLEAR_ZBUFFER);
    m_spCamera->Click();
    m_spScreenSpaceCamera->Click();
    m_spCamera->SwapBuffers();
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::ProcessInput()
{
    HandleKeyboard();

    HandleGamePad();
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::HandleKeyboard()
{
    // Check for the keyboard exists
    NiInputKeyboard* pkKeyboard = GetInputSystem()->GetKeyboard();

    m_kSpeed = NiPoint2::ZERO;

    if (!pkKeyboard)
        return;


    // Check for Movement
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LEFT) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RIGHT) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_UP) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_DOWN))
    {
        if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_LSHIFT) ||
            pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_RSHIFT))
        {
            m_kSpeed = NiPoint2(1.0f, 0.0f);
        }
        else
        {
            m_kSpeed = NiPoint2(0.5f, 0.0f);
        }
    }

    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_0))
    {
        m_iLOD = 0;
        m_pkBoneLOD->SetBoneLOD(m_iLOD);
        m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_1))
    {
        m_iLOD = 1;
        m_pkBoneLOD->SetBoneLOD(m_iLOD);
        m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_2))
    {
        m_iLOD = 2;
        m_pkBoneLOD->SetBoneLOD(m_iLOD);
        m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_MINUS) ||
        pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_SUBTRACT))
    {
        if (m_iLOD - 1 >= 0)
        {
            m_pkBoneLOD->SetBoneLOD(--m_iLOD);
            m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
        }
    }
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_EQUALS) ||
        pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_ADD))
    {
        if (m_iLOD + 1 < (int) guiLODLevels)
        {
            m_pkBoneLOD->SetBoneLOD(++m_iLOD);
            m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
        }
    }
    
    
    if (pkKeyboard->KeyWasPressed(NiInputKeyboard::KEY_W))
    {
        m_spWireframe->SetWireframe(!m_spWireframe->GetWireframe());
    }
    

    // Quitting
    if (pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_Q) ||
        pkKeyboard->KeyIsDown(NiInputKeyboard::KEY_ESCAPE))
    {
        QuitApplication();
    }

}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::HandleGamePad()
{
    NiInputGamePad* pkGamePad = GetInputSystem()->GetGamePad(0,0);

    // Check the gamepad exists
    if (!pkGamePad)
        return;

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RDOWN))
    {
        if (m_iLOD + 1 < (int) guiLODLevels)
        {
            m_pkBoneLOD->SetBoneLOD(++m_iLOD);
            m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
        }
    }


    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RUP))
    {
        if (m_iLOD - 1 >= 0)
        {
            m_pkBoneLOD->SetBoneLOD(--m_iLOD);
            m_pkText->SetString(gaacBoneLODStrings[m_iLOD]);
        }
    }

    if (pkGamePad->ButtonWasPressed(NiInputGamePad::NIGP_RLEFT))
    {
        m_spWireframe->SetWireframe(!m_spWireframe->GetWireframe());
    }

    if (pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_SELECT) &&
        pkGamePad->ButtonIsDown(NiInputGamePad::NIGP_START))
    {
        NiOutputDebugString("Exiting CharacterAnimationDemo\n");
        QuitCharacterAnimationDemo();
    }


    // Make sure the analog stick doesn't override the keyboard settings
    // so we only check the analog stick if we arn't moving by keyboard
    if (m_kSpeed == NiPoint2::ZERO)
    {
        PollGamepadAnalog();
    }
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::PollGamepadAnalog()
{
    NiPoint2 kInput;
    bool bValid = ReadAnalogStick(NiInputGamePad::NIGP_STICK_LEFT, kInput);
    if (!bValid)
        return;

    // Stick ranges default to -100 to 100
    kInput /= (float)(m_spInputSystem->GetAxisRangeHigh() - 
        m_spInputSystem->GetAxisRangeLow()) / 2.0f;

#if defined(PS2)
    const float fSSComp = 0.75f;
    const float fMinIn = 0.2f;
#elif defined(NGC)
    const float fSSComp = 0.55f;
    const float fMinIn = 0.1f;
#elif defined(_XBOX)
    const float fSSComp = 0.75f;
    const float fMinIn = 0.1f;
#endif

#if defined(PS2) || defined(NGC) || defined(_XBOX)
    float fSumSquare = kInput.SqrLength();
    if (fSumSquare > fSSComp)
    {
        kInput.Unitize();
    }
    else if (NiAbs(kInput.x) > fMinIn || NiAbs(kInput.y) > fMinIn)
    {
        kInput.Unitize();
        kInput *= 0.5f;
    }
#else
    if (NiAbs(kInput.x) > 0.95f || NiAbs(kInput.y) > 0.95f)
    {
        kInput.Unitize();
    }
    else if (NiAbs(kInput.x) > 0.1f || NiAbs(kInput.y) > 0.1f)
    {
        kInput.Unitize();
        kInput *= 0.5f;
    }
#endif        
    else
    {
        kInput = NiPoint2::ZERO;
    }

    m_kSpeed = kInput;
}
//---------------------------------------------------------------------------
bool CharacterAnimationDemo::ReadAnalogStick(NiInputGamePad::Sticks eStick, 
    NiPoint2& kDir)
{
    int iHorz; 
    int iVert;

    NiInputGamePad* pkGamePad = m_spInputSystem->GetGamePad(0,0);

    pkGamePad->GetStickValue(eStick, iHorz, iVert);

    // convert to a point
    kDir.x = (float)iHorz;
    kDir.y = (float)iVert;

    return true;
}
//---------------------------------------------------------------------------
CharacterAnimationDemo::MommaCallbackObject::~MommaCallbackObject()
{
    // Class has virtual members. Must have virtual destructor.
}
//---------------------------------------------------------------------------
void CharacterAnimationDemo::MommaCallbackObject::TextKeyEvent(
    NiActorManager* pkManager, NiActorManager::EventCode eEventCode, 
    const char* pcTextKey, float fCurrentTime, float fEventTime)
{
    // Assume that if this function is being called, pcTextKey is either 
    // "rfd" or "lfd", because those are the only text key events
    // that were registered.
    //
    // Note that the footprint behavior here is very basic -- it is intended
    // only to show how the callback and text key system can be used to
    // identify keyframe-sequence-embedded-events

    if (strcmp(pcTextKey, "rfd"))
    {
        m_spLeftFootprint->SetAppCulled(true);
        m_spRightFootprint->SetAppCulled(false);
    }
    else if (strcmp(pcTextKey, "lfd"))
    {
        m_spLeftFootprint->SetAppCulled(false);
        m_spRightFootprint->SetAppCulled(true);
    } 
}
//---------------------------------------------------------------------------
