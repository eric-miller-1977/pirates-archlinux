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

#ifndef EDGEKEY_H
#define EDGEKEY_H

class EdgeKey
{
public:
    // Required functions for TKEY in the NiTMapBase<TKEY,TVALUE> template
    // class.
    EdgeKey (int iV0 = -1, int iV1 = -1);
    EdgeKey (const EdgeKey& kKey);
    EdgeKey& operator=(const EdgeKey& kKey);
    bool operator==(const EdgeKey& kKey) const;
    operator long();

    int m_aiV[2];
};

#endif
