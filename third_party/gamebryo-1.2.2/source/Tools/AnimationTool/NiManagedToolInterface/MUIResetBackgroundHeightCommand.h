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


#ifndef MUIRESETBACKGROUNDHEIGHTCOMMAND_H
#define MUIRESETBACKGROUNDHEIGHTCOMMAND_H

#include "MUICommand.h"

namespace NiManagedToolInterface
{
    public __gc class MUIResetBackgroundHeightCommand : public MUICommand
    {
    public:
        MUIResetBackgroundHeightCommand();
        virtual String* GetName();
        virtual bool Execute(MUIState* pkState);
        virtual void DeleteContents();
        virtual void RefreshData();
        virtual bool GetEnabled();
        
        virtual MUICommand::CommandType GetCommandType();
    protected:
        float m_fSceneHeight;
    };

}

#endif  // #ifndef MUIRESETBACKGROUNDHEIGHTCOMMAND_H
