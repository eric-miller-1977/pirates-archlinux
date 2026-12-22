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


#ifndef MUITOGGLESCENELIGHTSCOMMAND_H
#define MUITOGGLESCENELIGHTSCOMMAND_H

#include "MUICommand.h"

namespace NiManagedToolInterface
{
    public __gc class MUIToggleSceneLightsCommand : public MUICommand
    {
    public:
        MUIToggleSceneLightsCommand();
        virtual String* GetName();
        virtual bool Execute(MUIState* pkState);
        virtual void DeleteContents();
        virtual void RefreshData();
        
        virtual bool IsToggle();
        virtual bool GetActive();
        virtual bool GetEnabled();
        virtual MUICommand::CommandType GetCommandType();
    protected:
        NiNode* CreateDefaultLights();
        void AttachSceneLights();
        NiDirectionalLight* GetDirLight1();
        NiDirectionalLight* GetDirLight2();
        unsigned int m_uiSceneLightsIdx;
        bool m_bOn;
    };

}

#endif  // #ifndef MUITOGGLESCENELIGHTSCOMMAND_H
