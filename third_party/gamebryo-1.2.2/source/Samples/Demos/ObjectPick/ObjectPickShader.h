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

#ifndef OBJECTPICKSHADER_H
#define OBJECTPICKSHADER_H

#if !defined(_XBOX)
#include <NiDirectXVersion.h>
#endif  //#if !defined(_XBOX)

#include <NiD3DRendererHeaders.h>
#include <NiD3DShader.h>

class ObjectPickShader : public NiD3DShader
{
public:
    ObjectPickShader();
    virtual ~ObjectPickShader();

    // Override these functions to implement a custom pipeline...
    virtual unsigned int PreProcessPipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);
    virtual unsigned int SetupShaderPrograms(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, 
        const NiSkinPartition::Partition* pkPartition, 
        NiGeometryBufferData* pkBuffData, const NiPropertyState* pkState, 
        const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, 
        const NiBound& kWorldBound);
    virtual unsigned int PostProcessPipeline(NiGeometry* pkGeometry, 
        const NiSkinInstance* pkSkin, NiGeometryBufferData* pkBuffData, 
        const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
        const NiTransform& kWorld, const NiBound& kWorldBound);

    // ObjectPickData - tracks the color-geometry matches
    class ObjectPickData
    {
    public:
        const NiGeometry* m_pkGeometry;

        ObjectPickData* m_pkNext;
        ObjectPickData* m_pkPrev;

        ObjectPickData()
        {
            m_pkGeometry = 0;
            m_pkNext = 0;
            m_pkPrev = 0;
        };
    };

    // Usage functions
    void ResetGeometryIndex();
    void SetCurrentGeometry(NiGeometry* pkGeometry);
    ObjectPickData* GetPickData(unsigned int uiColor);

protected:
    bool CreateStagesAndPasses();
    bool PresetStages(NiD3DTextureStage* pkStage);

    //  Functions for accessing the color/object mapping
    unsigned int DetermineNextAvailableColor();
    void ResetGeometryArray();
    void ResetColorObjectMap();
    void AllocateObjectPickDataBlock();
    void FreeObjectPickData();

    // Color incrementing...
    static unsigned int ms_uiColorIncrement;
    unsigned int m_uiSetConstantsCount;
    unsigned int m_uiLastColor;
    unsigned int m_uiNextColor;

    // Current geometry being rendered
    NiGeometry* m_pkCurrentGeometry;

    static unsigned int ms_uiPickDataAllocBlockSize;
    ObjectPickData* m_pkObjectPickDataFreePool;

    NiTMap<unsigned int, ObjectPickData*>* m_pkColorObjectMap;

    unsigned int m_uiGeometryIndex;
    NiTArray<NiGeometry*> m_kGeometryArray;
};

typedef NiPointer<ObjectPickShader> ObjectPickShaderPtr;

#endif  //#ifndef OBJECTPICKSHADER_H
