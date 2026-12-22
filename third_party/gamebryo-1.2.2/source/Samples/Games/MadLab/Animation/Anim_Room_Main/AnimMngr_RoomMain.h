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
#ifndef ANIMMNGR_ROOMMAIN_H
#define ANIMMNGR_ROOMMAIN_H

#include "AnimationManager.h"

// A base class for animation management
class AnimMngr_RoomMain : public AnimationManager
{
public:
    enum
    {
        ROOMMAIN_ANIM_FLOOR_RAISE = 0,
        ROOMMAIN_ANIM_FLOOR_LOWER,
        ROOMMAIN_ANIM_COUNT
    };

protected:
    AnimMngr_RoomMain();

public:
    virtual ~AnimMngr_RoomMain();

    static AnimationManager* Create(NiNode* pkRootNode);

    virtual bool Initialize(NiNode* pkRootNode);

protected:
    virtual bool RetrieveSequences(NiStream& kStream);

    static char* ms_apszKeyframeFiles[ROOMMAIN_ANIM_COUNT];
};

#endif  //ANIMMNGR_ROOMMAIN_H
