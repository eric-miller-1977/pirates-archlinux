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

// NifPropertyWindowManager.h

#ifndef NIFPROPERTYWINDOWMANAGER_H
#define NIFPROPERTYWINDOWMANAGER_H

class CNifPropertyWindow;

class CNifPropertyWindowManager
{
    public:
        static CNifPropertyWindowManager* GetPropertyWindowManager();
        static void DestroyPropertyWindowManager();

        void CreatePropertyWindow(NiObject* pkObj);
        void KillAllPropertyWindows();
        void RemovePropertyWindow(CNifPropertyWindow* pkWindow);
        void UpdateAllVisiblePropertyWindows(bool bForceUpdate = false);

        CNifPropertyWindow* GetPropertyWindowForNiObject(NiObject* pkObj);
        void OnRemoveRoot();
        void OnDestroyScene();
        virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
        static void SendUpdateMessage(CView* pSender, LPARAM lHint, CObject* pHint);
    protected:
        static CNifPropertyWindowManager* ms_pkThis;
        float m_fLastTimeUpdated;
        CNifPropertyWindowManager();
        ~CNifPropertyWindowManager();
        NiTArray<CNifPropertyWindow*> m_kWindowsArray;
};

#endif  // #ifndef NIFPROPERTYWINDOWMANAGER_H
