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

#include "MaxImmerse.h"
#include "NiMAXShader.h"

//---------------------------------------------------------------------------
// Actually shade the surface
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
void NiMAXShader::GetIllumParams( ShadeContext &sc, IllumParams &ip )
{
    ip.stdParams = SupportStdParams();
    ip.channels[S_BASE] = m_diffuse;
    ip.channels[S_DARK] = m_dark;
    ip.channels[S_DETAIL] = m_detail;
    ip.channels[S_DECAL] = m_decal;
    ip.channels[S_BUMP] = m_bump;
    ip.channels[S_GLOSS] = m_gloss;
    ip.channels[S_GLOW] = m_glow;
    ip.channels[S_REFLECTION] = m_reflection;
}

//---------------------------------------------------------------------------
void NiMAXShader::Illum(ShadeContext &sc, IllumParams &ip)
{
    LightDesc *pLight;
    Color lightCol;

    // Get our parameters our of the channels
    Color base      = ip.channels[ S_BASE ];
    Color dark      = ip.channels[ S_DARK ];
    Color detail    = ip.channels[ S_DETAIL ];
    Color decal     = ip.channels[ S_DECAL ];
    Color bump      = ip.channels[ S_BUMP ];
    Color gloss     = ip.channels[ S_GLOSS ];
    Color glow      = ip.channels[ S_GLOW ];
    Color reflection = ip.channels[ S_REFLECTION];

    ip.specIllumOut.Black();

    if (m_iApplyMode)
    {
        for (int i = 0; i < sc.nLights; i++) 
        {
            register float fNdotL, fDiffCoef;
            Point3 L;
            
            pLight = sc.Light(i);
#if MAX_RELEASE < 4000            
            if (pLight->Illuminate(sc, ip.N, lightCol, L, fNdotL, fDiffCoef)) 
#else
            if (pLight->Illuminate(sc, sc.Normal(), lightCol, L, fNdotL,
                fDiffCoef)) 
#endif
            {
                if (pLight->ambientOnly) 
                {
                    ip.ambIllumOut += lightCol;
                    continue;
                }
                
                if (fNdotL <= 0.0f) 
                    continue;
                
                if (pLight->affectDiffuse)
                    ip.diffIllumOut += fDiffCoef * lightCol;
                
                if (m_bSpecularOn && pLight->affectSpecular) 
                {
#if MAX_RELEASE < 4000
                    Point3 H = Normalize(L - ip.V);
                    float c = DotProd(ip.N, H);  
#else
                    Point3 H = Normalize(L - sc.V());
                    float c = DotProd(sc.Normal(), H);  
#endif
                    if (c > 0.0f) 
                    {
                        c = (float)pow(c, m_fShininess); 
                        // c * bright * lightCol;
                        ip.specIllumOut += c * lightCol; 
                    }
                }
            }
        }
    }
    else    
    {
        ip.ambIllumOut.Black();
        ip.diffIllumOut.White();
    }

    ip.ambIllumOut *= m_ambient;
    ip.diffIllumOut *= dark * (base * m_diffuse * detail);  // + decal;
    ip.selfIllumOut = m_emittance + glow + decal;
    ip.specIllumOut *= m_specular;

#if MAX_RELEASE >= 4000
//  ShadeTransmission(sc, ip, ip.channels[ID_RR], ip.refractAmt);
//  ShadeReflection( sc, ip, ip.channels[ID_RL] ); 
    CombineComponents( sc, ip ); 
#endif

}


//---------------------------------------------------------------------------
void NiMAXShader::AffectReflection(ShadeContext &sc, 
                                        IllumParams &ip, Color &rcol) 
{ 
    rcol *= m_specular; 
}

//---------------------------------------------------------------------------
// Called to combine the various color and shading components
void NiMAXShader::CombineComponents( ShadeContext &sc, IllumParams& ip )
{ 
//  ip.finalC = ip.finalOpac * 
//    (ip.ambIllumOut + ip.diffIllumOut  + ip.selfIllumOut)
//          + ip.specIllumOut + ip.reflIllumOut + ip.transIllumOut; 

    ip.finalC = (ip.ambIllumOut + ip.diffIllumOut +
        ip.selfIllumOut) + ip.specIllumOut;
}

//---------------------------------------------------------------------------
BOOL NiMAXShader::IsMetal() 
{ 
    return FALSE; 
}
//---------------------------------------------------------------------------

