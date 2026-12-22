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

// NifRenderViewUICommand.h

#ifndef NIFRENDERVIEWUICOMMAND_H
#define NIFRENDERVIEWUICOMMAND_H

class CNifRenderView;

class CNifRenderViewUICommand
{
    public:
        virtual ~CNifRenderViewUICommand() {};
        virtual bool Execute(CNifRenderView* pkView) = 0;
        virtual char* GetIDString() {return "NULL";};
};

#endif  // #ifndef NIFRENDERVIEWUICOMMAND_H
