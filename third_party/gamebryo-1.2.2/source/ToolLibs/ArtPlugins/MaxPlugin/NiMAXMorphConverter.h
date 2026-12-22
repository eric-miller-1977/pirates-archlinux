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

#ifndef NIMAXMORPHCONVERTER_H
#define NIMAXMORPHCONVERTER_H

#include "NiMAX.h"
#include "NiMAXConverter.h"
#include "NiTHash.h"

//---------------------------------------------------------------------------
class NiMAXMorphConverter
{
public:
    NiMAXMorphConverter(TimeValue animStart, TimeValue animEnd);
    ~NiMAXMorphConverter() {};

    static bool IsMorphObject(INode *pMaxNode);

    int Convert(INode *pMaxNode, 
                NiNode *pCurNode, 
                ScaleInfo *pParentScale);

    static void Preprocess(INode* pNode);
    static void Postprocess(INode* pNode);

    static void Init();
    static void Shutdown();

private:
    TimeValue m_animStart, m_animEnd;

    static Modifier *FindMorpherModifier(Object *pObj);
    bool ConvertBaseObject(INode *pMaxNode,
                                      NiNode *pNode,
                                      ScaleInfo *pParentScale,
                                      unsigned short **& ppVertexRemapping,
                                      NiAVObject**& ppRemapTargets,
                                      unsigned int& uiNumRemapTargets);
    void ConvertMorpher(MorphR3 *pMorpher, INode *pMaxNode,
                        NiNode *pCurNode,
                        ScaleInfo *pParentScale);

    static NiTHash<NiAVObjectPtr> m_MorphHTab;

    static void *m_pUserData;
};


#endif

