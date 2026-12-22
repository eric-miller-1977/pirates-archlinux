%{
#if defined(_XBOX)
    #include <xtl.h>
#else   //#if defined(_XBOX)
    #include "windows.h"
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <math.h>
    #include <malloc.h>
#endif  //#if defined(_XBOX)
    #include "NSFTextFile.h"
    #include "NSFParsedShader.h"

    #include <NiD3DDefines.h>
    #include <NiD3DShaderFactory.h>
    
    #include <NSBStateGroup.h>
    #include <NSBRenderStates.h>
    #include <NSBStageAndSamplerStates.h>

    #include <NSBShader.h>
    #include <NSBAttributeTable.h>
    #include <NSBPackingDef.h>
    #include <NSBImplementation.h>
    #include <NSBStateGroup.h>
    #include <NSBConstantMap.h>
    #include <NSBPass.h>
    #include <NSBTextureStage.h>
    
    #include <NSBUserDefinedDataSet.h>
    
    #include <NiD3DUtils.h>
    #include <NiD3DTextureStage.h>
    
    void NSFParsererror2 (char *s);
    void NSFParsererror  (char *s);
    int  yylex    (void);

    NSFTextFile* g_pkFile = 0;
    
    extern int NSFParserGetLineNumber();

//    #define _ENABLE_DEBUG_STRING_OUT_
    char g_szDSO[1024];
    bool g_bFirstDSOFileAccess = true;
    int g_iDSOIndent = 0;
    FILE* g_pfDSOFile = 0;
    void DebugStringOut(char* pszOut, bool bIndent = true);

    #define YYDEBUG                 1
    #define NSFParsererror_VERBOSE  1
    #define YYERROR_VERBOSE         1

    #define ERR_INVALID_ENUM    "Invalid enumerant"
    #define ERR_INVALID_COMMAND "Invalid command in block"

    // NDL
    #define FLOAT_ARRAY_SIZE        64

    unsigned int    g_uiFloatValues;
    float           g_afValues[FLOAT_ARRAY_SIZE];
    
    unsigned int ResetFloatValueArray(void);
    unsigned int AddFloatToValueArray(float fValue);
    
    void ResetFloatRangeArrays(void);
    unsigned int AddFloatToLowArray(float fValue);
    unsigned int AddFloatToHighArray(float fValue);
    
    // Ranges
    bool g_bRanged;
    unsigned int g_uiLow, g_uiHigh;
    unsigned int g_uiLowFloatValues;
    float g_afLowValues[FLOAT_ARRAY_SIZE];
    unsigned int g_uiHighFloatValues;
    float g_afHighValues[FLOAT_ARRAY_SIZE];
    
    typedef enum
    {
        CONSTMAP_VERTEX = 0,
        CONSTMAP_PIXEL
    } NiConstantMapMode;
    
    NiConstantMapMode g_eConstMapMode;
    unsigned int g_uiCurrentPlatforms;
    bool g_bConstantMapPlatformBlock = false;
    
    unsigned int DecodeAttribTypeString(char* pszAttribType);
    unsigned int DecodePlatformString(char* pszPlatform);
    bool AddGlobalAttributeToConstantMap(char* pszName, 
        unsigned int uiRegisterStart, unsigned int uiRegisterCount);
    bool SetupOperatorEntry(char* pszName, int iRegStart, int iRegCount, 
        char* pszEntry1, int iOperation, char* pszEntry2, bool bInverse, 
        bool bTranspose);
    NiShaderAttributeDesc::AttributeType DetermineOperatorResult(
        int iOperation, NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultMultiply(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultDivide(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultAdd(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);
    NiShaderAttributeDesc::AttributeType DetermineResultSubtract(
        NiShaderAttributeDesc::AttributeType eType1, 
        NiShaderAttributeDesc::AttributeType eType2);

    NiTPointerList<NSFParsedShader*> g_kParsedShaderList;
    NSFParsedShader* g_pkCurrShader = 0;

    // Binary Shader
    NSBShader* g_pkCurrNSBShader = 0;
    // Attribute Table
    bool g_bGlobalAttributes = false;
    NSBAttributeTable* g_pkCurrAttribTable = 0;
    // Packing Definition
    unsigned int g_uiCurrPDStream = 0;    
    bool g_bCurrPDFixedFunction = false;
    NSBPackingDef* g_pkCurrPackingDef = 0;
    // Requirements
    NSBRequirements* g_pkCurrRequirements = 0;
    // Implementation
    unsigned int g_uiCurrImplementation = 0;
    NSBImplementation* g_pkCurrImplementation = 0;
    // RenderState Group
    NSBStateGroup* g_pkCurrRSGroup = 0;
    // ConstantMap
    NSBConstantMap* g_pkCurrConstantMap = 0;
    // Pass
    unsigned int g_uiCurrPassIndex = 0;
    NSBPass* g_pkCurrPass = 0;
    // TextureStage
    NSBTextureStage* g_pkCurrTextureStage = 0;

    unsigned int g_uiCurrStateState = 0;
    unsigned int g_uiCurrStateValue = 0;    

    NSBUserDefinedDataSet* g_pkCurrUDDataSet = 0;
    NSBUserDefinedDataBlock* g_pkCurrUDDataBlock = 0;
    
%}

%union 
{
    float fval;
    int   ival;
    char* sval;
    unsigned int uival;
    unsigned long  dword;
    unsigned short word;
    unsigned char  byte;
    bool bval;
    unsigned int vers;
}

%start shader_file

%token EOLN PATH L_ACCOLADE R_ACCOLADE
%token L_PARENTHESE R_PARENTHESE
%token L_BRACKET R_BRACKET
%token L_ANGLEBRACKET R_ANGLEBRACKET
%token OR
%token ASSIGN
%token COMMA
%token UNDERSCORE
%token ASTERIK FORWARDSLASH PLUS MINUS

%token <dword> N_HEX
%token <fval>  N_FLOAT
%token <ival>  N_INT
%token <sval>  N_STRING
%token <sval>  PATH
%token <sval>  N_QUOTE
%token <bval>  N_BOOL
%token <vers>  N_VERSION

%token NSFSHADER

%token ARTIST HIDDEN SAVE

%token ATTRIBUTES GLOBALATTRIBUTES ATTRIB
%token ATTRIB_BOOL ATTRIB_STRING ATTRIB_UINT 
%token ATTRIB_FLOAT ATTRIB_POINT2 ATTRIB_POINT3 ATTRIB_POINT4
%token ATTRIB_MATRIX3 ATTRIB_TRANSFORM ATTRIB_COLOR
%token ATTRIB_TEXTURE

%token PACKINGDEF

%token PD_STREAM
%token PD_FIXEDFUNCTION

%token PDP_POSITION PDP_BLENDWEIGHTS PDP_BLENDINDICES PDP_NORMAL
%token PDP_POINTSIZE PDP_COLOR PDP_COLOR2
%token PDP_TEXCOORD0 PDP_TEXCOORD1 PDP_TEXCOORD2 PDP_TEXCOORD3
%token PDP_TEXCOORD4 PDP_TEXCOORD5 PDP_TEXCOORD6 PDP_TEXCOORD7
%token PDP_POSITION2 PDP_NORMAL2
%token PDP_TANGENT PDP_BINORMAL
%token PDP_EXTRADATA

%token PDT_FLOAT1 PDT_FLOAT2 PDT_FLOAT3 PDT_FLOAT4
%token PDT_UBYTECOLOR
%token PDT_SHORT1 PDT_SHORT2 PDT_SHORT3 PDT_SHORT4
%token PDT_UBYTE4
%token PDT_NORMSHORT1 PDT_NORMSHORT2 PDT_NORMSHORT3 PDT_NORMSHORT4
%token PDT_NORMPACKED3
%token PDT_PBYTE1 PDT_PBYTE2 PDT_PBYTE3 PDT_PBYTE4
%token PDT_FLOAT2H
%token PDT_NORMUBYTE4 PDT_NORMUSHORT2 PDT_NORMUSHORT4
%token PDT_UDEC3 PDT_NORMDEC3
%token PDT_FLOAT16_2 PDT_FLOAT16_4

%token PDTESS_DEFAULT
%token PDTESS_PARTIALU PDTESS_PARTIALV
%token PDTESS_CROSSUV PDTESS_UV
%token PDTESS_LOOKUP PDTESS_LOOKUPPRESAMPLED

%token PDU_POSITION
%token PDU_BLENDWEIGHT PDU_BLENDINDICES
%token PDU_NORMAL
%token PDU_PSIZE
%token PDU_TEXCOORD
%token PDU_TANGENT PDU_BINORMAL
%token PDU_TESSFACTOR
%token PDU_POSITIONT
%token PDU_COLOR
%token PDU_FOG
%token PDU_DEPTH
%token PDU_SAMPLE

%token RENDERSTATES

%token CMDEFINED CMATTRIBUTE CMCONSTANT CMGLOBAL CMOPERATOR
%token VSCONSTANTMAP VSPROGRAM
%token PSCONSTANTMAP PSPROGRAM
%token PROGRAM ENTRYPOINT SHADERTARGET SOFTWAREVP
%token BONEMATRIX3 BONEMATRIX4
%token SKINBONEMATRIX3 SKINBONEMATRIX4

%token REQUIREMENTS
%token VSVERSION
%token PSVERSION
%token USERVERSION
%token PLATFORM
%token BONESPERPARTITION
%token BINORMALTANGENTMETHOD
%token NBTMETHOD_NONE
%token NBTMETHOD_NI
%token NBTMETHOD_MAX
%token NBTMETHOD_ATI

%token USERDEFINEDDATA

%token IMPLEMENTATION

%token CLASSNAME

%token PASS

%token STAGE
%token TSS_TEXTURE
%token TSS_COLOROP 
%token TSS_COLORARG0
%token TSS_COLORARG1
%token TSS_COLORARG2
%token TSS_ALPHAOP
%token TSS_ALPHAARG0
%token TSS_ALPHAARG1
%token TSS_ALPHAARG2
%token TSS_RESULTARG
%token TSS_CONSTANT
%token TSS_BUMPENVMAT00
%token TSS_BUMPENVMAT01
%token TSS_BUMPENVMAT10
%token TSS_BUMPENVMAT11
%token TSS_BUMPENVLSCALE
%token TSS_BUMPENVLOFFSET
%token TSS_TEXCOORDINDEX
%token TSS_TEXTURETRANSFORMFLAGS
%token TSS_TEXTRANSMATRIX

%token TTFF_DISABLE 
%token TTFF_COUNT1 TTFF_COUNT2 TTFF_COUNT3 TTFF_COUNT4
%token TTFF_PROJECTED

%token PROJECTED
%token USEMAPINDEX
%token INVERSE TRANSPOSE

%token TTSRC_GLOBAL
%token TTSRC_CONSTANT

%token TT_WORLD_PARALLEL
%token TT_WORLD_PERSPECTIVE
%token TT_WORLD_SPHERE_MAP
%token TT_CAMERA_SPHERE_MAP
%token TT_SPECULAR_CUBE_MAP
%token TT_DIFFUSE_CUBE_MAP

%token TCI_PASSTHRU
%token TCI_CAMERASPACENORMAL
%token TCI_CAMERASPACEPOSITION
%token TCI_CAMERASPACEREFLECT 
%token TCI_SPHEREMAP

%token TOP_DISABLE
%token TOP_SELECTARG1
%token TOP_SELECTARG2
%token TOP_MODULATE
%token TOP_MODULATE2X
%token TOP_MODULATE4X
%token TOP_ADD
%token TOP_ADDSIGNED
%token TOP_ADDSIGNED2X
%token TOP_SUBTRACT
%token TOP_ADDSMOOTH
%token TOP_BLENDDIFFUSEALPHA
%token TOP_BLENDTEXTUREALPHA
%token TOP_BLENDFACTORALPHA
%token TOP_BLENDTEXTUREALPHAPM
%token TOP_BLENDCURRENTALPHA
%token TOP_PREMODULATE
%token TOP_MODULATEALPHA_ADDCOLOR
%token TOP_MODULATECOLOR_ADDALPHA
%token TOP_MODULATEINVALPHA_ADDCOLOR
%token TOP_MODULATEINVCOLOR_ADDALPHA
%token TOP_BUMPENVMAP
%token TOP_BUMPENVMAPLUMINANCE
%token TOP_DOTPRODUCT3
%token TOP_MULTIPLYADD
%token TOP_LERP

%token TA_CURRENT
%token TA_DIFFUSE
%token TA_SELECTMASK
%token TA_SPECULAR
%token TA_TEMP
%token TA_TEXTURE
%token TA_TFACTOR
%token TA_ALPHAREPLICATE
%token TA_COMPLEMENT

%token NTM_BASE NTM_DARK NTM_DETAIL NTM_GLOSS NTM_GLOW NTM_BUMP NTM_DECAL

%token SAMPLER
%token TSAMP_ADDRESSU TSAMP_ADDRESSV TSAMP_ADDRESSW
%token TSAMP_BORDERCOLOR
%token TSAMP_MAGFILTER TSAMP_MINFILTER TSAMP_MIPFILTER
%token TSAMP_MIPMAPLODBIAS TSAMP_MAXMIPLEVEL TSAMP_MAXANISOTROPY
%token TSAMP_SRGBTEXTURE TSAMP_ELEMENTINDEX TSAMP_DMAPOFFSET
%token TSAMP_ALPHAKILL TSAMP_COLORKEYOP TSAMP_COLORSIGN TSAMP_COLORKEYCOLOR

%token TADDR_WRAP TADDR_MIRROR TADDR_CLAMP
%token TADDR_BORDER TADDR_MIRRORONCE TADDR_CLAMPTOEDGE

%token TEXF_NONE TEXF_POINT TEXF_LINEAR TEXF_ANISOTROPIC
%token TEXF_PYRAMIDALQUAD TEXF_GAUSSIANQUAD TEXF_QUINCUNX
%token TEXF_QUINCUNX TEXF_FLATCUBIC TEXF_GAUSSIANCUBIC DTEXF_MAX

%token TAK_DISABLE TAK_ENABLE

%token TCKOP_DISABLE TCKOP_ALPHA TCKOP_RGBA TCKOP_KILL

%type    <sval>    optional_string
%type    <sval>    optional_description
%type    <sval>    optional_filename
%type    <sval>    optional_multi_string
%type    <sval>    string_or_quote

%type    <sval>    attribute_name

%type    <bval>    artist_conditional

%type    <ival>    packing_definition_parameter
%type    <ival>    packing_definition_tesselator
%type    <ival>    packing_definition_usage
%type    <ival>    packing_definition_type

%type    <ival>    stage_texture_operation
%type    <ival>    stage_texture_argument
%type    <ival>    stage_texture_argument_modifiers_optional
%type    <ival>    stage_texture_argument_modifier
%type    <ival>    stage_texcoordindex_flags
%type    <ival>    stage_texturetransformflags_count 
%type    <ival>    stage_texturetransformflags_optional_projection

%type    <ival>    stage_texture_map_ndl
%type    <ival>    stage_texture_map_ndl_decal

%type    <ival>    sampler_texture_address
%type    <ival>    sampler_texture_filter
%type    <ival>    sampler_texture_alphakill
%type    <ival>    sampler_texture_colorkeyop

%type    <ival>    stage_textransmatrix_option

%type    <ival>    requirement_platform_list
%type    <ival>    binormaltanget_method

%type    <ival>    operator_type
%type    <bval>    operator_optional_inverse
%type    <bval>    operator_optional_transpose

%type    <sval>    vertexshader_program_name_only
%type    <sval>    pixelshader_program_name_only

%%

//---------------------------------------------------------------------------
// Shader file general
//---------------------------------------------------------------------------
shader_file:
        shader_file    shader
    |   shader
    ;

shader:
        NSFSHADER 
        N_STRING
        L_ACCOLADE
            {
                g_bGlobalAttributes = false;
                g_pkCurrAttribTable = 0;
                g_uiCurrPDStream = 0;    
                g_bCurrPDFixedFunction = false;
                g_pkCurrPackingDef = 0;
                g_pkCurrRequirements = 0;
                g_uiCurrImplementation = 0;
                g_pkCurrImplementation = 0;
                g_pkCurrRSGroup = 0;
                g_pkCurrConstantMap = 0;
                g_uiCurrPassIndex = 0;
                g_pkCurrPass = 0;
                g_pkCurrTextureStage = 0;
                
                g_pkCurrShader = new NSFParsedShader();
                if (g_pkCurrShader)
                {
                    g_kParsedShaderList.AddTail(g_pkCurrShader);
                    g_pkCurrNSBShader = g_pkCurrShader->GetShader();
                    g_pkCurrNSBShader->SetName($2);
                    g_uiCurrImplementation = 0;
                }
                else
                {
                    DebugStringOut("Failed to create NSFParsedShader!\n");
                }
                
                g_iDSOIndent = 0;
                sprintf(g_szDSO, "\nNSF Shader - %s\n",$2);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            }
            optional_description
                {
                    sprintf(g_szDSO, "Description: %s\n", $5);
                    DebugStringOut(g_szDSO);
                    
                    if (g_pkCurrNSBShader)
                        g_pkCurrNSBShader->SetDescription($5);
                        
                    if ($5 && strcmp($5, ""))
                        delete [] $5;
                }
            nsfshader_components_optional
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Completed NSF Shader - %s\n",$2);
                DebugStringOut(g_szDSO);

                g_pkCurrShader = 0;
                g_pkCurrNSBShader = 0;
                
                delete [] $2;
            }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: shader");
                yyclearin;
            }
    ;

nsfshader_components_optional:
        /* empty */
    |   nsfshader_components_list
    ;
    
nsfshader_components_list:
        nsfshader_components_list    nsfshader_component
    |   nsfshader_component
    ;
    
nsfshader_component:
        attribute_list_with_brackets
    |   global_attribute_list_with_brackets
    |   packing_definition_definition
    |   implementation
    |   userdefineddata_block
    ;
    
//---------------------------------------------------------------------------
// String helper functions
//---------------------------------------------------------------------------
optional_string:
        /* empty */     {   $$ = "";    }
    |   N_STRING        {   $$ = $1;    }
    ;

optional_multi_string:
        N_QUOTE
            {
                $$ = $1;
            }
    |   optional_multi_string N_QUOTE
            {
                $$ = strcat($1, $2);
                delete [] $2;
            }
    ;
    
optional_description:
        /* empty */             {   $$ = "";    }
    |   optional_multi_string   {   $$ = $1;    }
    ;

optional_filename:
        /* empty */     {   $$ = "";    }
    |   N_QUOTE         {   $$ = $1;    }
    |   PATH            {   $$ = $1;    }
    ;
    
string_or_quote:
        N_STRING        {   $$ = $1;    }
    |   N_QUOTE         {   $$ = $1;    }
    ;
    
attribute_name:
        L_ANGLEBRACKET    N_STRING    R_ANGLEBRACKET    {   $$ = $2;    }
    ;

//---------------------------------------------------------------------------
// Range helper functions
//---------------------------------------------------------------------------
range_color_optional:
        /* empty */
            {
                g_bRanged = false;
            }
    |   L_BRACKET    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($3);
                AddFloatToLowArray($5);
                AddFloatToLowArray($7);
                AddFloatToLowArray($9);
                AddFloatToHighArray($12);
                AddFloatToHighArray($14);
                AddFloatToHighArray($16);
                AddFloatToHighArray($18);
            }
    |   L_BRACKET    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE
        L_PARENTHESE
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE
        R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($3);
                AddFloatToLowArray($5);
                AddFloatToLowArray($7);
                AddFloatToHighArray($10);
                AddFloatToHighArray($12);
                AddFloatToHighArray($14);
            }
    ;
    
range_point4_optional:
        /* empty */
            {
                g_bRanged = false;
            }
    |   L_BRACKET    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($3);
                AddFloatToLowArray($5);
                AddFloatToLowArray($7);
                AddFloatToLowArray($9);
                AddFloatToHighArray($12);
                AddFloatToHighArray($14);
                AddFloatToHighArray($16);
                AddFloatToHighArray($18);
            }
    ;
    
range_point3_optional:
        /* empty */
            {
                g_bRanged = false;
            }
    |   L_BRACKET    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        L_PARENTHESE 
            N_FLOAT    COMMA    N_FLOAT    COMMA    N_FLOAT    
        R_PARENTHESE    
        R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($3);
                AddFloatToLowArray($5);
                AddFloatToLowArray($7);
                AddFloatToHighArray($10);
                AddFloatToHighArray($12);
                AddFloatToHighArray($14);
            }
    ;
    
range_point2_optional:
        /* empty */
            {
                g_bRanged = false;
            }
    |   L_BRACKET    
        L_PARENTHESE N_FLOAT    COMMA    N_FLOAT    R_PARENTHESE    
        L_PARENTHESE N_FLOAT    COMMA    N_FLOAT    R_PARENTHESE    
        R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($3);
                AddFloatToLowArray($5);
                AddFloatToHighArray($8);
                AddFloatToHighArray($10);
            }
    ;
    
range_float_optional:
        /* empty */
            {
                g_bRanged = false;
            }
    |   L_BRACKET    N_FLOAT    N_FLOAT    R_BRACKET
            {
                g_bRanged    = true;
                AddFloatToLowArray($2);
                AddFloatToHighArray($3);
            }
    ;
    
//---------------------------------------------------------------------------
// Float value helper functions
//---------------------------------------------------------------------------
float_values_list:
        float_values_16
    |   float_values_12
    |   float_values_9
    |   float_values_8
    |   float_values_4
    |   float_values_3
    |   float_values_2
    |   float_values_1
    ;
    
float_values_16:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
                AddFloatToValueArray($9);
                AddFloatToValueArray($11);
                AddFloatToValueArray($13);
                AddFloatToValueArray($15);
                AddFloatToValueArray($17);
                AddFloatToValueArray($19);
                AddFloatToValueArray($21);
                AddFloatToValueArray($23);
                AddFloatToValueArray($25);
                AddFloatToValueArray($27);
                AddFloatToValueArray($29);
                AddFloatToValueArray($31);
            }
    ;

float_values_12:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
                AddFloatToValueArray($9);
                AddFloatToValueArray($11);
                AddFloatToValueArray($13);
                AddFloatToValueArray($15);
                AddFloatToValueArray($17);
                AddFloatToValueArray($19);
                AddFloatToValueArray($21);
                AddFloatToValueArray($23);
            }
    ;

float_values_9:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
                AddFloatToValueArray($9);
                AddFloatToValueArray($11);
                AddFloatToValueArray($13);
                AddFloatToValueArray($15);
                AddFloatToValueArray($17);
            }
    ;

float_values_8:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
                AddFloatToValueArray($9);
                AddFloatToValueArray($11);
                AddFloatToValueArray($13);
                AddFloatToValueArray($15);
            }
    ;

float_values_color:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
            }
    |   N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
            }
    ;
    
float_values_4:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT 
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
                AddFloatToValueArray($7);
            }
    ;

float_values_3:
        N_FLOAT COMMA    N_FLOAT COMMA    N_FLOAT
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
                AddFloatToValueArray($5);
            }
    ;

float_values_2:
        N_FLOAT COMMA    N_FLOAT
            {
                AddFloatToValueArray($1);
                AddFloatToValueArray($3);
            }
    ;

float_values_1:
        N_FLOAT
            {
                AddFloatToValueArray($1);
            }
    ;

//---------------------------------------------------------------------------
// Attributes
//---------------------------------------------------------------------------
// Represents a complete attribute declaration section
attribute_list_with_brackets:
        ATTRIBUTES 
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Attribute Table Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = false;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetAttributeTable();
                }
                else
                {
                    g_pkCurrAttribTable = 0;
                }
            }
            attribute_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Attribute Table End\n");
                DebugStringOut(g_szDSO);
                g_pkCurrAttribTable = 0;
            }
    ;

global_attribute_list_with_brackets:
        GLOBALATTRIBUTES 
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Global Attribute Table Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = true;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetGlobalAttributeTable();
                }
                else
                {
                    g_pkCurrAttribTable = 0;
                }
            }
            attribute_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Global Attribute Table End\n");
                DebugStringOut(g_szDSO);
                g_pkCurrAttribTable = 0;
            }
    ;

// List of attributes    
attribute_list:
        attribute_list    attribute_value
    |   attribute_value
    ;

// Individual attribute value    
attribute_value:
        attribute_bool
    |   attribute_uint
    |   attribute_float
    |   attribute_point2
    |   attribute_point3
    |   attribute_point4
    |   attribute_matrix3
    |   attribute_transform
    |   attribute_color
    |   attribute_texture
    ;

// Artist conditional - determines whether the artist can edit the
// attribute or not
artist_conditional:
        ARTIST      {   $$ = true;      }
    |   HIDDEN      {   $$ = false;     }
    ;

// Boolean attribute rule    
attribute_bool:
        ATTRIB_BOOL        
        N_STRING    
        artist_conditional    
        N_BOOL
            {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Bool(
                        $2, 0, $3 ? false : true, $4))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Bool at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $2);
                    }
                }                
                sprintf(g_szDSO, "    Boolean: %16s - %6s - %s\n",
                    $2, $3 ? "ARTIST" : "HIDDEN", 
                    $4 ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);

                delete [] $2;
            }
    ;

// unsigned int attribute rule    
attribute_uint:
        ATTRIB_UINT    
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        N_INT   
        range_float_optional
            {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_UnsignedInt(
                            $3, 0, $4 ? false : true, (unsigned int)$5,
                            (unsigned int)g_afLowValues[0], 
                            (unsigned int)g_afHighValues[0]))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_UnsignedInt at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_UnsignedInt(
                            $3, 0, $4 ? false : true, (unsigned int)$5))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_UnsignedInt at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                }                

                sprintf(g_szDSO, "       uint: %16s - %6s - %d\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", (int)$5);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[%4d..%4d]\n", 
                        (unsigned int)g_afLowValues[0], 
                        (unsigned int)g_afHighValues[0]);
                }

                delete [] $3;
            }
    ;

// float attribute rule    
attribute_float:
        ATTRIB_FLOAT    
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        N_FLOAT    
        range_float_optional
            {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Float(
                            $3, 0, $4 ? false : true, $5,
                            g_afLowValues[0], g_afHighValues[0]))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Float at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Float(
                            $3, 0, $4 ? false : true, $5))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Float at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                }                

                sprintf(g_szDSO, "      Float: %16s - %6s - %8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", $5);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[%8.5f..%8.5f]\n",
                        g_afLowValues[0], g_afHighValues[0]);
                    DebugStringOut(g_szDSO);
                }

                delete [] $3;
            }
    ;

// point2 attribute rule    
attribute_point2:
        ATTRIB_POINT2
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_2    
        range_point2_optional
            {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point2(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point2 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point2(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point2 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point2: %16s - %6s - "
                    "%8.5f,%8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f)..(%8.5f,%8.5f)]\n",
                        g_afLowValues[0], g_afLowValues[1],
                        g_afHighValues[0], g_afHighValues[1]);
                    DebugStringOut(g_szDSO);
                }

                delete [] $3;
            }
    ;
    
// point3 attribute rule    
attribute_point3:
        ATTRIB_POINT3
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_3    
        range_point3_optional
            {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point3(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point3 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point3(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point3 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point3: %16s - %6s - "
                    "%8.5f,%8.5f,%8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1], g_afValues[2]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f,%8.5f)..(%8.5f,%8.5f,%8.5f)]"
                        "\n",
                        g_afLowValues[0], g_afLowValues[1], g_afLowValues[2],
                        g_afHighValues[0], g_afHighValues[1], g_afHighValues[2]);
                    DebugStringOut(g_szDSO);
                }

                delete [] $3;
            }
    ;
    
// point4 attribute rule    
attribute_point4:
        ATTRIB_POINT4
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_4    
        range_point4_optional
            {
                if (g_pkCurrAttribTable)
                {
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point4(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point4 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                    else
                    {
                        if (!g_pkCurrAttribTable->AddAttribDesc_Point4(
                            $3, 0, $4 ? false : true, g_afValues,
                            g_afLowValues, g_afHighValues))
                        {
                            NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                true, "* PARSE ERROR: %s\n"
                                "    AddAttribDesc_Point4 at line %d\n"
                                "    Desc name = %s\n",
                                g_pkFile->GetFilename(), 
                                NSFParserGetLineNumber(), $3);
                        }
                    }
                }                

                sprintf(g_szDSO, "     Point4: %16s - %6s - "
                    "%8.5f,%8.5f,%8.5f,%8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", 
                    g_afValues[0], g_afValues[1], 
                    g_afValues[2], g_afValues[3]);
                DebugStringOut(g_szDSO);
                if (g_bRanged && !g_bGlobalAttributes)
                {
                    sprintf(g_szDSO, "             Range: "
                        "[(%8.5f,%8.5f,%8.5f,%8.5f).."
                        "(%8.5f,%8.5f,%8.5f,%8.5f)]\n",
                        g_afLowValues[0], g_afLowValues[1], 
                        g_afLowValues[2], g_afLowValues[3],
                        g_afHighValues[0], g_afHighValues[1], 
                        g_afHighValues[2], g_afHighValues[3]);
                    DebugStringOut(g_szDSO);
                }

                delete [] $3;
            }
    ;

// matrix3 attribute rule    
attribute_matrix3:
        ATTRIB_MATRIX3
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_9
            {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Matrix3(
                            $3, 0, $4 ? false : true, g_afValues))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Matrix3 at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $3);
                    }
                }                

                sprintf(g_szDSO, 
                    "    Matrix3: %16s - %6s - %8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", 
                              g_afValues[0], g_afValues[1], g_afValues[2],
                    " ", " ", g_afValues[3], g_afValues[4], g_afValues[5],
                    " ", " ", g_afValues[6], g_afValues[7], g_afValues[8]);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;

// transform attribute rule    
attribute_transform:
        ATTRIB_TRANSFORM
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_16
            {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Matrix4(
                            $3, 0, $4 ? false : true, g_afValues))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Matrix4 at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $3);
                    }
                }                

                sprintf(g_szDSO, 
                    "  Transform: %16s - %6s - %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n"
                    "             %16s   %6s   %8.5f,%8.5f,%8.5f,%8.5f\n",
                    $3, $4 ? "ARTIST" : "HIDDEN", 
                              g_afValues[ 0], g_afValues[ 1], 
                              g_afValues[ 2], g_afValues[ 3],
                    " ", " ", g_afValues[ 4], g_afValues[ 5], 
                              g_afValues[ 6], g_afValues[ 7],
                    " ", " ", g_afValues[ 8], g_afValues[ 9], 
                              g_afValues[10], g_afValues[11],
                    " ", " ", g_afValues[12], g_afValues[13], 
                              g_afValues[14], g_afValues[15]);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;

// color attribute rule    
attribute_color:
        ATTRIB_COLOR
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        N_STRING    
        artist_conditional    
        float_values_color    
        range_color_optional
            {
                if (g_uiFloatValues == 3)
                {
                    if (g_pkCurrAttribTable)
                    {
                        if (g_bRanged && !g_bGlobalAttributes)
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_Color(
                                $3, 0, $4 ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_Color at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), $3);
                            }
                        }
                        else
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_Color(
                                $3, 0, $4 ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_Color at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), $3);
                            }
                        }
                    }                

                    sprintf(g_szDSO, "      Color: %16s - %6s - "
                        "%8.5f,%8.5f,%8.5f\n",
                        $3, $4 ? "ARTIST" : "HIDDEN", 
                        g_afValues[0], g_afValues[1], g_afValues[2]);
                    DebugStringOut(g_szDSO);
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        sprintf(g_szDSO, "             Range: "
                            "[(%8.5f,%8.5f,%8.5f).."
                            "(%8.5f,%8.5f,%8.5f)]\n",
                            g_afLowValues[0], g_afLowValues[1], 
                            g_afLowValues[2],
                            g_afHighValues[0], g_afHighValues[1], 
                            g_afHighValues[2]);
                        DebugStringOut(g_szDSO);
                    }
                }
                else
                {
                    if (g_pkCurrAttribTable)
                    {
                        if (g_bRanged && !g_bGlobalAttributes)
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_ColorA(
                                $3, 0, $4 ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_ColorA at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), $3);
                            }
                        }
                        else
                        {
                            if (!g_pkCurrAttribTable->AddAttribDesc_ColorA(
                                $3, 0, $4 ? false : true, g_afValues,
                                g_afLowValues, g_afHighValues))
                            {
                                NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                                    true, "* PARSE ERROR: %s\n"
                                    "    AddAttribDesc_ColorA at line %d\n"
                                    "    Desc name = %s\n",
                                    g_pkFile->GetFilename(), 
                                    NSFParserGetLineNumber(), $3);
                            }
                        }
                    }                

                    sprintf(g_szDSO, "     ColorA: %16s - %6s - "
                        "%8.5f,%8.5f,%8.5f,%8.5f\n",
                        $3, $4 ? "ARTIST" : "HIDDEN", 
                        g_afValues[0], g_afValues[1], 
                        g_afValues[2], g_afValues[3]);
                    DebugStringOut(g_szDSO);
                    if (g_bRanged && !g_bGlobalAttributes)
                    {
                        sprintf(g_szDSO, "             Range: "
                            "[(%8.5f,%8.5f,%8.5f,%8.5f).."
                            "(%8.5f,%8.5f,%8.5f,%8.5f)]\n",
                            g_afLowValues[0], g_afLowValues[1], 
                            g_afLowValues[2], g_afLowValues[3],
                            g_afHighValues[0], g_afHighValues[1], 
                            g_afHighValues[2], g_afHighValues[3]);
                        DebugStringOut(g_szDSO);
                    }
                }

                delete [] $3;
            }
    ;

// Attribute Texture Rule
attribute_texture:
        ATTRIB_TEXTURE  N_STRING    artist_conditional  N_INT   optional_filename
            {
                if (g_pkCurrAttribTable)
                {
                    if (!g_pkCurrAttribTable->AddAttribDesc_Texture(
                        $2, 0, $3 ? false : true, (unsigned int)$4, $5))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    AddAttribDesc_Texture at line %d\n"
                            "    Desc name = %s\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $3);
                    }
                }                
                sprintf(g_szDSO, "    Texture: %16s - %6s - Slot %d\n",
                    $2, $3 ? "ARTIST" : "HIDDEN", (int)$4);
                DebugStringOut(g_szDSO);

                delete [] $2;
                if (strcmp($5, ""))
                    delete [] $5;
            }
    ;

//---------------------------------------------------------------------------
// Packing Definitions
//---------------------------------------------------------------------------
packing_definition_definition:
        PACKINGDEF
        N_STRING
        L_ACCOLADE
            {
                if (g_pkCurrNSBShader)
                {
                    g_pkCurrPackingDef = 
                        g_pkCurrNSBShader->GetPackingDef($2, true);
                }
                else
                {
                    g_pkCurrPackingDef = 0;
                }

                g_bCurrPDFixedFunction = false;
                
                sprintf(g_szDSO, "PackingDefinition Start %s\n", $2);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            }
        packing_definition_entries
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PackingDefinition End %s\n", $2);
                DebugStringOut(g_szDSO);

                g_pkCurrPackingDef = 0;
                
                delete [] $2;
            }
    ;
    
packing_definition_declaration:
        PACKINGDEF
        N_STRING
            {
                sprintf(g_szDSO, "Using PackingDefinition %s\n",$2);
                DebugStringOut(g_szDSO);
                if (g_pkCurrNSBShader)
                {
                    NSBPackingDef* pkPackingDef = 
                        g_pkCurrNSBShader->GetPackingDef($2, false);
                    if (!pkPackingDef)
                    {
                        sprintf(g_szDSO, "    WARNING: PackingDefinition %s "
                            "NOT FOUND\n",$2);
                        DebugStringOut(g_szDSO);
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition %s\n"
                            "    at line %d\n"
                            "    NOT FOUND!\n",
                            g_pkFile->GetFilename(), $2, 
                            NSFParserGetLineNumber());
                    }
                    else
                    {
                        if (g_pkCurrImplementation)
                            g_pkCurrImplementation->SetPackingDef($2);
                    }
                }

                delete [] $2;
            }
    ;

packing_definition_type:
        /* empty */     {   $$ = 0x7fffffff;                            }
    |   PDT_FLOAT1      {   $$ = NSBPackingDef::NID3DPDT_FLOAT1;        }
    |   PDT_FLOAT2      {   $$ = NSBPackingDef::NID3DPDT_FLOAT2;        }
    |   PDT_FLOAT3      {   $$ = NSBPackingDef::NID3DPDT_FLOAT3;        }
    |   PDT_FLOAT4      {   $$ = NSBPackingDef::NID3DPDT_FLOAT4;        }
    |   PDT_UBYTECOLOR  {   $$ = NSBPackingDef::NID3DPDT_UBYTECOLOR;    }
    |   PDT_SHORT1      {   $$ = NSBPackingDef::NID3DPDT_SHORT1;        }
    |   PDT_SHORT2      {   $$ = NSBPackingDef::NID3DPDT_SHORT2;        }
    |   PDT_SHORT3      {   $$ = NSBPackingDef::NID3DPDT_SHORT3;        }
    |   PDT_SHORT4      {   $$ = NSBPackingDef::NID3DPDT_SHORT4;        }
    |   PDT_UBYTE4      {   $$ = NSBPackingDef::NID3DPDT_UBYTE4;        }
    |   PDT_NORMSHORT1  {   $$ = NSBPackingDef::NID3DPDT_NORMSHORT1;    }
    |   PDT_NORMSHORT2  {   $$ = NSBPackingDef::NID3DPDT_NORMSHORT2;    }
    |   PDT_NORMSHORT3  {   $$ = NSBPackingDef::NID3DPDT_NORMSHORT3;    }
    |   PDT_NORMSHORT4  {   $$ = NSBPackingDef::NID3DPDT_NORMSHORT4;    }
    |   PDT_NORMPACKED3 {   $$ = NSBPackingDef::NID3DPDT_NORMPACKED3;   }
    |   PDT_PBYTE1      {   $$ = NSBPackingDef::NID3DPDT_PBYTE1;        }
    |   PDT_PBYTE2      {   $$ = NSBPackingDef::NID3DPDT_PBYTE2;        }
    |   PDT_PBYTE3      {   $$ = NSBPackingDef::NID3DPDT_PBYTE3;        }
    |   PDT_PBYTE4      {   $$ = NSBPackingDef::NID3DPDT_PBYTE4;        }
    |   PDT_FLOAT2H     {   $$ = NSBPackingDef::NID3DPDT_FLOAT2H;       }
    |   PDT_NORMUBYTE4  {   $$ = NSBPackingDef::NID3DPDT_NORMUBYTE4;    }
    |   PDT_NORMUSHORT2 {   $$ = NSBPackingDef::NID3DPDT_NORMUSHORT2;   }
    |   PDT_NORMUSHORT4 {   $$ = NSBPackingDef::NID3DPDT_NORMUSHORT4;   }
    |   PDT_UDEC3       {   $$ = NSBPackingDef::NID3DPDT_UDEC3;         }
    |   PDT_NORMDEC3    {   $$ = NSBPackingDef::NID3DPDT_NORMDEC3;      }
    |   PDT_FLOAT16_2   {   $$ = NSBPackingDef::NID3DPDT_FLOAT16_2;     }
    |   PDT_FLOAT16_4   {   $$ = NSBPackingDef::NID3DPDT_FLOAT16_4;     }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: packing_definition_type");
                yyclearin;
            }
    ;

packing_definition_parameter:
        PDP_POSITION        {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_POSITION;       }
    |   PDP_BLENDWEIGHTS    {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_BLENDWEIGHT;    }
    |   PDP_BLENDINDICES    {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_BLENDINDICES;   }
    |   PDP_NORMAL          {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_NORMAL;         }
    |   PDP_POINTSIZE       {   $$ =    0;                                                  }
    |   PDP_COLOR           {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_COLOR;          }
    |   PDP_COLOR2          {   $$ =    0;                                                  }
    |   PDP_TEXCOORD0       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD0;      }
    |   PDP_TEXCOORD1       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD1;      }
    |   PDP_TEXCOORD2       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD2;      }
    |   PDP_TEXCOORD3       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD3;      }
    |   PDP_TEXCOORD4       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD4;      }
    |   PDP_TEXCOORD5       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD5;      }
    |   PDP_TEXCOORD6       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD6;      }
    |   PDP_TEXCOORD7       {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TEXCOORD7;      }
    |   PDP_POSITION2       {   $$ =    0;                                                  }
    |   PDP_NORMAL2         {   $$ =    0;                                                  }
    |   PDP_TANGENT         {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_TANGENT;        }
    |   PDP_BINORMAL        {   $$ = NiD3DShaderDeclaration::SHADERPARAM_NI_BINORMAL;       }
    ;

packing_definition_tesselator:
        PDTESS_DEFAULT          {   $$ = NiD3DShaderDeclaration::SPTESS_DEFAULT;            }
    |   PDTESS_PARTIALU         {   $$ = NiD3DShaderDeclaration::SPTESS_PARTIALU;           }
    |   PDTESS_PARTIALV         {   $$ = NiD3DShaderDeclaration::SPTESS_PARTIALV;           }
    |   PDTESS_CROSSUV          {   $$ = NiD3DShaderDeclaration::SPTESS_CROSSUV;            }
    |   PDTESS_UV               {   $$ = NiD3DShaderDeclaration::SPTESS_UV;                 }
    |   PDTESS_LOOKUP           {   $$ = NiD3DShaderDeclaration::SPTESS_LOOKUP;             }
    |   PDTESS_LOOKUPPRESAMPLED {   $$ = NiD3DShaderDeclaration::SPTESS_LOOKUPPRESAMPLED;   }
    ;

packing_definition_usage:
        PDU_POSITION            {   $$ = NiD3DShaderDeclaration::SPUSAGE_POSITION;      }
    |   PDU_BLENDWEIGHT         {   $$ = NiD3DShaderDeclaration::SPUSAGE_BLENDWEIGHT;   }
    |   PDU_BLENDINDICES        {   $$ = NiD3DShaderDeclaration::SPUSAGE_BLENDINDICES;  }
    |   PDU_NORMAL              {   $$ = NiD3DShaderDeclaration::SPUSAGE_NORMAL;        }
    |   PDU_PSIZE               {   $$ = NiD3DShaderDeclaration::SPUSAGE_PSIZE;         }
    |   PDU_TEXCOORD            {   $$ = NiD3DShaderDeclaration::SPUSAGE_TEXCOORD;      }
    |   PDU_TANGENT             {   $$ = NiD3DShaderDeclaration::SPUSAGE_TANGENT;       }
    |   PDU_BINORMAL            {   $$ = NiD3DShaderDeclaration::SPUSAGE_BINORMAL;      }
    |   PDU_TESSFACTOR          {   $$ = NiD3DShaderDeclaration::SPUSAGE_TESSFACTOR;    }
    |   PDU_POSITIONT           {   $$ = NiD3DShaderDeclaration::SPUSAGE_POSITIONT;     }
    |   PDU_COLOR               {   $$ = NiD3DShaderDeclaration::SPUSAGE_COLOR;         }
    |   PDU_FOG                 {   $$ = NiD3DShaderDeclaration::SPUSAGE_FOG;           }
    |   PDU_DEPTH               {   $$ = NiD3DShaderDeclaration::SPUSAGE_DEPTH;         }
    |   PDU_SAMPLE              {   $$ = NiD3DShaderDeclaration::SPUSAGE_SAMPLE;        }
    ;
        
packing_definition_entries:
        packing_definition_entries    packing_definition_entry
    |   packing_definition_entry
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: packing_definition_entries");
                yyclearin;
            }
    ;
    
packing_definition_entry:
        PD_STREAM    N_INT   
            {
                g_uiCurrPDStream    = (unsigned int)$2;
                sprintf(g_szDSO, "Stream %d\n", g_uiCurrPDStream);
                DebugStringOut(g_szDSO);
            }
    |   PD_FIXEDFUNCTION    N_BOOL
            {
                g_bCurrPDFixedFunction = $2;
                if (g_pkCurrPackingDef)
                    g_pkCurrPackingDef->SetFixedFunction($2);
            }
    |   PDP_EXTRADATA    
        N_INT   
        N_INT   
        packing_definition_type
        packing_definition_tesselator
        packing_definition_usage
        N_INT   
            {
                unsigned int uiParam = 
                    NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK;
                uiParam |= $2;
                unsigned int uiRegister = (unsigned int)$3;

                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)$4;
                NiD3DShaderDeclaration::ShaderParameterTesselator eTess = 
                    (NiD3DShaderDeclaration::ShaderParameterTesselator)$5;
                NiD3DShaderDeclaration::ShaderParameterUsage eUsage = 
                    (NiD3DShaderDeclaration::ShaderParameterUsage)$6;
                unsigned int uiUsageIndex = (unsigned int)$7;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType, 
                        eTess, eUsage, uiUsageIndex))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s - "
                    "0x%08x, 0x%08x, 0x%08x\n", 
                    pszParam, (int)$2, uiRegister, pszType, eTess, eUsage, 
                    uiUsageIndex);
                DebugStringOut(g_szDSO);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s\n", 
                    pszParam, (int)$2, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            }
    |   PDP_EXTRADATA    N_INT   N_INT   packing_definition_type
            {
                unsigned int uiParam = 
                    NiD3DShaderDeclaration::SHADERPARAM_EXTRA_DATA_MASK;
                uiParam |= $2;
                unsigned int uiRegister = (unsigned int)$3;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)$4;
                
                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(g_uiCurrPDStream, 
                        uiRegister, uiParam, eType,

                        NiD3DShaderDeclaration::SPTESS_DEFAULT, 
                        NiD3DShaderDeclaration::SPUSAGE_COUNT, 0))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }
                
                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s %2d - Reg %3d - %16s\n", 
                    pszParam, (int)$2, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            }
    |   packing_definition_parameter    
        N_INT   
        packing_definition_type
        packing_definition_tesselator
        packing_definition_usage
        N_INT   
            {
                unsigned int uiParam = $1;
                unsigned int uiRegister = (unsigned int)$2;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)$3;
                NiD3DShaderDeclaration::ShaderParameterTesselator eTess = 
                    (NiD3DShaderDeclaration::ShaderParameterTesselator)$4;
                NiD3DShaderDeclaration::ShaderParameterUsage eUsage = 
                    (NiD3DShaderDeclaration::ShaderParameterUsage)$5;
                unsigned int uiUsageIndex = (unsigned int)$6;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType, 
                        eTess, eUsage, uiUsageIndex))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s    - Reg %3d - %16s - "
                    "0x%08x, 0x%08x, 0x%08x\n", 
                    pszParam, uiRegister, pszType, eTess, eUsage, 
                    uiUsageIndex);
                DebugStringOut(g_szDSO);
            }
    |   packing_definition_parameter    N_INT   packing_definition_type
            {
                unsigned int uiParam = $1;
                unsigned int uiRegister = (unsigned int)$2;
                NSBPackingDef::NiD3DPackingDefType eType = 
                    (NSBPackingDef::NiD3DPackingDefType)$3;

                // Add the entry to the current stream
                if (g_pkCurrPackingDef)
                {
                    if (!g_pkCurrPackingDef->AddPackingEntry(
                        g_uiCurrPDStream, uiRegister, uiParam, eType,
                        NiD3DShaderDeclaration::SPTESS_DEFAULT, 
                        NiD3DShaderDeclaration::SPUSAGE_COUNT, 0))
                    {
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    PackingDefinition failed AddPackingEntry\n"
                            "    at line %d\n", 
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber());
                    }
                }

                const char* pszParam = NSBPackingDef::GetParameterName(
                    (NiD3DShaderDeclaration::ShaderParameter)uiParam);
                const char* pszType = NSBPackingDef::GetTypeName(eType);

                sprintf(g_szDSO, "    %16s    - Reg %3d - %16s\n", 
                    pszParam, uiRegister, pszType);
                DebugStringOut(g_szDSO);
            }
    ;

//---------------------------------------------------------------------------
// RenderStates
//---------------------------------------------------------------------------
renderstate_list_with_brackets:
        RENDERSTATES
        L_ACCOLADE
            {
                sprintf(g_szDSO, "RenderState List Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            
                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrRSGroup = g_pkCurrPass->GetRenderStateGroup();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRSGroup = 
                        g_pkCurrImplementation->GetRenderStateGroup();
                }
                else
                {
                    g_pkCurrRSGroup = 0;
                }
            }
            renderstate_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "RenderState List End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrRSGroup = 0;
            }
    ;

renderstate_list:
        renderstate_list    renderstate_entry_save_optional
    |   renderstate_entry_save_optional
    ;
    
renderstate_entry_save_optional:
        renderstate_entry_save
            {
                g_pkCurrRSGroup->SetState(g_uiCurrStateState, 
                    g_uiCurrStateValue, true);

                DebugStringOut("    SAVE\n", false);
            }
    |   renderstate_entry
            {
                g_pkCurrRSGroup->SetState(g_uiCurrStateState, 
                    g_uiCurrStateValue, false);

                DebugStringOut("\n", false);
            }
    ;

renderstate_entry_save:
        renderstate_entry    SAVE
    ;
    
renderstate_entry:
        renderstate_bool
    |   renderstate_hex
    |   renderstate_float
    |   renderstate_attribute
    |   renderstate_string
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: renderstate_entry");
                yyclearin;
            }
    ;

renderstate_attribute:
        N_STRING    ASSIGN    attribute_name
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }
                
                sprintf(g_szDSO, "    %32s = ATTRIBUTE - %s", $1, $3);
                DebugStringOut(g_szDSO);

                delete [] $1;
                delete [] $3;
            }
    ;

renderstate_string:
        N_STRING    ASSIGN    N_STRING
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue; 
                if (!NSBRenderStates::LookupRenderStateValue(eRS, $3, 
                    uiValue))
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    Invalid RenderStateValue (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $3, 
                        NSFParserGetLineNumber());
                }

                sprintf(g_szDSO, "    %32s = %s", $1, $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] $1;
                delete [] $3;
            }
    ;
    
renderstate_bool:
        N_STRING    ASSIGN    N_BOOL
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = $3 ? 1 : 0;
                sprintf(g_szDSO, "    %32s = %s", $1, 
                    $3 ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] $1;
            }
    ;
    
renderstate_float:
        N_STRING    ASSIGN    N_FLOAT
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = F2DW($3);
                sprintf(g_szDSO, "    %32s = %8.5f", $1, $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] $1;
            }
    ;
    
renderstate_hex:
        N_STRING    ASSIGN    N_HEX
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = $3;
                sprintf(g_szDSO, "    %32s = 0x%08x", $1, $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] $1;
            }
    |   N_STRING    ASSIGN    N_INT
            {
                NSBRenderStates::NiD3DRenderState eRS = 
                    NSBRenderStates::LookupRenderState($1);
                if (eRS == NSBRenderStates::NID3DRS_INVALID)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* PARSE ERROR: %s\n"
                        "    InvalidRenderState (%s)\n"
                        "    at line %d\n", 
                        g_pkFile->GetFilename(), $1, 
                        NSFParserGetLineNumber());
                }

                unsigned int uiValue = $3;
                sprintf(g_szDSO, "    %32s = 0x%08x", $1, $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = (unsigned int)eRS;
                g_uiCurrStateValue = uiValue;

                delete [] $1;
            }
    ;
    
//---------------------------------------------------------------------------
// ConstantMaps
//---------------------------------------------------------------------------
constantmap_list:
        constantmap_list    constantmap_entry
    |   constantmap_entry
    ;
    
constantmap_entry:
        constantmap_entry_defined
    |   constantmap_entry_attribute
    |   constantmap_entry_constant
    |   constantmap_entry_global
    |   constantmap_entry_operator
    |   constantmap_platform_block
    ;

constantmap_platform_block:
        L_ACCOLADE
            {
                if (g_bConstantMapPlatformBlock)
                {
                    NSFParsererror("Syntax Error: "
                        "Embedded ConstantMap Platform-block");
                }
                sprintf(g_szDSO, "ConstantMap Platform-block Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                g_bConstantMapPlatformBlock = true;
            }
			PLATFORM	ASSIGN	requirement_platform_list
				{
					g_uiCurrentPlatforms = $5;
				}
            constantmap_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "ConstantMap Platform-block End\n");
                DebugStringOut(g_szDSO);
                g_bConstantMapPlatformBlock = false;
            }

constantmap_entry_defined:
        CMDEFINED    BONEMATRIX3    N_INT   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 3 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }
                else
                {
    		        g_pkCurrConstantMap->AddEntry("BoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix3              "
                    "%3d %3d %3d\n", (int)$3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
            }
    |   CMDEFINED    BONEMATRIX3    string_or_quote   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 3 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }
                else
                {
    		        g_pkCurrConstantMap->AddEntry("BoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix3              "
                    "%24s %3d %3d\n", $3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
                
                delete [] $3;
            }
    |   CMDEFINED    BONEMATRIX4    N_INT   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 4 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("BoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix4              "
                    "%3d %3d %3d\n", (int)$3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
            }
    |   CMDEFINED    BONEMATRIX4    string_or_quote   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 4 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "BoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("BoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_NO_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: BoneMatrix4              "
                    "%24s %3d %3d\n", $3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
                
                delete [] $3
            }
    |   CMDEFINED    SKINBONEMATRIX3    N_INT   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 3 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix3", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%3d %3d %3d\n", (int)$3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
            }
    |   CMDEFINED    SKINBONEMATRIX3    string_or_quote   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 3 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix3", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(3);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%24s %3d %3d\n", $3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
                
                delete [] $3
            }
    |   CMDEFINED    SKINBONEMATRIX4    N_INT   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 4 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix4", uiFlags, 
                        uiExtra, (unsigned int)$3, uiRegCount, (char*)0);
                }
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%3d %3d %3d\n", (int)$3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
            }
    |   CMDEFINED    SKINBONEMATRIX4    string_or_quote   N_INT   N_INT   
            {
                // Name, RegStart, StartBoneIndex, BoneCount
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                unsigned int uiExtra = (unsigned int)$4 |
                    ((unsigned int)$5 << 16);
                unsigned int uiRegCount = 4 * (unsigned int)$5;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, "SkinBoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry("SkinBoneMatrix4", uiFlags, 
                        uiExtra, -1, uiRegCount, $3);
                }
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                    if (g_pkCurrRequirements)
                    {
                        g_pkCurrRequirements->SetBoneMatrixRegisters(4);
                        g_pkCurrRequirements->SetBoneCalcMethod(
                            NiBinaryShader::BONECALC_SKIN);
                    }
                }
                    
                sprintf(g_szDSO, "    Defined: SkinBoneMatrix4          "
                    "%24s %3d %3d\n", $3, (int)$4, int($5));
                DebugStringOut(g_szDSO);
                
                delete [] $3
            }
    |   CMDEFINED string_or_quote    N_INT   N_INT   
            {
                // Name, RegStart, Extra
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, $2, uiFlags, 
                        (unsigned int)$4, (unsigned int)$3, 0, 0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry($2, uiFlags, 
                        (unsigned int)$4, (unsigned int)$3, 0, 0);
                }
                            
                sprintf(g_szDSO, "    Defined: %24s %3d %3d\n",
                    $2, (int)$3, (int)$4);
                DebugStringOut(g_szDSO);
                
                delete [] $2;
            }
    |   CMDEFINED string_or_quote    string_or_quote     N_INT   
            {
                // Name, VariableName, Extra
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, $2, uiFlags, 
                        (unsigned int)$4, -1, 0, $3);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry($2, uiFlags, 
                        (unsigned int)$4, -1, 0, $3);
                }
                
                sprintf(g_szDSO, "    Defined: %24s %3d %24s %3d\n",
                    $2, -1, $3, (int)$4);
                DebugStringOut(g_szDSO);
                
                delete [] $2;
                delete [] $3;
            }
    ;

constantmap_entry_attribute:
        CMATTRIBUTE    string_or_quote    N_INT   N_INT   N_INT   
            {
                // Name, type, RegStart, RegCount, Extra
                unsigned int uiAType = DecodeAttribTypeString($2);
                
                unsigned int uiFlags = uiAType | 
                    NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, $2, uiFlags, 
                        (unsigned int)$5, (unsigned int)$3, 
                        (unsigned int)$4, (char*)0);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry($2, uiFlags, 
                        (unsigned int)$5, (unsigned int)$3, 
                        (unsigned int)$4, (char*)0);
                }
                
                sprintf(g_szDSO, "     Attrib: %24s %3d %3d %3d\n",
                    $2, (int)$3, (int)$4, (int)$5);
                DebugStringOut(g_szDSO);
                
                delete [] $2;
            }
    ;

constantmap_entry_constant:
        CMCONSTANT
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        string_or_quote N_INT   N_INT   float_values_list 
            {
                // Name, RegStart, RegCount, Values
                unsigned int uiFlags = 
                    NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;
                if (g_bConstantMapPlatformBlock)
                {
		            g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, $3, uiFlags, 
                        0, (unsigned int)$4, (unsigned int)$5, (char*)0, 
                        g_uiFloatValues * sizeof(float),
                        sizeof(float), g_afValues, true);
                }
                else
                {
                    g_pkCurrConstantMap->AddEntry($3, uiFlags, 
                        0, (unsigned int)$4, (unsigned int)$5, (char*)0, 
                        g_uiFloatValues * sizeof(float),
                        sizeof(float), g_afValues, true);
                }
                
                sprintf(g_szDSO, "      Const: %24s %3d %3d - %3d values\n",
                    $3, (int)$4, (int)$5, g_uiFloatValues);
                DebugStringOut(g_szDSO);
                
                sprintf(g_szDSO, "             %24s         - ", " ");
                DebugStringOut(g_szDSO);
                
                for (unsigned int ui = 0; ui < g_uiFloatValues; ui++)
                {
                    sprintf(g_szDSO, "%8.5f,", g_afValues[ui]);
                    if ((((ui + 1) % 4) == 0) || (ui == (g_uiFloatValues - 1)))
                        strcat(g_szDSO, "\n");
                    DebugStringOut(g_szDSO, false);
                    if ((((ui + 1) % 4) == 0) && (ui < (g_uiFloatValues - 1)))
                    {
                        sprintf(g_szDSO, "             %24s         - ", " ");
                        DebugStringOut(g_szDSO);
                    }
                }
                
                delete [] $3;
            }
    ;

constantmap_entry_global:
        CMGLOBAL
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        string_or_quote N_INT   N_INT   
            {
                // Name, RegStart, RegCount
                if (!AddGlobalAttributeToConstantMap($3, $4, $5))
                {
                    // Report the error
                    NSFParsererror("Syntax Error: AddGlobalAttributeToConstantMap!");
                    yyclearin;
                }

                sprintf(g_szDSO, "     Global: %24s %3d %3d\n",
                    $3, (int)$4, (int)$5);
                DebugStringOut(g_szDSO);
                                
                delete [] $3;
            }
    ;

constantmap_entry_operator:
        CMOPERATOR    
        N_STRING    
        N_INT   
        N_INT   
        N_STRING    
        operator_type    
        N_STRING    
        operator_optional_inverse
        operator_optional_transpose
            {
                // Name, type, RegStart, RegCount, Entry1 * Entry2
                if (!SetupOperatorEntry($2, $3, $4, $5, (int)$6, 
                    $7, $8, $9))
                {
                    delete [] $2;
                    delete [] $5;
                    delete [] $7;
                    // Report the error
                    NSFParsererror("Syntax Error: SetupOperatorEntry!");
                    yyclearin;
                }
                else
                {
                    delete [] $2;
                    delete [] $5;
                    delete [] $7;
                }
            }
    ;

operator_type:
        ASTERIK
            {   $$ = NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY;   }
    |   FORWARDSLASH
            {   $$ = NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE;     }
    |   PLUS
            {   $$ = NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD;        }
    |   MINUS
            {   $$ = NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT;   }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: operator_type");
                yyclearin;
            }
    ;
    
operator_optional_transpose:
        /* empty */     {   $$ = false;     }
    |   TRANSPOSE       {   $$ = true;      }
    ;
    
operator_optional_inverse:
        /* empty */     {   $$ = false;     }
    |   INVERSE         {   $$ = true;      }
    ;
    
//---------------------------------------------------------------------------
// VertexShader ConstantMaps
vs_constantmap_with_brackets:
        VSCONSTANTMAP
        L_ACCOLADE
            {
                g_eConstMapMode = CONSTMAP_VERTEX;
                sprintf(g_szDSO, "VertexShader ConstantMap Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrPass->GetVertexConstantMap();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrImplementation->GetVertexConstantMap();
                }
                else
                {
                    g_pkCurrConstantMap = 0;
                }
            }
            constantmap_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "VertexShader ConstantMap End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrConstantMap = 0;
            }
    ;

//---------------------------------------------------------------------------
// PixelShader ConstantMaps
ps_constantmap_with_brackets:
        PSCONSTANTMAP
        L_ACCOLADE
            {
                g_eConstMapMode = CONSTMAP_PIXEL;
                sprintf(g_szDSO, "PixelShader ConstantMap Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                // Check the pass first...    
                if (g_pkCurrPass)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrPass->GetPixelConstantMap();
                }
                else
                if (g_pkCurrImplementation)
                {
                    g_pkCurrConstantMap = 
                        g_pkCurrImplementation->GetPixelConstantMap();
                }
                else
                {
                    g_pkCurrConstantMap = 0;
                }
            }
            constantmap_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PixelShader ConstantMap End\n");
                DebugStringOut(g_szDSO);

                g_pkCurrConstantMap = 0;
            }
    ;

//---------------------------------------------------------------------------
// User-defined classname
//---------------------------------------------------------------------------
userdefined_classname:
        CLASSNAME   ASSIGN  string_or_quote
            {
                if (g_pkCurrImplementation)
                    g_pkCurrImplementation->SetClassName($3);

                sprintf(g_szDSO, "ClassName = %s\n", $3);
                DebugStringOut(g_szDSO);
                delete [] $3;
            }
    ;

//---------------------------------------------------------------------------
// Vertex Shader programs
//---------------------------------------------------------------------------
vertexshader_program_name:
        VSPROGRAM   PATH
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    |   VSPROGRAM   N_STRING
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    |   VSPROGRAM   N_QUOTE
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramFileXBox($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX8($2);
                    g_pkCurrPass->SetVertexShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    ;

vertexshader_program:
        vertexshader_program_name	N_STRING    N_STRING
            {
                // shader, entry point, shader target
                sprintf(g_szDSO, "VertexShader File EP %s, ST %s\n", 
                    $2, $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint($2);
                    g_pkCurrPass->SetVertexShaderProgramShaderTarget($3);
                }
                    
                delete [] $2;
                delete [] $3;
            }
    |   vertexshader_program_name	N_STRING
            {
                // shader, entry point
                sprintf(g_szDSO, "VertexShader File EP %s\n", $2);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint($2);
                }
                    
                delete [] $2;
            }
    |   vertexshader_program_name
            {
                // shader
                sprintf(g_szDSO, "VertexShader File\n");
                DebugStringOut(g_szDSO);
            }
    ;

vertexshader_program_name_only:
        PROGRAM	ASSIGN	PATH		{	$$ = $3;	}
    |   PROGRAM	ASSIGN	N_STRING	{	$$ = $3;	}
    |   PROGRAM	ASSIGN	N_QUOTE		{	$$ = $3;	}
    ;

vertexshader_program_bracket_contents_list:
		vertexshader_program_bracket_content
	|	vertexshader_program_bracket_content	vertexshader_program_bracket_contents_list
	;
	
vertexshader_program_bracket_content:
		vertexshader_program_name_only
			{
			    if (g_uiCurrentPlatforms & NiShader::NISHADER_XBOX)
				    g_pkCurrPass->SetVertexShaderProgramFileXBox($1);
                if (g_uiCurrentPlatforms & NiShader::NISHADER_DX8)
	                g_pkCurrPass->SetVertexShaderProgramFileDX8($1);
                if (g_uiCurrentPlatforms & NiShader::NISHADER_DX9)
		            g_pkCurrPass->SetVertexShaderProgramFileDX9($1);
                delete [] $1;
			}
	|	ENTRYPOINT		ASSIGN	N_STRING
			{
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetVertexShaderProgramEntryPoint($3);
                    delete [] $3;
                }
			}
	|	SHADERTARGET	ASSIGN	N_STRING
			{
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetVertexShaderProgramShaderTarget($3);
                    delete [] $3;
                }
			}
	|	SOFTWAREVP		ASSIGN	N_BOOL
			{
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetSoftwareVertexProcessing($3);
                }
			}
	;
	
vertexshader_program_bracket:
		VSPROGRAM
        L_ACCOLADE
            {
                sprintf(g_szDSO, "VertexShader Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            }
			PLATFORM	ASSIGN	requirement_platform_list
				{
					g_uiCurrentPlatforms = $6;
				}
            vertexshader_program_bracket_contents_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "VertexShader End\n");
                DebugStringOut(g_szDSO);
            }
	;
	
vertexshader_program_entry:
		vertexshader_program_bracket
	|	vertexshader_program
	;
	
//---------------------------------------------------------------------------
// Pixel Shader programs
//---------------------------------------------------------------------------
pixelshader_program_name:
        PSPROGRAM   PATH
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    |   PSPROGRAM   N_STRING
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    |   PSPROGRAM   N_QUOTE
            {
                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramFileXBox($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX8($2);
                    g_pkCurrPass->SetPixelShaderProgramFileDX9($2);
                }
                delete [] $2;
            }
    ;

pixelshader_program:
        pixelshader_program_name	N_STRING    N_STRING
            {
                // shader, entry point, shader target
                sprintf(g_szDSO, "PixelShader File EP %s, ST %s\n", 
                    $2, $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint($2);
                    g_pkCurrPass->SetPixelShaderProgramShaderTarget($3);
                }
                    
                delete [] $2;
                delete [] $3;
            }
    |   pixelshader_program_name	N_STRING
            {
                // shader, entry point
                sprintf(g_szDSO, "PixelShader File EP %s\n", $2);
                DebugStringOut(g_szDSO);

                if (g_pkCurrPass)
                {
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint($2);
                }
                    
                delete [] $2;
            }
    |   pixelshader_program_name
            {
                // shader
                sprintf(g_szDSO, "PixelShader File\n");
                DebugStringOut(g_szDSO);
            }
    ;

pixelshader_program_name_only:
        PROGRAM	ASSIGN	PATH		{	$$ = $3;	}
    |   PROGRAM	ASSIGN	N_STRING	{	$$ = $3;	}
    |   PROGRAM	ASSIGN	N_QUOTE		{	$$ = $3;	}
    ;

pixelshader_program_bracket_contents_list:
		pixelshader_program_bracket_content
	|	pixelshader_program_bracket_content	pixelshader_program_bracket_contents_list
	;
	
pixelshader_program_bracket_content:
		pixelshader_program_name_only
			{
					if (g_uiCurrentPlatforms & NiShader::NISHADER_XBOX)
						g_pkCurrPass->SetPixelShaderProgramFileXBox($1);
					if (g_uiCurrentPlatforms & NiShader::NISHADER_DX8)
	                    g_pkCurrPass->SetPixelShaderProgramFileDX8($1);
					if (g_uiCurrentPlatforms & NiShader::NISHADER_DX9)
		                g_pkCurrPass->SetPixelShaderProgramFileDX9($1);
		            delete [] $1;
			}
	|	ENTRYPOINT		ASSIGN	N_STRING
			{
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetPixelShaderProgramEntryPoint($3);
                    delete [] $3;
                }
			}
	|	SHADERTARGET	ASSIGN	N_STRING
			{
				if (g_pkCurrPass)
				{
                    g_pkCurrPass->SetPixelShaderProgramShaderTarget($3);
                    delete [] $3;
                }
			}
	;
	
pixelshader_program_bracket:
		PSPROGRAM
        L_ACCOLADE
            {
                sprintf(g_szDSO, "PixelShader Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
            }
			PLATFORM	ASSIGN	requirement_platform_list
				{
					g_uiCurrentPlatforms = $6;
				}
            pixelshader_program_bracket_contents_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "PixelShader End\n");
                DebugStringOut(g_szDSO);
            }
	;
	
pixelshader_program_entry:
		pixelshader_program_bracket
	|	pixelshader_program
	;
	
//---------------------------------------------------------------------------
// Requirements
//---------------------------------------------------------------------------
requirement_list_with_brackets:
        REQUIREMENTS
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Requirement List Start\n");
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrImplementation)
                {
                    g_pkCurrRequirements = 
                        g_pkCurrImplementation->GetRequirements();
                }
            }
            requirement_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Requirement List End\n");
                DebugStringOut(g_szDSO);

                if (g_pkCurrNSBShader && g_pkCurrRequirements)
                {
                    // Update the shader requirements
                    g_pkCurrNSBShader->AddPixelShaderVersion(
                        g_pkCurrRequirements->GetPSVersion());
                    g_pkCurrNSBShader->AddVertexShaderVersion(
                        g_pkCurrRequirements->GetVSVersion());
                    g_pkCurrNSBShader->AddUserVersion(
                        g_pkCurrRequirements->GetUserVersion());
                    g_pkCurrNSBShader->AddPlatform(
                        g_pkCurrRequirements->GetPlatformFlags());
                }
                g_pkCurrRequirements = 0;
            }
    ;

requirement_list:
		requirement_list    requirement_entry
    |   requirement_entry
    ;
    
requirement_entry:
        requirement_vsversion
    |   requirement_psversion
    |   requirement_userdefined
    |   requirement_platform
    |   requirement_bonesperpartition
    |   requirement_usesbinormaltangent
    |   requirement_remaining
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: requirement_entry");
                yyclearin;
            }
    ;

requirement_vsversion:
        VSVERSION    ASSIGN    N_VERSION
            {
                sprintf(g_szDSO, "    VSVersion   0x%08x\n", $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetVSVersion($3);
            }
    ;

requirement_psversion:
        PSVERSION    ASSIGN    N_VERSION
            {
                // The N_VERSION method uses the VS method to set the value.
                // We need to flip it back to the PS method here
                unsigned int uiMaj = D3DSHADER_VERSION_MAJOR($3);
                unsigned int uiMin = D3DSHADER_VERSION_MINOR($3);
                unsigned int uiVers = D3DPS_VERSION(uiMaj, uiMin);
                
                sprintf(g_szDSO, "    PSVersion   0x%08x\n", uiVers);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetPSVersion(uiVers);
            }
    ;

requirement_userdefined:
        USERVERSION    ASSIGN    N_VERSION
            {
                sprintf(g_szDSO, "    UserDefined 0x%08x\n", $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetUserVersion($3);
            }
    ;

requirement_platform:
        PLATFORM    ASSIGN    requirement_platform_list
            {
                sprintf(g_szDSO, "       Platform 0x%08x\n", $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetPlatformFlags($3);
            }
    ;
    
requirement_platform_list:
		N_STRING    OR    N_STRING    OR    N_STRING	OR	N_STRING
            {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString($1);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $1);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($3);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $3);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($5);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $5);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($7);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $7);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;

                if ($1)
                     delete [] $1;
                if ($3)
                     delete [] $3;
                if ($5)
                     delete [] $5;
                if ($7)
                     delete [] $7;
                $$ = uiPlatform;
            }
	|	N_STRING    OR    N_STRING    OR    N_STRING
            {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString($1);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $1);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($3);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $3);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($5);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $5);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;

                if ($1)
                     delete [] $1;
                if ($3)
                     delete [] $3;
                if ($5)
                     delete [] $5;
                $$ = uiPlatform;
            }
    |   N_STRING    OR    N_STRING
            {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString($1);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $1);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                uiTemp = DecodePlatformString($3);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $3);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                
                if ($1)
                     delete [] $1;
                if ($3)
                     delete [] $3;

                $$ = uiPlatform;
            }
    |   N_STRING
            {
                unsigned int uiPlatform = 0;
                unsigned int uiTemp;
                
                uiTemp = DecodePlatformString($1);
                if (uiTemp == 0)
                {
                    sprintf(g_szDSO, "Invalid Platform %s\n", $1);
                    DebugStringOut(g_szDSO);
                }
                else
                    uiPlatform |= uiTemp;
                
                if ($1)
                     delete [] $1;

                $$ = uiPlatform;
            }
    ;

requirement_remaining:
        N_STRING    ASSIGN  N_BOOL
            {
                sprintf(g_szDSO, "%15s %s\n", $1,
                    $3 ? "true" : "false");
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                {
                    // Determine the requirement field
                    if (stricmp($1, "USESNIRENDERSTATE") == 0)
                        g_pkCurrRequirements->SetUsesNiRenderState($3);
                    else
                    if (stricmp($1, "USESNILIGHTSTATE") == 0)
                        g_pkCurrRequirements->SetUsesNiLightState($3);
                    else
                    if (stricmp($1, "SOFTWAREVPREQUIRED") == 0)
                        g_pkCurrRequirements->SetSoftwareVPRequired($3);
                    else
                    if (stricmp($1, "SOFTWAREVPFALLBACK") == 0)
                        g_pkCurrRequirements->SetSoftwareVPAcceptable($3);
                }
                
                delete [] $1;
            }
    ;
    
requirement_bonesperpartition:
        BONESPERPARTITION    ASSIGN    N_INT   
            {
                sprintf(g_szDSO, "Bones/Partition %d\n", $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                    g_pkCurrRequirements->SetBonesPerPartition($3);
            }
    ;
    
requirement_usesbinormaltangent:
        BINORMALTANGENTMETHOD    ASSIGN    binormaltanget_method
            {
                sprintf(g_szDSO, "BinormalTangent %d\n", $3);
                DebugStringOut(g_szDSO);

                if (g_pkCurrRequirements)
                {
                    g_pkCurrRequirements->SetBinormalTangentMethod(
                        (NiGeometryData::DataFlags)$3);
                }
            }
    ;
    
binormaltanget_method:
        NBTMETHOD_NONE  {   $$ = NiGeometryData::NBT_METHOD_NONE;   }
    |   NBTMETHOD_NI    {   $$ = NiGeometryData::NBT_METHOD_NDL;    }
    |   NBTMETHOD_MAX   {   $$ = NiGeometryData::NBT_METHOD_MAX;    }
    |   NBTMETHOD_ATI   {   $$ = NiGeometryData::NBT_METHOD_ATI;    }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: binormaltanget_method");
                yyclearin;
            }

//---------------------------------------------------------------------------
// Stage and Samplers
//---------------------------------------------------------------------------
stage_or_sampler:
        stage
    |   sampler
    ;
    
//---------------------------------------------------------------------------
// Stages
//---------------------------------------------------------------------------
stage:
        STAGE    N_INT   optional_string
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Stage Start %3d - %s\n", $2, $3);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                if (g_pkCurrPass)
                {
                    g_pkCurrTextureStage = 
                        g_pkCurrPass->GetStage((int)$2);
                    if (g_pkCurrTextureStage)
                    {
                        g_pkCurrTextureStage->SetUseTextureTransformation(
                            false);
                    }
                }
            }
            stage_entry_list_optional
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Stage End %3d - %s\n", (int)$2, $3);
                DebugStringOut(g_szDSO);

                g_pkCurrTextureStage = 0;

                if (strcmp($3, ""))
                    delete [] $3;
            }
    ;

stage_entry_list_optional:
        /* empty */
    |   stage_entry_list
    ;
    
stage_entry_list:
        stage_entry_list    stage_entry_or_texture
    |   stage_entry_or_texture    
    ;
    
stage_entry_or_texture:
        stage_texture
    |   stage_textransmatrix
    |   stage_entry_save_optional
    ;
    
stage_entry_save_optional:
        stage_entry_save
            {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetTextureStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, true);
                    }
                }
                
                DebugStringOut("    SAVE\n", false);
            }
    |   stage_entry
            {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetTextureStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, false);
                    }
                }
                
                DebugStringOut("\n", false);
            }
    ;

stage_entry_save:
        stage_entry    SAVE
    ;

stage_entry:
        stage_color_op
    |   stage_color_arg0
    |   stage_color_arg1
    |   stage_color_arg2
    |   stage_alpha_op
    |   stage_alpha_arg0
    |   stage_alpha_arg1
    |   stage_alpha_arg2
    |   stage_result_arg
    |   stage_constant
    |   stage_bumpenvmat00
    |   stage_bumpenvmat01
    |   stage_bumpenvmat10
    |   stage_bumpenvmat11
    |   stage_bumpenvlscale
    |   stage_bumpenvloffset
    |   stage_texcoordindex
    |   stage_textransflags
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: stage_entry");
                yyclearin;
            }
    ;

// This must NOT be grouped w/ the stage entries!
stage_texture:
        TSS_TEXTURE ASSIGN  stage_texture_map_ndl
            {
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetNDLMap($3);
            }
    |   TSS_TEXTURE ASSIGN  stage_texture_map_ndl_decal
            {
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetDecalMap($3);
            }
    |   TSS_TEXTURE ASSIGN  attribute_name
            {
                if (g_pkCurrNSBShader)
                {
                    g_bGlobalAttributes = false;
                    g_pkCurrAttribTable = 
                        g_pkCurrNSBShader->GetAttributeTable();
                }
                if (g_pkCurrAttribTable)
                {
                    NiShaderAttributeDesc* pkAttrib = 
                        g_pkCurrAttribTable->GetAttributeByName($3);
                    if (!pkAttrib)
                    {
                        // ERROR
                    }
                    else
                    {
                        unsigned int uiValue;
                        const char* pszValue;
                        
                        if (!pkAttrib->GetValue_Texture(uiValue, pszValue) )
                        {
                            // ERROR
                        }
                        else
                        {
                            uiValue |= NiD3DTextureStage::TSTF_MAP_SHADER;
                            if (g_pkCurrTextureStage)
                                g_pkCurrTextureStage->SetShaderMap(uiValue);
                        }
                    }
                }
                g_pkCurrAttribTable = 0;
                
                delete [] $3;
            }
    ;

// Determine the 'pre-defined' Gamebryo map/slot to use
stage_texture_map_ndl:
        NTM_BASE    {   $$ = NiD3DTextureStage::TSTF_NDL_BASE;      }
    |   NTM_DARK    {   $$ = NiD3DTextureStage::TSTF_NDL_DARK;      }
    |   NTM_DETAIL  {   $$ = NiD3DTextureStage::TSTF_NDL_DETAIL;    }
    |   NTM_GLOSS   {   $$ = NiD3DTextureStage::TSTF_NDL_GLOSS;     }
    |   NTM_GLOW    {   $$ = NiD3DTextureStage::TSTF_NDL_GLOW;      }
    |   NTM_BUMP    {   $$ = NiD3DTextureStage::TSTF_NDL_BUMP;      }
    ;
    
// Determine the 'pre-defined' Gamebryo decal map/slot to use
stage_texture_map_ndl_decal:
        NTM_DECAL   N_INT   
            {
                $$ = NiD3DTextureStage::TSTF_MAP_DECAL | $2;
            }
    ;

stage_color_op:
        TSS_COLOROP    ASSIGN    stage_texture_operation
            {
                sprintf(g_szDSO, "ColorOp            = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLOROP;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_color_arg0:
        TSS_COLORARG0    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "ColorArg0          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG0;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_color_arg1:
        TSS_COLORARG1    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "ColorArg1          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG1;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_color_arg2:
        TSS_COLORARG2    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "ColorArg2          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_COLORARG2;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_alpha_op:
        TSS_ALPHAOP        ASSIGN    stage_texture_operation
            {
                sprintf(g_szDSO, "AlphaOp            = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAOP;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_alpha_arg0:
        TSS_ALPHAARG0    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "AlphaArg0          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG0;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_alpha_arg1:
        TSS_ALPHAARG1    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "AlphaArg1          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG1;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_alpha_arg2:
        TSS_ALPHAARG2    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "AlphaArg2          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_ALPHAARG2;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_result_arg:
        TSS_RESULTARG    ASSIGN    stage_texture_argument
            {
                sprintf(g_szDSO, "ResultArg          = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_RESULTARG;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_constant:
        TSS_CONSTANT    ASSIGN    N_HEX
            {
                sprintf(g_szDSO, "Constant           = 0x%08x", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_CONSTANT;
                g_uiCurrStateValue = $3;    
            }
    ;

stage_bumpenvmat00:
        TSS_BUMPENVMAT00    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvMat00       = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT00;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVMAT00    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvMat00       = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
stage_bumpenvmat01:
        TSS_BUMPENVMAT01    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvMat01       = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT01;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVMAT01    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvMat01       = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
stage_bumpenvmat10:
        TSS_BUMPENVMAT10    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvMat10       = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT10;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVMAT10    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvMat10       = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
stage_bumpenvmat11:
        TSS_BUMPENVMAT11    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvMat11       = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVMAT11;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVMAT11    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvMat11       = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
stage_bumpenvlscale:
        TSS_BUMPENVLSCALE    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvLScale      = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVLSCALE;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVLSCALE    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvLScale      = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
stage_bumpenvloffset:
        TSS_BUMPENVLOFFSET    ASSIGN    N_FLOAT
            {
                sprintf(g_szDSO, "BumpEnvLOffset     = %8.5f", $3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_BUMPENVLOFFSET;
                g_uiCurrStateValue = F2DW($3);
            }
    |   TSS_BUMPENVLOFFSET    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BumpEnvLOffset     = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;

stage_texcoordindex:
        TSS_TEXCOORDINDEX    ASSIGN    stage_texcoordindex_flags    N_INT   
            {
                int iValue = $3 | $4;
                sprintf(g_szDSO, "TexCoordIndex      = 0x%08x", iValue);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXCOORDINDEX;
                g_uiCurrStateValue = iValue;
            }
    |   TSS_TEXCOORDINDEX    ASSIGN    stage_texcoordindex_flags    USEMAPINDEX
            {
                int iValue = $3;
                sprintf(g_szDSO, "TexCoordIndex      = 0x%08x", iValue);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXCOORDINDEX;
                g_uiCurrStateValue = iValue;

                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseIndexFromMap(true);
            }
    ;
    
stage_textransflags:
        TSS_TEXTURETRANSFORMFLAGS    
        ASSIGN    
        stage_texturetransformflags_count 
        stage_texturetransformflags_optional_projection
            {
                sprintf(g_szDSO, "TextureTransformFlags= COUNT%d", (int)$3);
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = (unsigned int)$3 | (unsigned int)$4;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            }
    |   TSS_TEXTURETRANSFORMFLAGS   ASSIGN    TTFF_PROJECTED
            {
                sprintf(g_szDSO, "TextureTransformFlags= NID3DTTFF_PROJECTED");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = (unsigned int)
                    NSBStageAndSamplerStates::NID3DTTFF_PROJECTED;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            }
    |   TSS_TEXTURETRANSFORMFLAGS    ASSIGN    TTFF_DISABLE
            {
                sprintf(g_szDSO, "TextureTransformFlags= DISABLE");
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DTSS_TEXTURETRANSFORMFLAGS;
                g_uiCurrStateValue = 
                    NSBStageAndSamplerStates::NID3DTTFF_DISABLE;
                
                if (g_pkCurrTextureStage)
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
            }
    ;

stage_texturetransformflags_count:
        TTFF_COUNT1     {   $$ = NSBStageAndSamplerStates::NID3DTTFF_COUNT1; }
    |   TTFF_COUNT2     {   $$ = NSBStageAndSamplerStates::NID3DTTFF_COUNT2; }
    |   TTFF_COUNT3     {   $$ = NSBStageAndSamplerStates::NID3DTTFF_COUNT3; }
    |   TTFF_COUNT4     {   $$ = NSBStageAndSamplerStates::NID3DTTFF_COUNT4; }
    ;
    
stage_texturetransformflags_optional_projection:
        /* empty */     
            {   $$ = 0; }
    |   TTFF_PROJECTED
            {   $$ = NSBStageAndSamplerStates::NID3DTTFF_PROJECTED;  }
    ;

stage_texture_operation:
        TOP_DISABLE
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_DISABLE;                    }
    |   TOP_SELECTARG1
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_SELECTARG1;                 }
    |   TOP_SELECTARG2
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_SELECTARG2;                 }
    |   TOP_MODULATE
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATE;                   }
    |   TOP_MODULATE2X
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATE2X;                 }
    |   TOP_MODULATE4X
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATE4X;                 }
    |   TOP_ADD
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_ADD;                        }
    |   TOP_ADDSIGNED
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_ADDSIGNED;                  }
    |   TOP_ADDSIGNED2X
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_ADDSIGNED2X;                }
    |   TOP_SUBTRACT
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_SUBTRACT;                   }
    |   TOP_ADDSMOOTH
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_ADDSMOOTH;                  }
    |   TOP_BLENDDIFFUSEALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BLENDDIFFUSEALPHA;          }
    |   TOP_BLENDTEXTUREALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BLENDTEXTUREALPHA;          }
    |   TOP_BLENDFACTORALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BLENDFACTORALPHA;           }
    |   TOP_BLENDTEXTUREALPHAPM
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BLENDTEXTUREALPHAPM;        }
    |   TOP_BLENDCURRENTALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BLENDCURRENTALPHA;          }
    |   TOP_PREMODULATE
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_PREMODULATE;                }
    |   TOP_MODULATEALPHA_ADDCOLOR
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATEALPHA_ADDCOLOR;     }
    |   TOP_MODULATECOLOR_ADDALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATECOLOR_ADDALPHA;     }
    |   TOP_MODULATEINVALPHA_ADDCOLOR
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATEINVALPHA_ADDCOLOR;  }
    |   TOP_MODULATEINVCOLOR_ADDALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MODULATEINVCOLOR_ADDALPHA;  }
    |   TOP_BUMPENVMAP
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BUMPENVMAP;                 }
    |   TOP_BUMPENVMAPLUMINANCE
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_BUMPENVMAPLUMINANCE;        }
    |   TOP_DOTPRODUCT3
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_DOTPRODUCT3;                }
    |   TOP_MULTIPLYADD
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_MULTIPLYADD;                }
    |   TOP_LERP
            {   $$ = NSBStageAndSamplerStates::NID3DTOP_LERP;                       }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: stage_texture_operation");
                yyclearin;
            }
    ;
    
stage_texture_argument:
        TA_CURRENT        stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_CURRENT | $2;    }
    |   TA_DIFFUSE        stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_DIFFUSE | $2;    }
    |   TA_SELECTMASK    stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_SELECTMASK | $2; }
    |   TA_SPECULAR        stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_SPECULAR | $2;   }
    |   TA_TEMP            stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_TEMP | $2;       }
    |   TA_TEXTURE        stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_TEXTURE | $2;    }
    |   TA_TFACTOR        stage_texture_argument_modifiers_optional
            {   $$ = NSBStageAndSamplerStates::NID3DTA_TFACTOR | $2;    }
    ;
    
stage_texture_argument_modifiers_optional:
        /* empty */                         {   $$ = 0;     }
    |   stage_texture_argument_modifier     {   $$ = $1;    }
    ;
    
stage_texture_argument_modifier:    
        TA_ALPHAREPLICATE    TA_COMPLEMENT
            {
                $$ = NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE | 
                    NSBStageAndSamplerStates::NID3DTA_COMPLEMENT;
            }
    |   TA_COMPLEMENT    TA_ALPHAREPLICATE
            {
                $$ = NSBStageAndSamplerStates::NID3DTA_COMPLEMENT |
                    NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE;
            }
    |   TA_ALPHAREPLICATE
            {   $$ = NSBStageAndSamplerStates::NID3DTA_ALPHAREPLICATE;    }
    |   TA_COMPLEMENT
            {   $$ = NSBStageAndSamplerStates::NID3DTA_COMPLEMENT;        }
    ;

stage_texcoordindex_flags:
        /* empty */
            {   $$ = 0;                                                                 }
    |   TCI_PASSTHRU
            {   $$ = NSBStageAndSamplerStates::NID3DTSI_PASSTHRU;                       }
    |   TCI_CAMERASPACENORMAL
            {   $$ = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACENORMAL;              }
    |   TCI_CAMERASPACEPOSITION
            {   $$ = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACEPOSITION;            }
    |   TCI_CAMERASPACEREFLECT
            {   $$ = NSBStageAndSamplerStates::NID3DTSI_CAMERASPACEREFLECTIONVECTOR;    }
    |   TCI_SPHEREMAP
            {   $$ = NSBStageAndSamplerStates::NID3DTSI_SPHEREMAP;                      }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: stage_texcoordindex_flags");
                yyclearin;
            }
    ;

stage_textransmatrix:
        TSS_TEXTRANSMATRIX    ASSIGN    stage_textransmatrix_assignment
            {
                // The set will be performed in the assignment section!
            }
    ;

stage_textransmatrix_assignment:
        TTSRC_GLOBAL    stage_textransmatrix_option    N_STRING
            {
                unsigned int uiFlags = NiD3DTextureStage::TSTTF_GLOBAL;
                
                uiFlags |= (int)$2;

                if (g_pkCurrTextureStage)
                {
                    const char* pszGlobalName = $3;
                    g_pkCurrTextureStage->SetTextureTransformFlags(uiFlags);
                    g_pkCurrTextureStage->SetGlobalName(pszGlobalName);
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
                }
                
                delete [] $3;
            }
    |   TTSRC_CONSTANT    
            {
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
        stage_textransmatrix_option    float_values_16
            {
                unsigned int uiFlags = NiD3DTextureStage::TSTTF_CONSTANT;
        
                uiFlags |= (int)$3;

                if (g_pkCurrTextureStage)
                {
                    D3DMATRIX kTrans;
                    
                    kTrans._11 = g_afValues[ 0];
                    kTrans._12 = g_afValues[ 1];
                    kTrans._13 = g_afValues[ 2];
                    kTrans._14 = g_afValues[ 3];
                    kTrans._21 = g_afValues[ 4];
                    kTrans._22 = g_afValues[ 5];
                    kTrans._23 = g_afValues[ 6];
                    kTrans._24 = g_afValues[ 7];
                    kTrans._31 = g_afValues[ 8];
                    kTrans._32 = g_afValues[ 9];
                    kTrans._33 = g_afValues[10];
                    kTrans._34 = g_afValues[11];
                    kTrans._41 = g_afValues[12];
                    kTrans._42 = g_afValues[13];
                    kTrans._43 = g_afValues[14];
                    kTrans._44 = g_afValues[15];
                    
                    g_pkCurrTextureStage->SetTextureTransformFlags(uiFlags);
                    g_pkCurrTextureStage->SetTextureTransformation(kTrans);
                    g_pkCurrTextureStage->SetUseTextureTransformation(true);
                }
                
            }
    ;

stage_textransmatrix_option:
        /* empty */             {   $$ = NiD3DTextureStage::TSTTF_NI_NO_CALC;           }
    |   TT_WORLD_PARALLEL       {   $$ = NiD3DTextureStage::TSTTF_NI_WORLD_PARALLEL;    }
    |   TT_WORLD_PERSPECTIVE    {   $$ = NiD3DTextureStage::TSTTF_NI_WORLD_PERSPECTIVE; }
    |   TT_WORLD_SPHERE_MAP     {   $$ = NiD3DTextureStage::TSTTF_NI_WORLD_SPHERE_MAP;  }
    |   TT_CAMERA_SPHERE_MAP    {   $$ = NiD3DTextureStage::TSTTF_NI_CAMERA_SPHERE_MAP; }
    |   TT_SPECULAR_CUBE_MAP    {   $$ = NiD3DTextureStage::TSTTF_NI_SPECULAR_CUBE_MAP; }
    |   TT_DIFFUSE_CUBE_MAP     {   $$ = NiD3DTextureStage::TSTTF_NI_DIFFUSE_CUBE_MAP;  }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: stage_textransmatrix_option");
                yyclearin;
            }
    ;
        
//---------------------------------------------------------------------------
// Samplers
//---------------------------------------------------------------------------
sampler:
        SAMPLER    N_INT   optional_string
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Sampler Start %3d - %s\n", $2, $3);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrPass)
                {
                    g_pkCurrTextureStage = 
                        g_pkCurrPass->GetStage((int)$2);
                }
            }
            sampler_entry_list_optional
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Sampler End %3d - %s\n", (int)$2, $3);
                DebugStringOut(g_szDSO);

                g_pkCurrTextureStage = 0;

                if (strcmp($3, ""))
                    delete [] $3;
            }
    ;
    
sampler_entry_list_optional:
        /* empty */
    |   sampler_entry_list
    ;
    
sampler_entry_list:
        sampler_entry_list    sampler_entry_save_optional
    |   sampler_entry_save_optional
    ;

sampler_entry_save_optional:
        sampler_entry_save
            {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetSamplerStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, true);
                    }
                }
                
                DebugStringOut("    SAVE\n", false);
            }
    |   sampler_entry
            {
                if (g_pkCurrTextureStage)
                {
                    NSBStateGroup* pkGroup = 
                        g_pkCurrTextureStage->GetSamplerStageGroup();
                    if (pkGroup)
                    {
                        pkGroup->SetState(g_uiCurrStateState, 
                            g_uiCurrStateValue, false);
                    }
                }
                
                DebugStringOut("\n", false);
            }
    |   stage_texture
            {
                // Do nothing. It's handles in the stage_texture block!
                DebugStringOut("Sampler Texture!\n");
            }
    ;

sampler_entry_save:
        sampler_entry    SAVE
    ;

sampler_entry:
         sampler_addressu
    |   sampler_addressv
    |   sampler_addressw
    |   sampler_bordercolor
    |   sampler_magfilter
    |   sampler_minfilter
    |   sampler_mipfilter
    |   sampler_mipmaplodbias
    |   sampler_maxmiplevel
    |   sampler_maxanisotropy
    |   sampler_srgbtexture
    |   sampler_elementindex
    |   sampler_dmapoffset
    |   sampler_alphakill
    |   sampler_colorkeyop
    |   sampler_colorsign
    |   sampler_colorkeycolor
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: sampler_entry");
                yyclearin;
            }
    ;

sampler_addressu:
        TSAMP_ADDRESSU    ASSIGN    sampler_texture_address
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSU;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "AddressU             = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_addressv:
        TSAMP_ADDRESSV    ASSIGN    sampler_texture_address
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSV;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "AddressV             = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_addressw:
        TSAMP_ADDRESSW    ASSIGN    sampler_texture_address
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ADDRESSW;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "AddressW             = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_bordercolor:
        TSAMP_BORDERCOLOR    ASSIGN    N_HEX
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_BORDERCOLOR;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "BorderColor         = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_BORDERCOLOR    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "BorderColor         = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_magfilter:
        TSAMP_MAGFILTER    ASSIGN    sampler_texture_filter
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAGFILTER;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "MagFilter          = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
            
sampler_minfilter:
        TSAMP_MINFILTER    ASSIGN    sampler_texture_filter
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MINFILTER;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "MinFilter          = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_mipfilter:
        TSAMP_MIPFILTER    ASSIGN    sampler_texture_filter
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MIPFILTER;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "MipFilter          = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_mipmaplodbias:
        TSAMP_MIPMAPLODBIAS    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MIPMAPLODBIAS;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "MipMapLODBias      = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_MIPMAPLODBIAS    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "MipMapLODBias      = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_maxmiplevel:
        TSAMP_MAXMIPLEVEL    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAXMIPLEVEL;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "MaxMipLevel        = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_MAXMIPLEVEL    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "MaxMipLevel        = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_maxanisotropy:
        TSAMP_MAXANISOTROPY    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_MAXANISOTROPY;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "MaxAnisotropy      = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_MAXANISOTROPY    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "MaxAnisotropy      = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_srgbtexture:
        TSAMP_SRGBTEXTURE    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_SRGBTEXTURE;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "SRGBTexture        = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_SRGBTEXTURE    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "SRGBTexture        = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_elementindex:
        TSAMP_ELEMENTINDEX    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ELEMENTINDEX;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "ElementIndex       = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_ELEMENTINDEX    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "ElementIndex       = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_dmapoffset:
        TSAMP_DMAPOFFSET    ASSIGN    N_INT   
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_DMAPOFFSET;
                g_uiCurrStateValue = (unsigned int)$3;
                
                sprintf(g_szDSO, "DMapOffset         = %d", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_DMAPOFFSET    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "DMapOffset         = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_alphakill:
        TSAMP_ALPHAKILL    ASSIGN    sampler_texture_alphakill
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_ALPHAKILL;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "AlphaKill          = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_ALPHAKILL    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "AlphaKill          = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;
    
sampler_colorkeyop:
        TSAMP_COLORKEYOP    ASSIGN    sampler_texture_colorkeyop
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORKEYOP;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "ColorKeyOp         = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_colorsign:
        TSAMP_COLORSIGN    ASSIGN    N_STRING
            {
                g_uiCurrStateValue = 0;
                
                sprintf(g_szDSO, "ColorSign          = ");
                // See if there is an r,g,b, and/or a
                // in the string
                if (strtok($3, "r") || strtok($3, "R"))
                {
                    g_uiCurrStateValue |= 0x20000000;
                    strcat(g_szDSO, "Rs");
                }
                if (strtok($3, "g") || strtok($3, "G"))
                {
                    g_uiCurrStateValue |= 0x40000000;
                    strcat(g_szDSO, "Gs");
                }
                if (strtok($3, "b") || strtok($3, "B"))
                {
                    g_uiCurrStateValue |= 0x80000000;
                    strcat(g_szDSO, "Bs");
                }
                if (strtok($3, "a") || strtok($3, "A"))
                {
                    g_uiCurrStateValue |= 0x10000000;
                    strcat(g_szDSO, "As");
                }
                DebugStringOut(g_szDSO);

                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORSIGN;

                delete [] $3;
            }
    |   TSAMP_COLORSIGN    ASSIGN    '0'
            {
                // No color sign!
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORSIGN;
                g_uiCurrStateValue = 0;
                
                sprintf(g_szDSO, "ColorSign          = UNSIGNED");
                DebugStringOut(g_szDSO);
            }
    ;
    
sampler_colorkeycolor:
        TSAMP_COLORKEYCOLOR    ASSIGN    N_HEX
            {
                g_uiCurrStateState = 
                    NSBStageAndSamplerStates::NID3DSAMP_COLORKEYCOLOR;
                g_uiCurrStateValue = $3;
                
                sprintf(g_szDSO, "ColorKeyColor      = 0x%08x", (int)$3);
                DebugStringOut(g_szDSO);
            }
    |   TSAMP_COLORKEYCOLOR    ASSIGN    attribute_name
            {
                sprintf(g_szDSO, "ColorKeyColor      = %s", $3);
                DebugStringOut(g_szDSO);

                delete [] $3;
            }
    ;

sampler_texture_address:
        TADDR_WRAP
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_WRAP;          }
    |   TADDR_MIRROR
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_MIRROR;        }
    |   TADDR_CLAMP
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_CLAMP;         }
    |   TADDR_BORDER
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_BORDER;        }
    |   TADDR_MIRRORONCE
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_MIRRORONCE;    }
    |   TADDR_CLAMPTOEDGE
            {   $$ = NSBStageAndSamplerStates::NID3DTADDRESS_CLAMPTOEDGE;   }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: sampler_texture_address");
                yyclearin;
            }
    ;
    
sampler_texture_filter:
        TEXF_NONE
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_NONE;              }
    |   TEXF_POINT
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_POINT;             }
    |   TEXF_LINEAR
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_LINEAR;            }
    |   TEXF_ANISOTROPIC
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_ANISOTROPIC;       }
    |   TEXF_PYRAMIDALQUAD
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_PYRAMIDALQUAD;     }
    |   TEXF_GAUSSIANQUAD
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_GAUSSIANQUAD;      }
    |   TEXF_QUINCUNX
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_QUINCUNX;          }
    |   TEXF_FLATCUBIC
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_FLATCUBIC;         }
    |   TEXF_GAUSSIANCUBIC
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_GAUSSIANCUBIC;     }
    |   DTEXF_MAX
            {   $$ = NSBStageAndSamplerStates::NID3DTEXF_MAX;               }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: sampler_texture_filter");
                yyclearin;
            }
    ;

sampler_texture_alphakill:
        TAK_DISABLE
            {   $$ = NSBStageAndSamplerStates::NID3DTALPHAKILL_DISABLE;     }
    |   TAK_ENABLE
            {   $$ = NSBStageAndSamplerStates::NID3DTALPHAKILL_ENABLE;      }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: sampler_texture_alphakill");
                yyclearin;
            }
    ;

sampler_texture_colorkeyop:
        TCKOP_DISABLE
            {   $$ = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_DISABLE;    }
    |   TCKOP_ALPHA
            {   $$ = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_ALPHA;      }
    |   TCKOP_RGBA
            {   $$ = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_RGBA;       }
    |   TCKOP_KILL
            {   $$ = NSBStageAndSamplerStates::NID3DTCOLORKEYOP_KILL;       }
    |   error    '\n'
            {
                NSFParsererror("Syntax Error: sampler_colorkeyop");
                yyclearin;
            }
    ;
        
//---------------------------------------------------------------------------
// Passes
//---------------------------------------------------------------------------
pass_component_list:
        pass_component_list    pass_component
    |   pass_component
    ;
    
pass_component:
        renderstate_list_with_brackets
    |   vertexshader_program_entry
    |   vs_constantmap_with_brackets
    |   pixelshader_program_entry
    |   ps_constantmap_with_brackets
    |   stage_or_sampler
    |   userdefineddata_block
    ;

pass:
        PASS    optional_string
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Pass Start %s\n", $2);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                
                if (g_pkCurrImplementation)
                {
                    g_pkCurrPass = 
                        g_pkCurrImplementation->GetPass(g_uiCurrPassIndex);
                }
            }
            pass_component_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Pass End %s\n", $2);
                DebugStringOut(g_szDSO);

                g_pkCurrPass = 0;
                g_uiCurrPassIndex++;

                if (strcmp($2, ""))
                    delete [] $2;
            }
    ;

//---------------------------------------------------------------------------
// Implementations
//---------------------------------------------------------------------------
implementation_component_list_optional:
        /* empty */
    |   implementation_component_list
    ;
    
implementation_component_list:
        implementation_component_list    implementation_component
    |   implementation_component
    ;
    
implementation_component:
        renderstate_list_with_brackets
    |   packing_definition_declaration
    |   pass
    |   requirement_list_with_brackets
    |   vs_constantmap_with_brackets
    |   ps_constantmap_with_brackets
    |   userdefined_classname
    |   userdefineddata_block
    ;
    
implementation:
        IMPLEMENTATION    N_STRING
        L_ACCOLADE
            {
                sprintf(g_szDSO, "Implementation Start %s\n", $2);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                if (g_pkCurrNSBShader)
                {
                    g_pkCurrImplementation = 
                        g_pkCurrNSBShader->GetImplementation($2, true,
                            g_uiCurrImplementation);
                    if (g_pkCurrImplementation->GetIndex() == 
                        g_uiCurrImplementation)
                    {
                        g_uiCurrImplementation++;
                    }
                    g_uiCurrPassIndex = 0;
                }                    
            }
            optional_description
                {
                    sprintf(g_szDSO, "Description: %s\n", $5);
                    DebugStringOut(g_szDSO);
                    
                    if (g_pkCurrImplementation)
                        g_pkCurrImplementation->SetDesc($5);
                    if ($5 && strcmp($5, ""))
                        delete [] $5;
                }
            implementation_component_list_optional
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "Implementation End %s\n", $2);
                DebugStringOut(g_szDSO);

                g_pkCurrImplementation = 0;
                
                delete [] $2;
            }
    ;

//---------------------------------------------------------------------------
// UserDefinedData
//---------------------------------------------------------------------------
userdefineddata:
        string_or_quote ASSIGN  N_INT
            {
                sprintf(g_szDSO, "Integer............%s\n", $1);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%d\n", $3);
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
					unsigned int uiValue = (unsigned int)$3;
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
					if (!g_pkCurrUDDataBlock->AddEntry($1, uiFlags, 
						sizeof(unsigned int), sizeof(unsigned int), 
						(void*)&uiValue, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $1);
					}
				}                
            }
    |   string_or_quote ASSIGN  N_BOOL
            {
                sprintf(g_szDSO, "Boolean............%s\n", $1);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%s\n", $3 ? "TRUE" : "FALSE");
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;

				if (g_pkCurrUDDataBlock)
				{
					bool bValue = $3 ? true : false;
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
					if (!g_pkCurrUDDataBlock->AddEntry($1, uiFlags, 
						sizeof(bool), sizeof(bool), (void*)&bValue, 
						true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $1);
					}
				}                
            }
    |   string_or_quote ASSIGN  float_values_list
            {
                sprintf(g_szDSO, "Floats (%2d)........%s\n", 
                    g_uiFloatValues, $1);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                for (unsigned int ui = 0; ui < g_uiFloatValues; ui++)
                {
                    if ((ui % 4) == 0)
                        DebugStringOut("");
                    sprintf(g_szDSO, "%-8.5f", g_afValues[ui]);
                    if ((((ui + 1) % 4) == 0) || (ui + 1 == g_uiFloatValues))
                        strcat(g_szDSO, "\n");
                    DebugStringOut(g_szDSO, false);
                }
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
					unsigned int uiFlags = 0;
					
					switch (g_uiFloatValues)
					{
					case 1:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
						break;
					case 2:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
						break;
					case 3:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
						break;
					case 4:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
						break;
					case 8:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT8;
						break;
					case 9:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
						break;
					case 12:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT12;
						break;
					case 16:
						uiFlags = NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
						break;
					}
                    uiFlags |= 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;
					
					if (uiFlags == 0)
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Invalid number of floats!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $1);
					}
					else
					if (!g_pkCurrUDDataBlock->AddEntry($1, uiFlags, 
						sizeof(float) * g_uiFloatValues, 
						sizeof(float), (void*)g_afValues, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $1);
					}
				}                

                // Reset the float arrays, so any entries that follow this
                // one will be handled correctly
                ResetFloatValueArray();
                ResetFloatRangeArrays();
            }
    |   string_or_quote ASSIGN  string_or_quote
            {
                sprintf(g_szDSO, "String.............%s\n", $1);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;
                sprintf(g_szDSO, "%s\n", $3);
                DebugStringOut(g_szDSO);
                g_iDSOIndent -= 4;
                
				if (g_pkCurrUDDataBlock)
				{
                    unsigned int uiFlags = 
                        NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE | 
                        NiShaderAttributeDesc::ATTRIB_TYPE_STRING;
					if (!g_pkCurrUDDataBlock->AddEntry($1, uiFlags, 
						sizeof(char) * strlen($3), sizeof(char) * strlen($3), 
						(void*)$3, true))
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedData at line %d\n"
                            "    Name = %s\n"
                            "	 Failed to add!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $1);
					}
				}                

                delete [] $3;
            }
    ;
    
userdefineddata_list:
        userdefineddata
    |   userdefineddata userdefineddata_list
    ;
    
userdefineddata_block:
        USERDEFINEDDATA N_STRING
        L_ACCOLADE
            {
                sprintf(g_szDSO, "UserDefinedDataBlock Start %s\n", $2);
                DebugStringOut(g_szDSO);
                g_iDSOIndent += 4;

                // Reset the float arrays, then each one will reset them
                // when they are done being processed
                ResetFloatValueArray();
                ResetFloatRangeArrays();

			    if (g_pkCurrPass)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrPass->GetUserDefinedDataSet();
				}
				else
				if (g_pkCurrImplementation)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrImplementation->GetUserDefinedDataSet();
				}
				else
				if (g_pkCurrNSBShader)
			    {
					g_pkCurrUDDataSet = 
						g_pkCurrNSBShader->GetUserDefinedDataSet();
				}

                if (!g_pkCurrUDDataSet)
                {
                    g_pkCurrUDDataSet = new NSBUserDefinedDataSet();
                }

                if (!g_pkCurrUDDataSet)
                {
                    NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                        true, "* ALLOCATION ERROR: %s\n"
                        "    UserDefinedDataSet creation at line %d\n", 
                        g_pkFile->GetFilename(), 
                        NSFParserGetLineNumber());
                }
                else
                {
			        if (g_pkCurrPass)
			        {
					    g_pkCurrPass->SetUserDefinedDataSet(
					        g_pkCurrUDDataSet);
				    }
				    else
				    if (g_pkCurrImplementation)
			        {
						g_pkCurrImplementation->SetUserDefinedDataSet(
						    g_pkCurrUDDataSet);
				    }
				    else
				    if (g_pkCurrNSBShader)
			        {
						g_pkCurrNSBShader->SetUserDefinedDataSet(
						    g_pkCurrUDDataSet);
				    }
                }
				
				if (g_pkCurrUDDataSet)
				{
					g_pkCurrUDDataBlock = 
						g_pkCurrUDDataSet->GetBlock($2, false);
					if (g_pkCurrUDDataBlock)
					{
                        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
                            true, "* PARSE ERROR: %s\n"
                            "    UserDefinedDataBlock at line %d\n"
                            "    Name = %s\n"
                            "	 ALREADY EXISTS!\n",
                            g_pkFile->GetFilename(), 
                            NSFParserGetLineNumber(), $2);
					}
					else
					{
						g_pkCurrUDDataBlock = 
							g_pkCurrUDDataSet->GetBlock($2, true);
					}
					assert(g_pkCurrUDDataBlock);
				}
            }
        userdefineddata_list
        R_ACCOLADE
            {
                g_iDSOIndent -= 4;
                sprintf(g_szDSO, "UserDefinedDataBlock End %s\n", $2);
                DebugStringOut(g_szDSO);

				g_pkCurrUDDataSet = 0;
				g_pkCurrUDDataBlock = 0;

                delete [] $2;
            }
    ;

//---------------------------------------------------------------------------

%%

//---------------------------------------------------------------------------
int iErrors = 0;
extern void NSFParserResetLineNumber();
extern void NSFParserReset(); 
extern void NSFParserReleaseBuffer();
//---------------------------------------------------------------------------
int ParseShader(const char* pszFileName)
{ 
    NSFParserResetLineNumber();
    g_pkFile = new NSFTextFile();

    NSFParserlval.fval = 0.0f;
    NSFParserlval.ival = 0;
    NSFParserlval.sval = 0;
    NSFParserlval.dword = 0;
    NSFParserlval.word = 0;
    NSFParserlval.byte = 0;
    NSFParserlval.bval = false;

    if (!pszFileName)
    {
        delete g_pkFile;
        sprintf(g_szDSO, "err: need input file\n");
        DebugStringOut(g_szDSO);
        return -1;
    };

    NSFParsedShader* pkParsedShader;
    NiTListIterator    pos = g_kParsedShaderList.GetHeadPos();
    while (pos)
    {
        pkParsedShader = g_kParsedShaderList.GetNext(pos);
        delete pkParsedShader;
    }
    g_kParsedShaderList.RemoveAll();
    g_pkCurrShader = 0;

    if (g_pkFile->Load(pszFileName) != 0)
    {
        delete g_pkFile;
        sprintf(g_szDSO, "err: file not found!\n");
        DebugStringOut(g_szDSO);
        return -1;
    }

    iErrors = -1;
    yyparse ();
    if (iErrors != -1)
    {
        iErrors++;
        printf ( "*FAILURE! %d errors found.\n" , iErrors);
        sprintf(g_szDSO, "*FAILURE! %d errors found.\n" , iErrors);
        DebugStringOut(g_szDSO);

        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, 
            false, "* PARSE ERROR: %s\n"
            "    FAILED - %d errors found\n",
            g_pkFile->GetFilename(), iErrors);
    }
        
    delete g_pkFile;
    g_pkFile = 0;

    if (iErrors == -1)    
        return 0;

    return iErrors;
}
//---------------------------------------------------------------------------
void ResetParser()
{
    NSFParserReset();
} 
//---------------------------------------------------------------------------
void CleanupParser()
{
    NSFParserReleaseBuffer();
}
//---------------------------------------------------------------------------
void DebugStringOut(char* pszOut, bool bIndent)
{
#if defined(_ENABLE_DEBUG_STRING_OUT_)
    if (g_bFirstDSOFileAccess)
    {
        g_pfDSOFile = fopen("NSFShaderParser.out", "wt");
        g_bFirstDSOFileAccess = false;
    }
    else
    {
        g_pfDSOFile = fopen("NSFShaderParser.out", "at");
    }

    if (bIndent)
    {
        for (int ii = 0; ii < g_iDSOIndent; ii++)
        {
            printf(" ");
            OutputDebugString(" ");
            if (g_pfDSOFile)
                fprintf(g_pfDSOFile, " ");
        }
    }
    printf(pszOut);
    OutputDebugString(pszOut);
    if (g_pfDSOFile)
    {
        fprintf(g_pfDSOFile, pszOut);
        fclose(g_pfDSOFile);
    }
#endif    //#if defined(_ENABLE_DEBUG_STRING_OUT_)
}
//---------------------------------------------------------------------------
unsigned int ResetFloatValueArray(void)
{
    g_uiFloatValues = 0;
    return g_uiFloatValues;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToValueArray(float fValue)
{
    if ((g_uiFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("Float array overflow!");
        return 0;
    }
    g_afValues[g_uiFloatValues++] = fValue;
    return g_uiFloatValues;
}
//---------------------------------------------------------------------------
void ResetFloatRangeArrays(void)
{
    g_uiLowFloatValues    = 0;
    g_uiHighFloatValues    = 0;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToLowArray(float fValue)
{
    if ((g_uiLowFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("Low Float array overflow!");
        return 0;
    }
    g_afLowValues[g_uiLowFloatValues++] = fValue;
    return g_uiLowFloatValues;
}
//---------------------------------------------------------------------------
unsigned int AddFloatToHighArray(float fValue)
{
    if ((g_uiHighFloatValues + 1) == FLOAT_ARRAY_SIZE)
    {
        DebugStringOut("High Float array overfHigh!");
        return 0;
    }
    g_afHighValues[g_uiHighFloatValues++] = fValue;
    return g_uiHighFloatValues;
}
//---------------------------------------------------------------------------
unsigned int DecodeAttribTypeString(char* pszAttribType)
{
    if (!pszAttribType || (strcmp(pszAttribType, "") == 0))
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
        
    // We need to look up the attribute in the attribute map, and then
    // return the type
    if (!g_pkCurrNSBShader)
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;

    // Local attributes override global!
    g_pkCurrAttribTable = g_pkCurrNSBShader->GetAttributeTable();
    if (!g_pkCurrAttribTable)
    {
        assert(!"Invalid attribute table during parse!");
        return 0;
    }
    
    NiShaderAttributeDesc* pkAttribDesc = 
        g_pkCurrAttribTable->GetAttributeByName(pszAttribType);
    if (!pkAttribDesc)
    {
        g_pkCurrAttribTable = g_pkCurrNSBShader->GetGlobalAttributeTable();
        if (!g_pkCurrAttribTable)
        {
            assert(!"Invalid attribute table during parse!");
            return 0;
        }
        pkAttribDesc = g_pkCurrAttribTable->GetAttributeByName(pszAttribType);
        if (!pkAttribDesc)
        {
            assert(!"Attribute not found!");
            return 0;
        }
    }
    
    g_pkCurrAttribTable = 0;
    
    return (unsigned int)(pkAttribDesc->GetType());
}
//---------------------------------------------------------------------------
unsigned int DecodePlatformString(char* pszPlatform)
{
    if (!pszPlatform || (strcmp(pszPlatform, "") == 0))
        return 0;
        
    char acTemp[64];

    unsigned int ui = 0;
    for (; ui < strlen(pszPlatform); ui++)
        acTemp[ui] = toupper(pszPlatform[ui]);
    acTemp[ui] = 0;
    
    if (stricmp(acTemp, "DX8") == 0)
        return NiShader::NISHADER_DX8;
    if (stricmp(acTemp, "DX9") == 0)
        return NiShader::NISHADER_DX9;
    if (stricmp(acTemp, "XBOX") == 0)
        return NiShader::NISHADER_XBOX;

    return 0;
}
//---------------------------------------------------------------------------
bool AddGlobalAttributeToConstantMap(char* pszName, 
    unsigned int uiRegisterStart, unsigned int uiRegisterCount)
{
    if (!g_pkCurrConstantMap)
        return false;
    
    // Cheat to force a copy of the data
    unsigned int uiFlags = 
        NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;

    unsigned int uiSize;

    // Look up the global attribute
    if (g_pkCurrNSBShader)
    {
        g_pkCurrAttribTable = 
            g_pkCurrNSBShader->GetGlobalAttributeTable();

        NiShaderAttributeDesc* pkAttribDesc = 
            g_pkCurrAttribTable->GetAttributeByName(pszName);
        if (pkAttribDesc)
        {
            if (NiD3DShaderConstantMapEntry::IsBool(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_BOOL;
                uiSize = sizeof(bool);
                bool bValue;
                
                pkAttribDesc->GetValue_Bool(bValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&bValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&bValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsUnsignedInt(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
                uiSize = sizeof(unsigned int);
                unsigned int uiValue;
                
                pkAttribDesc->GetValue_UnsignedInt(uiValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&uiValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&uiValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsFloat(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
                uiSize = sizeof(float);
                float fValue;
                
                pkAttribDesc->GetValue_Float(fValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&fValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&fValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint2(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
                uiSize = sizeof(NiPoint2);
                NiPoint2 kPt2Value;
                
                pkAttribDesc->GetValue_Point2(kPt2Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt2Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt2Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint3(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
                uiSize = sizeof(NiPoint3);
                NiPoint3 kPt3Value;
                
                pkAttribDesc->GetValue_Point3(kPt3Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt3Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kPt3Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsPoint4(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
                uiSize = sizeof(float) * 4;
                float afValue[4];
                float* pfValue = &afValue[0];
                
                pkAttribDesc->GetValue_Point4(pfValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsMatrix3(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
                uiSize = sizeof(NiMatrix3);
                NiMatrix3 kMat3Value;
                
                pkAttribDesc->GetValue_Matrix3(kMat3Value);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kMat3Value, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kMat3Value, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsMatrix4(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
                uiSize = sizeof(float) * 16;
                float afValue[16];
                float* pfValue = &afValue[0];
                
                pkAttribDesc->GetValue_Matrix4(pfValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)afValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            if (NiD3DShaderConstantMapEntry::IsColor(
                pkAttribDesc->GetType()))
            {
                uiFlags |= 
                    NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
                uiSize = sizeof(NiColorA);
                NiColorA kClrValue;
                
                pkAttribDesc->GetValue_ColorA(kClrValue);
                
                if (g_bConstantMapPlatformBlock)
                {
		            if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		                g_uiCurrentPlatforms, pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kClrValue, true))
                    {
                        // PROBLEM
                        return false;
                    }
                }
                else
                {
                    if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, 0, 
                        uiRegisterStart, uiRegisterCount, (char*)0, 
                        uiSize, uiSize, (void*)&kClrValue, true))
                    {
                        // PROBLEM!
                        return false;
                    }
                }
                
                return true;
            }
            else
            {
                assert(!"Invalid Global Attribute Type");
                return false;
            }
        }
    }        
    else
    {
        return false;
    }
    
    return true;
}
//---------------------------------------------------------------------------
bool SetupOperatorEntry(char* pszName, int iRegStart, int iRegCount, 
    char* pszEntry1, int iOperation, char* pszEntry2, bool bInverse, 
    bool bTranspose)
{
    if (!g_pkCurrConstantMap)
        return false;

    // Look up the 2 entries
    NSBConstantMap::NSBCM_Entry* pkEntry1;
    NSBConstantMap::NSBCM_Entry* pkEntry2;
    
    pkEntry1 = g_pkCurrConstantMap->GetEntryByKey(pszEntry1);
    pkEntry2 = g_pkCurrConstantMap->GetEntryByKey(pszEntry2);

    if (!pkEntry1 || !pkEntry2)    
    {
        NSFParsererror("CM_Operator operand not found\n");
        return false;
    }
    if (!(pkEntry1->IsDefined() || pkEntry1->IsGlobal() ||
          pkEntry1->IsAttribute() || pkEntry1->IsConstant()))
    {
        NSFParsererror("CM_Operator operand INVALID TYPE\n");
        return false;
    }
    if (!(pkEntry2->IsDefined() || pkEntry2->IsGlobal() ||
          pkEntry2->IsAttribute() || pkEntry2->IsConstant()))
    {
        NSFParsererror("CM_Operator operand INVALID TYPE\n");
        return false;
    }

    unsigned int uiEntry1;
    unsigned int uiEntry2;
    
    uiEntry1 = g_pkCurrConstantMap->GetEntryIndexByKey(pszEntry1);
    uiEntry2 = g_pkCurrConstantMap->GetEntryIndexByKey(pszEntry2);

    if ((uiEntry1 == 0xffffffff) || (uiEntry2 == 0xffffffff))    
    {
        NSFParsererror("CM_Operator operand INVALID INDEX\n");
        return false;
    }

    // Determine the results data type and set it in the flags
    NiShaderAttributeDesc::AttributeType eType1 = 
        pkEntry1->GetAttributeType();
    NiShaderAttributeDesc::AttributeType eType2 = 
        pkEntry2->GetAttributeType();

    if (pkEntry1->IsDefined())
    {
        // We have to look-up the type
        if (g_eConstMapMode == CONSTMAP_VERTEX)
        {
            eType1 = NiD3DSCM_Vertex::LookUpPredefinedMappingType(
                pkEntry1->GetKey());
        }
        else
        if (g_eConstMapMode == CONSTMAP_PIXEL)
        {
            eType1 = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        else
        {
            assert(!"Invalid constant map mode!");
            return false;
        }
    }
    if (pkEntry2->IsDefined())
    {
        // We have to look-up the type
        if (g_eConstMapMode == CONSTMAP_VERTEX)
        {
            eType2 = NiD3DSCM_Vertex::LookUpPredefinedMappingType(
                pkEntry2->GetKey());
        }
        else
        if (g_eConstMapMode == CONSTMAP_PIXEL)
        {
            eType2 = NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
        }
        else
        {
            assert(!"Invalid constant map mode!");
            return false;
        }
    }
        
    if ((eType1 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        NiD3DShaderConstantMapEntry::IsBool(eType1) ||
        NiD3DShaderConstantMapEntry::IsString(eType1) ||
        NiD3DShaderConstantMapEntry::IsTexture(eType1) ||
        (eType2 == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED) ||
        NiD3DShaderConstantMapEntry::IsBool(eType2) ||
        NiD3DShaderConstantMapEntry::IsString(eType2) ||
        NiD3DShaderConstantMapEntry::IsTexture(eType2))
    {
        NSFParsererror("Invalid Operator Type");
        return false;
    }

    NiShaderAttributeDesc::AttributeType eResultType = 
        DetermineOperatorResult(iOperation, eType1, eType2);
    if (eResultType == NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED)
    {
        NSFParsererror("Invalid Operator - Result was invalid");
        return false;
    }
    
    // We have two valid entries, so let's setup the ConstantMapEntry
    // NOTE: If NSBConstantMap did not store it's list the proper way,
    // ie, via AddTail, this method would not work!
    unsigned int uiExtra = iOperation | uiEntry1 | 
        (uiEntry2 << NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_SHIFT);
    if (bTranspose)
        uiExtra |= NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_TRANSPOSE;
    if (bInverse)
        uiExtra |= NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_INVERSE;

    unsigned int uiFlags = NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR | 
        NiD3DShaderConstantMapEntry::GetAttributeFlags(eResultType);

    if (g_bConstantMapPlatformBlock)
    {
		if (!g_pkCurrConstantMap->AddPlatformSpecificEntry(
		    g_uiCurrentPlatforms, pszName, uiFlags, uiExtra, 
            iRegStart, iRegCount, (char*)0))
        {
            // PROBLEM
            return false;
        }
    }
    else
    {
        if (!g_pkCurrConstantMap->AddEntry(pszName, uiFlags, uiExtra, 
            iRegStart, iRegCount, (char*)0))
        {
            // PROBLEM
            return false;
        }
    }
        
    return true;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineOperatorResult(int iOperation, 
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (iOperation)
    {
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY:
        return DetermineResultMultiply(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE:
        return DetermineResultDivide(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD:
        return DetermineResultAdd(eType1, eType2);
    case NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT:
        return DetermineResultSubtract(eType1, eType2);
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultMultiply(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultDivide(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultAdd(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
NiShaderAttributeDesc::AttributeType DetermineResultSubtract(
    NiShaderAttributeDesc::AttributeType eType1, 
    NiShaderAttributeDesc::AttributeType eType2)
{
    switch (eType1)
    {
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
    case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
    case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
    case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
        return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
    case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
                return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
                return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
            }
        }
        break;
    case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
        {
            switch (eType2)
            {
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED:
            case NiShaderAttributeDesc::ATTRIB_TYPE_BOOL:
            case NiShaderAttributeDesc::ATTRIB_TYPE_STRING:
            case NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT2:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_POINT4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3:
            case NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4:
            case NiShaderAttributeDesc::ATTRIB_TYPE_TEXTURE:
                return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
            case NiShaderAttributeDesc::ATTRIB_TYPE_COLOR:
                return NiShaderAttributeDesc::ATTRIB_TYPE_COLOR;
            }
        }
        break;
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}
//---------------------------------------------------------------------------
