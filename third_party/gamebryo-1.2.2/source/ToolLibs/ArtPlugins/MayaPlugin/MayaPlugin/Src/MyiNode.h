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

#ifndef MYINODE_H
#define MYINODE_H

#include "MyiObject.h"
#include "NiNode.h"
#include "MyiTextureEffect.h"


#include <MDt.h>
#include <MDtExt.h>
#include <maya/MFnDagNode.h>
#include <maya/MFnTransform.h>
#include <NiTList.h>
#include <NiAVObject.h>
#include <NiLight.h>

NiSmartPointer(NiNode);

void SetAnimations(NiTimeController* pkCtrl);

class MyiNode : public MyiObject
{
    public:
        MyiNode(int iShapeNum, NiTList<NiAVObject*>& pkSelectedObjects, 
            NiLightPtr* sppLights, MyiTextureEffectManager* pkTextureEffectManager,
            MStringArray& akParentLights);

        ~MyiNode(void);
        NiNode *GetNode();

        static void AddZBufferProperties(NiAVObject* pkObject, MFnDagNode& dgNode);

        static bool Equivelent(float fValue1, float fValue2, float fValue3);
        static bool Equivelent(float* pfValue);
        static bool EquivelentToZero(float fValue1, float fValue2, float fValue3);
        static bool EquivelentToZero(float* pfValue1);

    protected:
        void SetTransforms(int iComponentNum, NiNode* pkNode);
        int  SetRotations(int iComponentNum, NiNode* pkNode, bool bFinal);
        int  SetTranslations(int iComponentNum, NiNode* pkNode, bool bFinal);
        int  SetPivots(NiNode *pkNode,float fX,float fY,float fZ);

        void SetInverseTransforms(int iComponentNum, NiNode* pkNode);
        int  SetInverseRotations(int iComponentNum, NiNode* pkNode);
        int  SetInverseTranslations(int iComponentNum,NiNode* pkNode);

        void GetPivot(int iComponentNum);
        void GetScalePivot(int iComponentNum);
        void GetOrientations(int iComponentNum);
        void GetRotateAxis(int iComponentNum);

        bool MakeChildren(int iComponentNum, NiNode* pkNode, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);

        bool AnyOrientationsOrPivots(void);
        bool AnyPivots(void);
        bool AnyScalePivots(void);
        bool AnyOrientations(void);
        bool AnyRotateAxis(void);

        bool CreateAnimations(int iComponent, NiNodePtr spNode);

        void AttachUserDefinedAttributeDataToNode(int iComponentNum, EType eType);

        bool HandleComponent(int iComponentNum, EType eType,  NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleShape(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleLight(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleCamera(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleJointBone(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleParticleSystemEmitter(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleParticleSystemParticles(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleLevelOfDetail(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);
        bool HandleUnknown(int iComponentNum, NiTList<NiAVObject*>& pkSelectedObjects,
            NiLightPtr* sppLights);

        void HandleOrientations();
        void HandlePivots();
        void HandleScalePivots(int iComponentNum);

        NiNodePtr CreateNiNode(int iComponentNum, EType eType); 

        bool CreateBillboardNode(NiNodePtr &spNewNode, MFnDagNode& dgNode);
        bool CreateSwitchNode(NiNodePtr &spNewNode, MFnDagNode& dgNode);

        void AddSwitchNodeProperties(NiNode* pkNewNode, int iComponentNum);
        void AddSgoProperties(NiNode* pkNewNode, MFnDagNode& dgNode);
        void AddWireFrameProperties(NiNode* pkNewNode, MFnDagNode& dgNode);
        void AddShaderProperties(NiNode* pkNewNode, MFnDagNode& dgNode);
        void AddStencilProperties(NiNode* pkNewNode, MFnDagNode& dgNode);
        void AddABVNamingConvention(char* pcName, int iComponentNum, EType eType);
        void AddNoStripifyAttributes(NiNode* pkNewNode, MFnDagNode& dgNode);

        void ApplyLightInclusionList(int iComponent, NiLightPtr* sppLights);

        void ApplyTextureEffects(int iComponent, NiLightPtr* sppLights);

        void CheckForAnimations(int iComponentNum);

        void HandleRotateAxis();
        NiNode* GetLastNode();

        void CreateMorphTagExtraData(int iComponentNum);
        void CreateTextKeyExtraData(int iComponentNum);

        void ModifyTranslationByScale(int iComponentNum, float* pfTranslate);
        bool CreateTransformsAndAnimation(int iComponentNum);

        void HandleSegmentScaleCompensate(MFnTransform& kTransform, NiNode* pkNode);



        // Compacted Scene Graph I think :-)
        //
        //  Node = Rotation AND Translation + Rotate Pivot + Rotate Translate AND No Pivot Scale
        //      Pivot = -Rotation Pivot + Scale Pivot + Scale Translate AND Pivoted Scale 
        //          Scale Pivot = -Scale Pivot

        NiNodePtr   m_spNode;
        NiNodePtr   m_spJointOrientation;
        NiNodePtr   m_spPivot;
        NiNodePtr   m_spScalePivot;
        NiNodePtr   m_spRotateAxis;

        bool m_bAnyPosAnimations;
        bool m_bAnyRotAnimations;
        bool m_bAnyScaleAnimations;
        bool m_bVisibleAnimation;

        bool m_bAnimated;

        float m_fPivot[3];
        float m_fPivotTranslation[3];
        float m_fOrientation[3];
        float m_fScalePivot[3];
        float m_fScalePivotTranslation[3];
        float m_fRotateAxis[3];

        NiTransformController* m_pkTransformController; 
        MyiTextureEffectManager* m_pkTextureEffectManager;

        MStringArray m_akParentLights;
        MStringArray m_akAffectedLights;
};

//---------------------------------------------------------------------------
inline NiNode *MyiNode::GetNode()
{
    if (m_spJointOrientation != 0)
        return m_spJointOrientation;

    return m_spNode;
}
//---------------------------------------------------------------------------
inline bool MyiNode::AnyOrientationsOrPivots(void)
{
    return (AnyOrientations() || AnyPivots() || AnyScalePivots());
}
//---------------------------------------------------------------------------
inline bool MyiNode::AnyPivots(void)
{
    if ( EquivelentToZero(m_fPivot[0], m_fPivot[1], m_fPivot[2]) &&
         EquivelentToZero(m_fPivotTranslation[0], m_fPivotTranslation[1], 
            m_fPivotTranslation[2]))
        return false;

    return true;
}
//---------------------------------------------------------------------------
inline bool MyiNode::AnyScalePivots(void)
{
    if ( EquivelentToZero(m_fScalePivot[0], m_fScalePivot[1], m_fScalePivot[2]) &&
         EquivelentToZero(m_fScalePivotTranslation[0], 
            m_fScalePivotTranslation[1], m_fScalePivotTranslation[2]))
        return false;

    return true;
}
//---------------------------------------------------------------------------
inline bool MyiNode::AnyOrientations(void)
{
    return !EquivelentToZero(m_fOrientation);
}
//---------------------------------------------------------------------------
inline bool MyiNode::AnyRotateAxis(void)
{
    return !EquivelentToZero(m_fRotateAxis);
}
//---------------------------------------------------------------------------

#endif 
