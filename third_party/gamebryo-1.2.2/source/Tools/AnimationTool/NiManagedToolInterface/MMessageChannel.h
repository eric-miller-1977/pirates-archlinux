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

#pragma once

using namespace System::Collections;

namespace NiManagedToolInterface
{
    __gc public class MMessageChannel;

    // Delegates
    public __delegate void NewMessageEvent(MMessageChannel* pkChannel);

    __gc public class MMessageChannel
    {
    public:
        MMessageChannel(int iThisChannel);
        MMessageChannel(String* strName, int iThisChannel);
        ~MMessageChannel(void);

        void Add(String* strMessage);

        // Events
        __event void add_OnNewMessageEvent(NewMessageEvent* pkEvent);
        __event void remove_OnNewMessageEvent(NewMessageEvent* pkEvent);

        // Properties
        __property String* get_Name();
        __property void set_Name(String* strName);
        __property String* get_Message(int iIndex);
        __property void set_Message(int iIndex, String* strMessage);
        __property String* get_LatestMessage(); 
        __property ArrayList* get_MessageList();
        __property int get_ChannelID();
        __property String* get_Time(int iIndex);
        __property String* get_LatestTime();
        __property ArrayList* get_TimeList();
    
    protected:
        // Events.
        __event void raise_OnNewMessageEvent( MMessageChannel* pkChannel );

        // Delegates.
        NewMessageEvent* m_pkNewMessageDelegate;

    private:
        int m_iThisChannel;
        String* m_strName;
        ArrayList* m_alMessage; // Array of Strings
        ArrayList* m_alTime; // Array of Strings 
    };
}