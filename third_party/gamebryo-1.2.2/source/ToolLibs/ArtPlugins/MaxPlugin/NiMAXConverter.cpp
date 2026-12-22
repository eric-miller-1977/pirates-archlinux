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

#include "MaxImmerse.h"
#include "NiMAXConverter.h"
#include "NiMAXCameraConverter.h"
#include "NiMAXHierConverter.h"
#include "NiMAXLightConverter.h"
#include "NiMAXTextureConverter.h"
#include "NiMAXMaterialConverter.h"
#include "NiMAXGeomConverter.h"
#include "NiMAXMeshConverter.h"
#include "NiMAXMorphConverter.h"
#include "NiMAXAnimationConverter.h"
#include "NiMAXDynamicEffectConverter.h"
#include "NiMAXOldPSysConverter.h"
#include "NiMAXPSysConverter.h"
#include "NiPNGReader.h"


extern HINSTANCE hInstance;

bool NiMAXConverter::m_bUseAppTime = true;
bool NiMAXConverter::ms_bViewerRun = false;
NiInfoDialog* NiMAXConverter::ms_pkInfoDialog = NULL;
NiProgressDialog* NiMAXConverter::ms_pkViewerLoaderDlg = NULL;
void* NiMAXConverter::m_pUserData = NULL;
unsigned int NiMAXConverter::ms_uiNumErrors = 0;



//---------------------------------------------------------------------------
void NiMAXConverter::ConvertBackGround(Interface* pIntf)
{
    Interval tmpValid=FOREVER;
    Point3 back;

    back = pIntf->GetBackGround(m_animStart, tmpValid);
    m_backGnd.r = back.x;
    m_backGnd.g = back.y;
    m_backGnd.b = back.z;
}

Class_ID fogClassID(FOG_CLASS_ID,0);
//---------------------------------------------------------------------------
void NiMAXConverter::ConvertAtmospherics(Interface* pIntf, NiNode* pkScene)
{
    if (!pIntf || !pkScene)
        return;


    for (int i = 0; i < pIntf->NumAtmospheric(); i++)
    {
        Atmospheric* pkAtm = pIntf->GetAtmospheric(i);

        if (pkAtm != NULL && pkAtm->ClassID() == fogClassID)
        {
            StdFog* pkStdFog = (StdFog*) pkAtm;
            NiFogProperty* pkFogProperty = new NiFogProperty();

            Color kFogColor = pkStdFog->GetColor(0);
            pkFogProperty->SetFogColor(NiColor(kFogColor.r, kFogColor.g, 
                kFogColor.b));
            float fDepth = 0.0f;
            fDepth = 1.0f - pkStdFog->GetNear(0);
            pkFogProperty->SetDepth(fDepth);
            pkFogProperty->SetFog(true);
            NiFogProperty::FogFunction eFunc = NiFogProperty::FOG_RANGE_SQ;
            pkFogProperty->SetFogFunction(eFunc);


            pkScene->AttachProperty(pkFogProperty);
            return;
        }
    }


}
//---------------------------------------------------------------------------
int NiMAXConverter::Convert(Interface* pIntf)
{
    CHECK_MEMORY();
    m_animStart = pIntf->GetAnimRange().Start();
    m_animEnd = pIntf->GetAnimRange().End();

    if (m_animStart > 0)
        m_animStart = 0;

    INode* pMaxRoot = pIntf->GetRootNode();
    TimeValue tempStart = TIME_PosInfinity;
    TimeValue tempEnd = TIME_NegInfinity;
    NiMAXAnimationConverter::CalculateGlobalTimeRange(tempStart, tempEnd);
    int iStatus;

    if (tempEnd < TIME_PosInfinity && tempEnd > TIME_NegInfinity && tempEnd > m_animEnd)
        m_animEnd = tempEnd;
    
    // use same name for object clones
    NiObjectNET::SetDefaultCopyType(NiObjectNET::COPY_EXACT);

    // background color for renderer
    ConvertBackGround(pIntf);

//    ms_pkViewerLoaderDlg = new MiViewerLoaderDialog(hInstance, "Generating Scene Graph");
//    ms_pkViewerLoaderDlg->UpdateLoadingString("Preprocessing Data..");
    ms_pkViewerLoaderDlg = new NiProgressDialog("Generating Scene Graph");
    ms_pkViewerLoaderDlg->Create();
    ms_pkViewerLoaderDlg->SetLineOne("Preprocessing Data..");

    unsigned int uiNodeCount = CalculateTotalNodeCount(pMaxRoot)+2;
    
    ms_pkViewerLoaderDlg->SetRangeSpan(uiNodeCount);
 
    NiMAXMeshConverter::Preprocess(pMaxRoot);
    NiMAXMorphConverter::Preprocess(pMaxRoot);
    ScaleInfo rootScale;

    rootScale.bIsIdent = true;
    rootScale.scale.s.x = 1.0f;
    rootScale.scale.s.y = 1.0f;
    rootScale.scale.s.z = 1.0f;
    rootScale.scale.q.x = 0.0f;
    rootScale.scale.q.y = 0.0f;
    rootScale.scale.q.z = 0.0f;
    rootScale.scale.q.w = 1.0f;

    {
        NiMAXHierConverter hier(m_animStart, m_animEnd);
        ms_pkViewerLoaderDlg->SetLineOne("Converting: ");
        CHECK_MEMORY();

        iStatus = hier.BuildNode(pIntf, pMaxRoot, &m_spScene, &rootScale,
                false, false);

        ms_pkViewerLoaderDlg->StepIt();
        CHECK_MEMORY();
        if (iStatus)
        {
            return(iStatus);
        }
    }

    {
        NiMAXAnimationConverter anim(m_animStart, m_animEnd);

        anim.Finish();
    }

    {
        NiMAXLightConverter light(m_animStart, m_animEnd);

        light.Finish(pIntf, m_spScene);
        light.ConvertAmbientLight(pIntf, m_spScene);
    }

    NiOptimize::CleanUpAnimationKeys(m_spScene);

    ConvertAtmospherics(pIntf, m_spScene);

    NiMAXGeomConverter::Finish(m_spScene, m_animStart);

    if (NiMAXOptions::GetBool(NI_USE_OLD_PARTICLE_EXPORTER))
        NiMAXOldPSysConverter::Finish(m_spScene);
    else       
        NiMAXPSysConverter::Finish(m_spScene);

    NiMAXDynamicEffectConverter::Finish(m_spScene);
#ifdef NI_IK
    NiMAXIKConverter::Finish(m_spScene);
#endif 
    NiMAXMorphConverter::Postprocess(pMaxRoot);
    NiMAXMeshConverter::Postprocess(pMaxRoot);
    CHECK_MEMORY();

    NiVertexColorProperty* pLitMode;
    pLitMode = new NiVertexColorProperty;
    pLitMode->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pLitMode->SetLightingMode(NiVertexColorProperty::LIGHTING_E_A_D);
    m_spScene->AttachProperty(pLitMode);

    // use z-buffering
    NiZBufferProperty* pZBufferMode;
    pZBufferMode = new NiZBufferProperty;
    pZBufferMode->SetZBufferTest(TRUE);
    pZBufferMode->SetZBufferWrite(TRUE);
    m_spScene->AttachProperty(pZBufferMode);

    // propagate transforms downwards, calculate bounds upwards
    m_spScene->Update(0.0f);
#ifdef NI_IK
    NiIKUtil::UpdateSetupHonorDependencies(m_spScene);
    NiIKUtil::Update(m_spScene, (float) m_animStart);
#endif
    ms_pkViewerLoaderDlg->Destroy();
    delete ms_pkViewerLoaderDlg;
    ms_pkViewerLoaderDlg = NULL;
    CHECK_MEMORY();
    return(W3D_STAT_OK);
}

//---------------------------------------------------------------------------
NiMAXConverter::NiMAXConverter()
{
    m_animStart = 0;
    m_animEnd = 0;

    m_fInvTicksPerSecond = 
        1.0f / ((float)(GetFrameRate() * GetTicksPerFrame()));


    NiDevImageConverter* pkConverter;
    pkConverter = 
        (NiDevImageConverter*)NiImageConverter::GetImageConverter();
    pkConverter->AddReader( new NiPNGReader );
}
//---------------------------------------------------------------------------
void NiMAXConverter::Init()
{
    NiMAXCameraConverter::Init();
    NiMAXHierConverter::Init();
    NiMAXLightConverter::Init();
    NiMAXTextureConverter::Init();
    NiMAXMaterialConverter::Init();
    NiMAXGeomConverter::Init();
    NiMAXMeshConverter::Init();
    NiMAXMorphConverter::Init();
    NiMAXAnimationConverter::Init();
    NiMAXDynamicEffectConverter::Init();
    ms_pkInfoDialog = new NiInfoDialog("Gamebryo/Max Export Errors:");
    ClearLog();
}
//---------------------------------------------------------------------------
void NiMAXConverter::Shutdown()
{
    NiMAXCameraConverter::Shutdown();
    NiMAXHierConverter::Shutdown();
    NiMAXLightConverter::Shutdown();
    NiMAXTextureConverter::Shutdown();
    NiMAXMaterialConverter::Shutdown();
    NiMAXMeshConverter::Shutdown();
    NiMAXGeomConverter::Shutdown();
    NiMAXMorphConverter::Shutdown();
    NiMAXAnimationConverter::Shutdown();
    NiMAXDynamicEffectConverter::Shutdown();
    delete ms_pkInfoDialog;
    ms_pkInfoDialog = NULL;
}
//---------------------------------------------------------------------------
NiMAXConverter::~NiMAXConverter()
{
}
//---------------------------------------------------------------------------

unsigned int NiMAXConverter::CalculateTotalNodeCount(INode* pkNode)
{
    if(pkNode == NULL)
        return 0;

    unsigned int uiCount = (unsigned int) pkNode->NumberOfChildren();
    unsigned int childCount = uiCount;
    for(unsigned int ui = 0; ui < uiCount; ui++)
    {
        childCount += CalculateTotalNodeCount(pkNode->GetChildNode(ui));
    }

    return childCount;
}
//---------------------------------------------------------------------------
NiProgressDialog* NiMAXConverter::GetDialog()
{
    return ms_pkViewerLoaderDlg;
}

//---------------------------------------------------------------------------
void NiMAXConverter::LogError(const char* pcError)
{
    NiOutputDebugString("\nERROR: ");
    NiOutputDebugString(pcError);
            
    ms_uiNumErrors++;
    if (ms_pkInfoDialog)
    {
        ms_pkInfoDialog->AppendText("\nERROR: ");
        ms_pkInfoDialog->AppendText(pcError);
        return;
    }
}
//---------------------------------------------------------------------------
void NiMAXConverter::LogWarning(const char* pcError)
{
    NiOutputDebugString("\nWARNING: ");
    NiOutputDebugString(pcError);
            
    ms_uiNumErrors++;
    if (ms_pkInfoDialog)
    {
        ms_pkInfoDialog->AppendText("\nWARNING: ");
        ms_pkInfoDialog->AppendText(pcError);
        return;
    }
}
//---------------------------------------------------------------------------
void NiMAXConverter::ClearLog()
{
    ms_uiNumErrors = 0;
    if (ms_pkInfoDialog)
    {
        ms_pkInfoDialog->SetText("");
        return;
    }
}

//---------------------------------------------------------------------------
bool NiMAXConverter::AreAnyErrors()
{
    if (ms_pkInfoDialog)
    {
        return ms_uiNumErrors != 0;
    }
    return false;
}
//---------------------------------------------------------------------------
void NiMAXConverter::ShowLog()
{
    if (ms_pkInfoDialog)
    {
        ms_pkInfoDialog->DoModal();
        return;
    }
}
//---------------------------------------------------------------------------
unsigned int NiMAXConverter::GetErrorCount()
{
    return ms_uiNumErrors;
}