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

// NifAnimationInfo.h

#ifndef NIFANIMATIONINFO_H
#define NIFANIMATIONINFO_H

#define UNINITIALIZED_FLOAT 999999999.0f
#define UNINITIALIZED_UINT   (unsigned int) -1

class CNifAnimationInfo
{
    public:
        CNifAnimationInfo();
        ~CNifAnimationInfo();

        void CollectData(NiNode* pkRoot);
        unsigned int GetNumberOfControllers();
        unsigned int GetNumberOfKeyframes();
        float GetMinTime();
        float GetMaxTime();


    protected:

        void Add(NiTimeController* pkController);

        void AddInfo(NiTimeController* pkController);
        void AddInterpInfo(NiInterpController* pkController);
        void AddUVInfo(NiUVController* pkController);
    
        void FindAndAdd(NiObjectNET* pkRoot);
        float m_fMinTime;
        float m_fMaxTime;
        unsigned int m_uiKeyframeCount;
        unsigned int m_uiControllerCount;
};

#endif  // #ifndef NIFANIMATIONINFO_H
