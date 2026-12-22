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

#ifndef CHOOSEACTORROOTDIALOG_H
#define CHOOSEACTORROOTDIALOG_H

class ChooseActorRootDialog : public NiDialog
{
public:
    ChooseActorRootDialog(NiModuleRef hInstance, NiWindowRef hParent);

    NiTSet<NiAVObject*>* m_pkActorRoots;
    NiAVObject* m_pkSelectedActorRoot;

protected:
    virtual void InitDialog();
    virtual BOOL OnCommand(int iWParamLow, int iWParamHigh, long lParam);
    virtual void OnClose();

    void HandleOK();
};

#endif  // #ifndef CHOOSEACTORROOTDIALOG_H
