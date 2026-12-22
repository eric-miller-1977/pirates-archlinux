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


#ifndef MUITOGGLETRAJECTORYCOMMAND_H
#define MUITOGGLETRAJECTORYCOMMAND_H

#include "MUICommand.h"

namespace NiManagedToolInterface
{
    public __gc class MUIToggleTrajectoryCommand : public MUICommand
    {
    public:
        MUIToggleTrajectoryCommand();
        virtual String* GetName();
        virtual bool Execute(MUIState* pkState);
        virtual void DeleteContents();
        virtual void RefreshData();
        
        virtual bool IsToggle();
        virtual bool GetActive();
        virtual bool GetEnabled();
        virtual MUICommand::CommandType GetCommandType();
        virtual void Update(float fTime);
        virtual void ResetTrajectory();
    protected:
        void AttachTrajectory();
        NiLines* GetTrajectory();
        unsigned int m_uiTrajectoryIdx;
        bool m_bOn;
        float m_fLastTime;
        unsigned int m_uiNextVertex;
    };

}

#endif  // #ifndef MUITOGGLETRAJECTORYCOMMAND_H
