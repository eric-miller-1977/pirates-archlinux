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

#ifndef MYIMMERSE_H
#define MYIMMERSE_H

#include <NiNode.h>             // Include needed Ni components
#include <NiAVObject.h>
#include <NiTList.h>

#include <MDt.h>                // Include Needed NDt components
#include <MDtExt.h>             // and their extentsions

#include "MyiMaterialManager.h"
#include "MyiTextureManager.h"
#include "MyiTextureEffect.h"
#include "MyiParticleSystem.h"
#include "MyiOldParticleSystem.h"

#include "MyiCamera.h"
#include "MyiObject.h"
#include <NiControllerExtractor.h>
#include <NiEulerRotKey.h>
#include <NiControllerExtractorSharedData.h>
#include <NiTransformController.h>
#include <NiGeometryData.h>



class NiScriptInfo;
class NiPSX2ReadBackData;
class NiBatchExecutionResult;
NiSmartPointer(NiNode);
NiSmartPointer(NiCamera);
NiSmartPointer(NiLight);
NiSmartPointer(NiMaterialProperty);
NiSmartPointer(NiWireframeProperty);
NiSmartPointer(NiScriptInfo);

class MyImmerse : public MyiObject
{
    public:
        MyImmerse();

        ~MyImmerse( void );
        bool Export( void );
// **        MyiCamera *GetCamera(void);
        bool MakeScene( void );
        NiCamera *CreateDefaultCamera(void);
        void CalcCameraFrustum(NiCamera* pkCamera) const;
        void CalcInitialCameraTransform(NiCamera* pkCamera) const;
        bool VerifyUniqueNames(NiAVObject* pkNode);

        void AddSelectedObject(NiAVObject* pkObject);

        inline NiNodePtr GetScene(){ return m_spScene; };

        bool GetAnimationTimeRange(NiAVObject* pkObject, float& fStartTime, float& fEndTime);

    protected:
        bool MakeNodes( void );
        bool MakeLights( void );
        bool AttachLight( int iComponent );
        bool AttachParticleSystemEmitter(int iComponent, 
                MyiMaterialManager* pkMaterialManager, MyiTextureManager* pkTextureManager);

        bool AttachParticleSystemParticles(int iComponent, 
                MyiMaterialManager* pkMaterialManager, MyiTextureManager* pkTextureManager);

        bool AttachDefaultSceneProperties( void );
        float CalcTime(void) const;

        bool MakeTriShape(int iComponentNum,
             MyiMaterialManager* pkMtlManager,
             MyiTextureManager* pkTexManager);

        bool MakeComponents( void );

        NiTextKeyExtraDataPtr MergeTextKeyExtraData(NiNode* pkNode, const char* pkName1,
                const char* pkName2);

        void CreateControllerExtractorSequences(NiNode* pkNode, 
                NiControllerExtractor::InfoArray& kInfoArray, 
                 NiNode*& pkAccumulationNode, NiNode*& pkCharacterRoot);

        NiTextKeyExtraDataPtr CreateSequenceTextKeys(
                NiControllerExtractor::SequenceInfo& kSequenceInfo,
                NiTextKeyExtraDataPtr spTextKeys);

        void BuildNameList(NiTList<NiAVObject*> &kNameList, NiAVObject* pkObject);
        void ParseName(const char* szName, char* szBase, int& iIndex);
        bool CheckUniqueName(const char* szAgainst, char* szCurrentBase, 
            int iCurrentIndex, int& iMaxIndex);
        void GenerateUniqueNames(NiAVObject* pkObject);

        bool HasAnimations(NiAVObject* pkObject);

        void CheckForLightsAtSceneRoot();
        bool HasGeometryChild(NiAVObject* pObject);

        void CenterAllLODOnBounds(NiNodePtr spNode);

        void GetAllAnimations(NiTList<NiTimeController*>& kTList, NiAVObject* pkObject);
        bool DuplicateAnimationData(NiTimeController* pkCtrl, NiTimeController* pkCtrl2);
        bool DuplicateAnimationData(NiTransformController* pkCtrl, NiTransformController*  pkCtrl2);

        void ShareAllDuplicateAnimationData();

        void SetGeometryStability(NiAVObject* pkObject, 
                NiGeometryData::Consistency kConsistency);

        void SetGeometryAttributeFromExtaAttributes(NiNode* pkNode, 
                NiGeometryData::Consistency& kConsistency,
                unsigned int& uiKeepFlags, unsigned int& uiCompressFlags);

        void SetGeometryAttributes(NiAVObject* pkObject, 
                NiGeometryData::Consistency kConsistency,
                unsigned int uiKeepFlags, unsigned int uiCompressFlags);

        void SetAnimationLoopingControls(NiAVObject* pkObject, 
                NiTimeController::CycleType kCycleType);

        void CreateBoneLODTags(NiNode* pkObject);

        void RemoveExportOptionsNode();

        void CreateSceneNameAndVersionTag();

        void ReparentScreenSpaceCameras(NiAVObject* pkObject);

        void CreateFullPath(char* szFullPath);
        bool ExecuteScript();
        void SaveScript(NiScriptInfo* pkScriptInfo);
        NiScriptInfoPtr CreateScript();
        NiScriptInfo* LoadScriptFromScene();
                      
        NiScriptInfo* LoadScriptFromPreT3D();

        void BuildSceneGraphSharedData();
        void BuildControllerExtractorSharedData();
        void RecursivelyBuildControllerExtractorSharedData(
            NiControllerExtractor::InfoArray& kInfoArray,  
            NiControllerExtractor::NiCCAGlobalInfoArray& kGlobalArray,
            NiControllerExtractor::NiCCAInfoArray& kOverrideArray,
            NiNode* pkNode, NiNode*& pkAccumulationNode, 
            NiNode* pkCharacterNode);

        void AddControllerExtractorCCAGlobalInfo(
            NiControllerExtractor::NiCCAGlobalInfoArray& kGlobalArray,
            MFnDagNode& dgNode, NiNode* pkCharacterNode);

        void AddControllerExtractorCCAInfo(
            NiControllerExtractor::NiCCAInfoArray& kInfoArray,
            MFnDagNode& dgNode,  NiNode* pkCurrent, NiNode* pkCharacterNode);

        bool GetCompactKey(const char* pcAttributeName, MFnDagNode& dgNode);
        void GetCharacterCompressedSequenceNameFromAttribute(
            const char* pcAttributeName, char* pcSequenceName);

        void BuildExportOptionsSharedData(NiScriptInfo* pkCurrentScript);
        void BuildRendererSharedData();
        void BuildTimerSharedData();

        void DeleteAllSharedData();

        bool HandleScriptResults(NiBatchExecutionResult* pkResults,
                                        NiScriptInfo* pkScript);

        bool PostScriptProcess();

        NiScriptInfo* GetViewerScript();

        void RemoveExportPluginsForViewOnly(NiScriptInfo* pkScriptInfo);

        NiScriptInfo* MyImmerse::SeperateFinalExportScripts(NiScriptInfo* pkScriptInfo);



        // L and K settings functions for the PS2
        void UpdateLKValues(NiAVObject* pkObject, 
                                  int iNumEntries, NiPSX2ReadBackData* pData);

        void UpdateTexturingProperty(NiTexturingProperty* pkTexture,
            NiPSX2ReadBackData* pData);

        void UpdateMayaMaterial(NiPSX2ReadBackData* pData);

        void CreateDefaultViewerScripts();


        bool m_bAnimate;
        float m_fElapsedTime;
        int m_iCurrentFrame;
        double m_dFreq;
        unsigned short m_uiLights;
        NiNodePtr   m_spScene;
        NiLightPtr *m_sppLights;
        NiWireframePropertyPtr m_spWire;
        NiTList<NiAVObject*> m_pkSelectedObjects;
        NiTList<MyiOldParticleSystem*> m_pkOldParticleSystems;
        NiTList<MyiParticleSystem*> m_pkParticleSystems;
        MyiTextureEffectManager *m_pkTextureEffectManager;
        bool m_bExportingCharacter;
};


#endif