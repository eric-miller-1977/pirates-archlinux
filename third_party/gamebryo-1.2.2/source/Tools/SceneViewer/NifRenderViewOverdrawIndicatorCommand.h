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

// NifRenderViewOverdrawIndicatorCommand.h

#ifndef NIFRENDERVIEWOVERDRAWINDICATORCOMMAND_H
#define NIFRENDERVIEWOVERDRAWINDICATORCOMMAND_H

#include "NifRenderViewUICommand.h"

class CNifRenderView;

class CNifRenderViewOverdrawIndicatorCommand : public CNifRenderViewUICommand
{    
    public:
        CNifRenderViewOverdrawIndicatorCommand();
        ~CNifRenderViewOverdrawIndicatorCommand();
        bool Execute(CNifRenderView* pkView);
        virtual char* GetIDString() {return "OverdrawIndicator";};
        static void CleanUp();
        
    protected:
        void CreateOverdrawIndicator();
        void SetOverdraw(bool bEnable);
        static NiWindowRef m_kWnd;
        static int m_iMsgID;

        NiStencilProperty* GetStencilProperty(NiNode* pkScene);
        
        // support for overdraw metering
        static NiScreenPolygonPtr ms_spBlueLevel;
        static NiScreenPolygonPtr ms_spGreenLevel;
        static NiScreenPolygonPtr ms_spYellowLevel;
        static NiScreenPolygonPtr ms_spRedLevel;
        static NiScreenPolygonPtr ms_spWarning;
        static NiStencilPropertyPtr ms_spStencil;

        NiCameraPtr m_spCamera;
        NiNodePtr m_spScene;
        CNifRenderView* m_pkView;
};

#endif  // #ifndef NIFRENDERVIEWOVERDRAWINDICATORCOMMAND_H
