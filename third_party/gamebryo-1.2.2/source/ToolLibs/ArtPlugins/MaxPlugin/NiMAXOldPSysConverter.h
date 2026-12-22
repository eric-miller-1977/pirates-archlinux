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

#ifndef NIMAXOLDPSYSCONVERTER_H
#define NIMAXOLDPSYSCONVERTER_H

#include "NiMAX.h"
#include "NiMAXConverter.h"
#define NUM_MAX_PARTICLE_COLOR_KEYS 6

//---------------------------------------------------------------------------
class NiMAXOldPSysConverter
{
public:
    NiMAXOldPSysConverter(TimeValue kAnimStart, TimeValue kAnimEnd);
    ~NiMAXOldPSysConverter() {};

    static bool IsPSys(INode* pkMaxNode);

    int Convert(Interface* pkIntf, INode* pkMaxNode, NiNode* pkParent, 
        ScaleInfo* pkParentScale);

    static void Finish(NiNode* pkNode);
private:
    class NiPSysDesc
    {
    public:
        float m_fSpeed;
        float m_fSpeedVar;
        float m_fDirDeclination;
        float m_fDirDeclinationVar;
        float m_fDirPlanarAngle;
        float m_fDirPlanarAngleVar;

        float m_fSize;
        float m_fSizeVar;

        float m_fEmitStart;
        float m_fEmitStop;

        float m_fBirthRate;
        float m_fLifeSpan;
        float m_fLifeSpanVar;
        bool m_bUseBirthRate;
        bool m_bSpawnOnDeath;

        float m_fEmitterWidth;
        float m_fEmitterHeight;
        float m_fEmitterDepth;

        INode* m_pkEmitter;

        bool m_bDieOnCollide;
        bool m_bSpawnOnCollide;
        unsigned short m_usNumGenerations;
        float m_fPercentageSpawned;
        unsigned short m_usMultiplier;
        float m_fSpeedChaos;
        float m_fDirChaos;

        unsigned short m_usNumParticles;

        // ... emitter and particle modifier data...
        float m_fGrowFor;
        float m_fFadeFor;

        // There are at most three color keys from the color age material and
        // three values from the color opacity material
        NiLinColorKey* m_pkColors;
        unsigned int m_uiNumColorKeys;
        bool m_bColorAges;

        unsigned short m_usNumMeshes;
        NiAVObjectPtr* m_pspMeshes;

        float m_fSpinTime;
        float m_fSpinTimeVar;
        bool m_bRandomSpinAxis;
        NiPoint3 m_kSpinAxis;
        float m_fSpinAxisVar;

        float m_fSpinPhase;
        float m_fSpinPhaseVar;

        unsigned short m_usNumFrags;
        NiPoint3* m_pkPos;
        NiPoint3* m_pkVel;
        NiTriShapePtr* m_pspFrag;
    };

    void InitPSys(NiPSysDesc* pkDesc);
    void FreeDesc(NiPSysDesc* pkDesc);

    int ExtractOldPSys(INode* pkMaxNode, SimpleParticle* pkPart, 
        NiPSysDesc* pkDesc);
    int ExtractPCloud(INode* pkMaxNode, Interface* pkIntf, 
        SimpleParticle* pkPart, NiPSysDesc* pkDesc, ScaleInfo* pkParentScale);
    int ExtractSuperSpray(Interface* pkIntf, SimpleParticle* pkPart, 
        NiPSysDesc* pkDesc, ScaleInfo* pkParentScale);
    int ExtractBlizzard(Interface* pkIntf, SimpleParticle* pkPart, 
        NiPSysDesc* pkDesc, ScaleInfo* pkParentScale);
    int ExtractPArray(INode* pkMaxNode, NiNode* pkNode, Interface* pkIntf, 
        SimpleParticle* pkPart, NiPSysDesc* pkDesc, ScaleInfo* pkParentScale);

    int ExtractForces(Interface* pkIntf, INode* pkMaxNode, 
        NiParticleSystemController* pkPSystem, NiPSysDesc* pkDesc, 
        ScaleInfo* pkParentScale);

    int BuildFlake(NiTriShape** ppResult, float fSize);
    
    NiParticleSystemController* CreatePSys(NiPSysDesc* pkDesc);

    TimeValue m_kAnimStart;
    TimeValue m_kAnimEnd;

    class ParticleEmitterInfo 
    {
    public:
        NiParticleSystemController* pkControl;
        INode* pkEmitter;
    };

    static NiTPointerList<ParticleEmitterInfo*> ms_kEmitterList;

    static void RecursiveFinish(NiNode* pkNode, NiNode* pkRoot);
};
//---------------------------------------------------------------------------

#endif

