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

#ifndef MYIOLDPARTICLESYTEM_H
#define MYIOLDPARTICLESYTEM_H


#include <NiSmartPointer.h>
#include <NiTexturingProperty.h>
#include "MyiObject.h"


// Forward Declarations
class NiParticleSystemController;
class NiParticles;
class kMDtEmitter;
class kMDtParticles;
class NiPoint3;
class MyiTextureManager;
class MyiMaterialManager;
class kMDtCollider;


class MyiOldParticleSystem : public MyiObject
{
public:
    MyiOldParticleSystem(int iEmitterID, int iParticlesID, 
        MyiMaterialManager* pkMaterialManager, 
        MyiTextureManager* pkTextureManager);
    MyiOldParticleSystem();
    ~MyiOldParticleSystem();


    int GetParticleSystemEmitterID();
    int GetParticleSystemParticlesID();
    NiParticleSystemController *GetParticleSystemController();
    NiParticles* GetParticles();

protected:

    void CreateDirectional();

    void CreateOmni();

    void CreateSurface();

    void CreateCurve();

    void CreateVolume();

    void CreateForces();

    void CreateColliders();

    void CreateSphericalCollider(kMDtCollider* pCollider);

    void CreatePlanarCollider(kMDtCollider* pCollider);

    void InitializeWorldVariables();

    bool CreateMultiTexture( int iMaterialID,
        MyiTextureManager* pkTextureManager,
        NiTexturingProperty *&pTexturingProperty,
        bool &bNeedsAlphaProperty);

    bool CreateMultiTextureForType( int iMaterialID,
        MyiTextureManager* pkTextureManager,
        NiTexturingProperty *&pTexturingProperty,
        char *szType,
        bool &bNeedsAlphaProperty);

    void CreateMaterialAndTexture(MyiMaterialManager* pkMaterialManager, 
        MyiTextureManager* pkTextureManager);

    NiTexturingProperty::ClampMode MyiOldParticleSystem::GetClampMode(int iTextureID);

    void CreateFlipBookProperty(int iMaterialID, int iTextureID, char* szType, 
        MyiTextureManager* pkTextureManager, NiTexturingProperty::Map *pMap, 
        NiTexturingProperty *pTexturingProperty);

    void CheckForAnimatedColor();
     
    void CheckForGrowFade();

    void CheckForRotation();

    bool CreateGeometryParticles(int iNumParticles);
    void CreateAutoNormalParticles(int iNumParticles);

    void SetControllerTimes();

    NiParticleSystemController* m_pParticleSystemController;
    NiParticles*                m_pParticles;
    int                         m_iPSystemEmitterID;
    int                         m_iPSystemParticlesID;

    kMDtEmitter* m_pMDtEmitter; 
    kMDtParticles* m_pMDtParticles;

        // Internal Temporary Variables
    float m_fWorldTranslateX;
    float m_fWorldTranslateY; 
    float m_fWorldTranslateZ;
    float m_fWorldRotateX;
    float m_fWorldRotateY;
    float m_fWorldRotateZ;


};


#endif 
