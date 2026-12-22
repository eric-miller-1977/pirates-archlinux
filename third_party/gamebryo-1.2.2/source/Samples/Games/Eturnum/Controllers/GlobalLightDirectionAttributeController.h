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

#ifndef GLOBALLIGHTDIRECTIONATTRIBUTECONTROLLER_H
#define GLOBALLIGHTDIRECTIONATTRIBUTECONTROLLER_H

#include <NiTimeController.h>

class GlobalLightDirectionAttributeController : public NiTimeController
{
    NiDeclareRTTI;

public:
    GlobalLightDirectionAttributeController(const char* pcAttributeString);
    virtual ~GlobalLightDirectionAttributeController();

    virtual void Update(float fTime = 0.0f);

protected:
    // debugging
    virtual bool TargetIsRequiredType () const;

    char* m_pcAttributeString;
};

#endif
