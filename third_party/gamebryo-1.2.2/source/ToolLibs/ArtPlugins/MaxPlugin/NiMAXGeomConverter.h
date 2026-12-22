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

#ifndef NIMAXGEOMCONVERTER_H
#define NIMAXGEOMCONVERTER_H

#include "NiMAX.h"

#include <NiOptVertex.h>

class NiMAXGeomConverter
{
public:
    static Modifier *FindModifier(Object *pObj, Class_ID kModID);
#ifndef NO_CSTUDIO
    
    // NtBoneData stores the bone information for a single NiTriShape vertex
    typedef struct NtBoneData
    {
        INode *pBone;
        unsigned int uiBoneIndex;   // pBone's index into the NiBoneList
        float fWeight;

        struct NtBoneData *pNext;
    } NtBoneData;
    
    typedef struct NtPointTracker;

    // NiBoneList is a very simple list class to help in
    // switching from bones indexed by vertices to vertices
    // indexed by bones. If time permits it should be replaced
    // with sometime that has:
    //      a fast insert (checking for prior copies) that
    //      always returns a unique index
    // A think a slightly modified hash table would be ideal
    class NiBoneList
    {
    public:
        NiBoneList(unsigned int uiTableSize);
        ~NiBoneList();
        
        unsigned int AddBone(INode *pBone, NtPointTracker *pTracker);
        unsigned int GetNumBones();
        
        class NtBoneEle
        {
        public:
            INode *pNode;
            unsigned int uiID;
            NiTransform initXform;
            NtBoneEle *pNext;
        };

        NtBoneEle* GetBoneEle(NtBoneData *pBoneData);
        
        NtBoneEle **m_ppBones;
        unsigned int m_uiTableSize;
        unsigned int m_uiNumBones;
    };

    // A NtPointTracker provides the information required to create a Skin.
    // The ppBoneData array contains a list of bones that influence each 
    // vertex.
    // The pBoneList contains a list of all the bones in ppBoneData
    typedef struct NtPointTracker
    {
        Modifier *pMod;
        IPhysiqueExport *pPExport;
        IPhyContextExport *pMCExport;
        
        unsigned int uiNumVerts;
        NtBoneData **ppBoneData;    // a [uiNumVerts] array of NtBoneData *

        NiBoneList *pBoneList;      // a list off all the bones in ppBoneData
        NiTransform kSkinInitTM;
        INode* pkSkin;

        bool bInvalid;
    } NtPointTracker;


    static void TrackInit(NtPointTracker *pTracker, 
                          unsigned int uiNumVerts);
    static void TrackDelete(NtPointTracker *pTracker);
    static void TrackVert(NtPointTracker *pTracker, 
                          int iIndex);
    static void TrackExtractInfo(NtPointTracker *pTracker, 
                                 NiOptVertex *pVertices,
                                 unsigned int uiNumVerts,
                                 unsigned short *pRemapping,
                                 unsigned int *pNumBones,
                                 INode ***pppBones,
                                 INode **ppRootParent,
                                 NiTransform** ppInitXforms,
                                 NiTransform* pkRootParentToSkin);

#else
    typedef void* NtPointTracker;
#endif

    static void ConvertSkin(ISkin* pkSkinMod, NiOptVertex* pkVertices,
        unsigned int uiNumVerts, unsigned short* pusRemapping,
        unsigned int& uiNumBones, INode**& ppkBones, INode*& pkRootParent,
        NiTransform*& pkInitXforms, NiTransform& kRootParentToSkin,
        INode* pkMaxNode, bool bRigidVertices);

    static NiTPointerList<NiSkinInstance *> m_skinList2;

    static void Init();
    static int Finish(NiNode *pRoot, TimeValue animStart);
    static void Shutdown();

    //
    // Skin and bones
    //
    static void ResolveBones(NiSkinInstance *pSkin);

private:
};

#include "NiMAXGeomConverter.inl"

#endif