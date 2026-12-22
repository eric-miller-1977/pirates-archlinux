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

// Dot3BumpMapping

// This contains the position of the light source in world space.
// The semantic “GLOBAL” indicates that this value is set and
// retrieved through the global constant map.
float3 WorldSpaceLightPos   : GLOBAL;

// These matrices contain the pre-defined values of the world view 
// projection and inverse world transforms, respectively.  The 
// semantic “WORLDVIEWPROJECTION” is used in EffectEdit, and is 
// respected by Gamebryo as well.  The semantic “INVWORLD” is a 
// Gamebryo-only semantic.
float4x4 WorldViewProj      : WORLDVIEWPROJECTION;
float4x3 InvWorld           : INVWORLD;

// This is the normal map.  With no annotations, Gamebryo assumes
// that the source of the texture will be found in the next available
// shader map slot on the object.  Since this is the first texture,
// it will look in shader map slot 0.  If an additional texture were
// defined, that one would be assumed to reside in shader map slot 1.
texture NormalMap;

// Structure representing the output of the vertex shader.  The 
// transformed position goes in Pos, the object-space light direction
// goes in Diff, and the vertex’s texture coordinates go into Tex0.
struct VS_OUTPUT
{
    float4  Pos     : POSITION;
    float3  Diff    : COLOR0;
    float2  Tex0    : TEXCOORD0;
};

// HLSL vertex shader program.  It expects a position and one set of
// 2D texture coordinates, and returns a VS_OUTPUT structure.
VS_OUTPUT VS(
    float3 Pos  : POSITION, 
    float2 Tex  : TEXCOORD0)
{
    // Initialize the structure to be output
    VS_OUTPUT Out = (VS_OUTPUT)0;

    // Transform the light position from world space into
    // object space.
    float3 vLightPos = mul(WorldSpaceLightPos, InvWorld);

    // Calculate the direction of the light from the input vertex.
    // In this model, object space is the same as tangent space.
    float3 vLightDir = vLightPos - Pos;
    
    // Normalize the light direction.
    float3 vNormLightDir = normalize(vLightDir);

    // Scale and bias the light direction so its values will range 
    // between 0 to 1.  This allows the vector to be stored in a 
    // color register, so a pixel shader will not be necessary.
    float3 vBiasedLightDir = vNormLightDir * 0.5f + 0.5f;

    // Transform the position into screen space.
    Out.Pos  = mul(float4(Pos, 1), WorldViewProj);

    // Copy the light direction into the diffuse color register.
    Out.Diff = vBiasedLightDir;

    // Copy the texture coordinates.
    Out.Tex0 = Tex;
    
    return Out;
}

// This technique contains all the information needed to perform
// the bump mapping effect.  It will be transformed into a
// Gamebryo shader for application to a piece of geometry.
technique Dot3BumpMapping
{
    // Only one pass is needed.
    pass p0
    {
        // Set up the required render states.  
        Lighting   = False;
        AlphaBlendEnable = False;

        // Compile the HLSL shader listed above using to 
        // Vertex Shader 1.1 target.  
        VertexShader = compile vs_1_1 VS();

        // Set up the texture stage states.  This technique
        // requires only one stage, which performs a dot product
        // between the surface normal stored in the normal map
        // and the light direction, which has been calculated in
        // the vertex shader and stored in the diffuse color 
        // register.
        Texture[0]   = (NormalMap);
        ColorOp[0]   = DotProduct3;
        ColorArg1[0] = Texture;
        ColorArg2[0] = Diffuse;
        
        // Set up the sampler states for the normal map.
        AddressU[0]  = Wrap;
        AddressV[0]  = Wrap;
        AddressW[0]  = Wrap;
        MagFilter[0] = Linear;
        MinFilter[0] = Linear;
        MipFilter[0] = None;
    }
}
