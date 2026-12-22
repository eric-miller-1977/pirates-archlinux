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

// NormalMap

// This is the normal map.  With no annotations, Gamebryo assumes
// that the source of the texture will be found in the next available
// shader map slot on the object.  Since this is the first texture,
// it will look in shader map slot 0.  If an additional texture were
// defined, that one would be assumed to reside in shader map slot 1.
texture NormalMap;

// This technique contains all the information needed to display the
// normal map.  It will be transformed into a Gamebryo shader for 
// application to a piece of geometry.
technique NormalMap
{
    // Only one pass is needed.
    pass p0
    {
        // Set up the required render states.  
        Lighting   = False;
        AlphaBlendEnable = False;

        // Set up the texture stage states.  This technique
        // requires only one stage, which simply passes through the
        // color from the normal map.
        Texture[0]   = (NormalMap);
        ColorOp[0]   = SelectArg1;
        ColorArg1[0] = Texture;
        
        // Set up the sampler states for the normal map.
        AddressU[0]  = Wrap;
        AddressV[0]  = Wrap;
        AddressW[0]  = Wrap;
        MagFilter[0] = Linear;
        MinFilter[0] = Linear;
        MipFilter[0] = None;
    }
}
