#/ NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
#/
#/ This software is supplied under the terms of a license agreement or
#/ nondisclosure agreement with Numerical Design Limited and may not 
#/ be copied or disclosed except in accordance with the terms of that 
#/ agreement.
#/
#/      Copyright (c) 1996-2005 Numerical Design Limited.
#/      All Rights Reserved.
#/
#/ Numerical Design Limited, Chapel Hill, North Carolina 27514
#/ http://www.ndl.com

.set noat
.set noreorder
.text

.global PackTex
.ent PackTex
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackTex:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 3                 # $5 = 8 * uiVerts
        LW $24, 24($4)                # $24 = m_pkPackedTex
        LHU $3, 0($1)                 # $3 = uiIndex
        ADD $5, $5, $24               # $5 = &m_pkPackedTex[uiVerts]
        SLL $14, $3, 3                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        LW $15, 4($4)                 # $15 = m_pSourceTex
        NOP
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiIndex]

    TexLoop:
        ADD $1, $1, 2                 # m_pusTriList += 2
        SLL $14, $3, 3                # $14 = 8 * uiNextIndex
        LD $7, 0($25)                 # load m_pSourceTex[uiIndex].xy
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiNextIndex]
        SD $7, 0($24)                 # store m_pkPackedTex.xy
        ADD $24, $24, 8               # m_pkPackedTex += 8
        BNE $5, $24, TexLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackTex

.global PackVert
.ent PackVert
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVert:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LHU $3, 0($1)                 # $3 = uiIndex
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        LW $8, 0($4)                  # $8 = m_pSourceVert
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]

VertLoop:
        LDR $6, 0($12)                # partial load m_pSouceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $7, 8($12)                # load m_pSourceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        PCPYLD $6, $7, $6             # $6 = (0, z, y, x)
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        ADD $10, $10, 16              # m_pkPackedVert += 16
        BNE $5, $10, VertLoop         # $5 == &m_pkPackedVert[uiVerts] ?
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVert

.global PackVertNorm
.ent PackVertNorm
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertNorm:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LHU $3, 0($1)                 # $3 = uiIndex
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        LW $9, 8($4)                  # $9 = m_pSourceNorm
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $8, 0($4)                  # $8 = m_pSourceVert
        ADD $13, $9, $2               # $13 = &m_pSourceNorm[uiIndex]
        LW $11, 28($4)                # $11 = m_pkPackedNorm
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]

    VertNormLoop:
        LDR $6, 0($12)                # partial load m_pSouceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $4, 8($12)                # load m_pSourceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LWC1 $f4, 0($13)              # load m_pSourceNorm[uiIndex].x
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        LWC1 $f5, 4($13)              # load m_pSourceNorm[uiIndex].y
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        LWC1 $f6, 8($13)              # load m_pSourceNorm[uiIndex].z
        ADD $13, $9, $3               # $13 = &m_pSourceNorm[uiNextIndex]
        PCPYLD $6, $4, $6             # $6 = (0, z, y, x)
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SWC1 $f4, 0($11)              # store m_pkPackedNorm.x
        SWC1 $f5, 4($11)              # store m_pkPackedNorm.y
        SWC1 $f6, 8($11)              # store m_pkPackedNorm.z
        ADD $11, $11, 12              # m_pkPackedNorm += 12
        BNE $5, $10, VertNormLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertNorm

.global PackVertColor
.ent PackVertColor
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertColor:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LW $8, 0($4)                  # $8 = m_pSourceVert
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $15, 12($4)                # $15 = m_pSourceColor
        SLL $14, $14, 1               # $14 = 16 * uiIndex
        LW $24, 32($4)                # $24 = m_pkPackedColor
        ADD $25, $15, $14             # $25 = &m_pSourceColor[uiIndex]
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]

    VertColorLoop:
        LQ $7, 0($25)                 # $7 = m_pSourceColor[uiIndex]
        LDR $6, 0($12)                # partial load m_pSourceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $4, 8($12)               # load m_pSourceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        SQ $7, 0($24)                 # store m_pkPackedColor
        ADD $24, $24, 16              # m_pkPackedColor += 16
        PCPYLD $6, $4, $6             # $6 = (0, z, y, x)
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw         
        SLL $14, $14, 1               # $14 = 16 * uiNextIndex
        ADD $10, $10, 16              # m_pkPackedVert += 16        
        ADD $25, $15, $14             # $25 = &m_pSourceColor[uiNextIndex]
        BNE $5, $10, VertColorLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertColor

.global PackVertColorNorm
.ent PackVertColorNorm
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertColorNorm:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        LW $9, 8($4)                  # $9 = m_pSourceNorm
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LW $8, 0($4)                  # $8 = m_pSourceVert
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        LW $11, 28($4)                # $11 = m_pkPackedNorm
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $15, 12($4)                # $15 = m_pSourceColor
        SLL $14, $14, 1               # $14 = 16 * uiIndex
        LW $24, 32($4)                # $24 = m_pkPackedColor
        ADD $25, $15, $14             # $25 = &m_pSourceColor[uiIndex]
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]
        ADD $13, $9, $2               # $13 = &m_pSourceNorm[uiIndex]

    VertColorNormLoop:
        LQ $7, 0($25)                 # $7 = m_pSourceColor[uiIndex]
        LDR $6, 0($12)                # partial load m_pSouceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSouceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $4, 8($12)                # load m_pSouceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LWC1 $f4, 0($13)              # load m_pSourceNorm[uiIndex].x
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        LWC1 $f5, 4($13)              # load m_pSourceNorm[uiIndex].y
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        LWC1 $f6, 8($13)              # load m_pSourceNorm[uiIndex].z
        ADD $24, $24, 16              # m_pkPackedColor += 16
        SQ $7, -16($24)               # store m_pkPackedColor
        PCPYLD $6, $4, $6             # $6 = (0, z, y, x)
        SQ $6, 0($10)                 # # store m_pkPackedVert.xyzw
        SLL $14, $14, 1               # $14 = 16 * uiNextIndex
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SWC1 $f4, 0($11)              # store m_pkPackedNorm.x
        ADD $25, $15, $14             # $25 = &m_pSourceColor[uiNextIndex]
        SWC1 $f5, 4($11)              # store m_pkPackedNorm.y
        ADD $13, $9, $3               # $13 = &m_pSourceNorm[uiNextIndex]
        SWC1 $f6, 8($11)              # store m_pkPackedNorm.z
        ADD $11, $11, 12              # m_pkPackedNorm += 12
        BNE $5, $10, VertColorNormLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertColorNorm

.global PackVertTex
.ent PackVertTex
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertTex:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        LW $8, 0($4)                  # $8 = m_pSourceVert
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $15, 4($4)                 # $15 = m_pSourceTex
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]
        LW $24, 24($4)                # $24 = m_pkPackedTex
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiIndex]

    VertTexLoop:
        LDR $6, 0($12)                # partial load m_pSourceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $9, 8($12)                # load m_pSourceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LD $7, 0($25)                 # load m_pSourceTex[uiIndex].xy
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        PCPYLD $6, $9, $6             # $6 = (0, z, y, x)
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiNextIndex]
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SD $7, 0($24)                 # store m_pkPackedTex.xy
        ADD $24, $24, 8               # m_pkPackedTex += 8
        BNE $5, $10, VertTexLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertTex

.global PackVertTexNorm
.ent PackVertTexNorm
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertTexNorm:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        LW $9, 8($4)                  # $9 = m_pSourceNorm
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LW $8, 0($4)                  # $8 = m_pSourceVert
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        LW $11, 28($4)                # $11 = m_pkPackedNorm
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $15, 4($4)                 # $15 = m_pSourceTex
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]
        LW $24, 24($4)                # $24 = m_pkPackedTex
        ADD $13, $9, $2               # $13 = &m_pSourceNorm[uiIndex]
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiIndex]

    VertTexNormLoop:
        LDR $6, 0($12)                # partial load m_pSouceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSouceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $4, 8($12)                # load m_pSouceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LWC1 $f4, 0($13)              # load m_pSourceNorm[uiIndex].x
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        LWC1 $f5, 4($13)              # load m_pSourceNorm[uiIndex].y
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        LWC1 $f6, 8($13)              # load m_pSourceNorm[uiIndex].z
        ADD $13, $9, $3               # $13 = &m_pSourceNorm[uiNextIndex]
        LD $7, 0($25)                 # load m_pSourceTex[uiIndex].xy
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiNextIndex]
        PCPYLD $6, $4, $6             # $6 = (0, z, y, x)
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SWC1 $f4, 0($11)              # store m_pkPackedNorm.x
        SWC1 $f5, 4($11)              # store m_pkPackedNorm.y
        SWC1 $f6, 8($11)              # store m_pkPackedNorm.z
        ADD $11, $11, 12              # m_pkPackedNorm += 12
        SD $7, 0($24)                 # store m_pkPackedTex.xy
        ADD $24, $24, 8               # m_pkPackedTex += 8
        BNE $5, $10, VertTexNormLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertTexNorm

.global PackVertTexColor
.ent PackVertTexColor
.frame $sp, 0, $31
.mask 0, 0
.fmask 0, 0
PackVertTexColor:
        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LW $15, 4($4)                 # $15 = m_pSourceTex
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LW $8, 0($4)                  # $8 = m_pSourceVert
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiIndex]
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $11, 12($4)                # $11 = m_pSourceColor
        SLL $14, $14, 1               # $14 = 16 * uiIndex
        LW $9, 32($4)                 # $9 = m_pkPackedColor
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]
        LW $24, 24($4)                # $24 = m_pkPackedTex
        ADD $13, $11, $14             # $13 = &m_pSourceColor[uiIndex]

    VertTexColorLoop:
        LQ $2, 0($13)                 # $2 = m_pSourceColor[uiIndex]
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LDR $6, 0($12)                # partial load m_pSourceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $6, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LWU $4, 8($12)                # load m_pSourceVert[uiIndex].z
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        ADD $9, $9, 16                # m_pkPackedColor += 16
        LD $7, 0($25)                 # load m_pSourceTex[uiIndex].xy
        SQ $2, -16($9)                # store m_pkPackedColor
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiNextIndex]
        PCPYLD $6, $4, $6             # $6 = (0, z, y, x)
        SQ $6, 0($10)                 # store m_pkPackedVert.xyzw  
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SLL $14, $14, 1               # $14 = 16 * uiNextIndex
        ADD $13, $11, $14             # $13 = &m_pSourceColor[uiNextIndex]
        SD $7, 0($24)                 # store m_pkPackedTex.xy
        ADD $24, $24, 8               # m_pkPackedTex += 8
        BNE $5, $10, VertTexColorLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        J $31
        NOP
.end PackVertTexColor

.global PackVertTexColorNorm
.ent PackVertTexColorNorm
.frame $sp, 64, $31
.mask 0xf0000, 0
.fmask 0, 0
PackVertTexColorNorm:
        ADDIU $sp, $sp, -64           # create stack space for saved regs
        SD $16, 48($sp)               # save regs
        SD $17, 32($sp)
        SD $18, 16($sp)
        SD $19,  0($sp)

        LW $1, 16($4)                 # $1 = m_pusTriList
        SLL $5, $5, 4                 # $5 = 16 * uiVerts
        LW $10, 20($4)                # $10 = m_pkPackedVert
        LHU $3, 0($1)                 # $3 = uiIndex
        LW $9, 8($4)                  # $9 = m_pSourceNorm
        ADD $5, $5, $10               # $5 = &m_pkPackedVert[uiVerts]
        LW $15, 4($4)                 # $15 = m_pSourceTex
        SLL $2, $3, 2                 # $2 = 4 * uiIndex
        LW $11, 28($4)                # $11 = m_pkPackedNorm
        SLL $14, $2, 1                # $14 = 8 * uiIndex
        LW $8, 0($4)                  # $8 = m_pSourceVert
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiIndex]
        LHU $3, 2($1)                 # $3 = uiNextIndex
        ADD $2, $14, $2               # $2 = 12 * uiIndex
        LW $17, 12($4)                # $17 = m_pSourceColor
        SLL $14, $14, 1               # $14 = 16 * uiIndex
        LW $16, 32($4)                # $16 = m_pkPackedColor
        ADD $12, $8, $2               # $12 = &m_pSourceVert[uiIndex]
        LW $24, 24($4)                # $24 = m_pkPackedTex
        ADD $18, $17, $14             # $18 = &m_pSourceColor[uiIndex]
        ADD $13, $9, $2               # $13 = &m_pSourceNorm[uiIndex]

    VertTexColorNormLoop:
        LQ $6, 0($18)                 # $6 = m_pSourceColor[uiIndex]
        LDR $4, 0($12)                # partial load m_pSourceVert[uiIndex].xy
        ADD $1, $1, 2                 # m_pusTriList += 2
        LDL $4, 7($12)                # partial load m_pSourceVert[uiIndex].xy
        SLL $3, $3, 2                 # $3 = 4 * uiNextIndex
        LWU $19, 8($12)               # load m_pSourceVert[uiIndex].z
        SLL $14, $3, 1                # $14 = 8 * uiNextIndex
        LWC1 $f4, 0($13)              # load m_pSourceNorm[uiIndex].x
        ADD $3, $14, $3               # $3 = 12 * uiNextIndex
        LWC1 $f5, 4($13)              # load m_pSourceNorm[uiIndex].y
        ADD $12, $8, $3               # $12 = &m_pSourceVert[uiNextIndex]
        LWC1 $f6, 8($13)              # load m_pSourceNorm[uiIndex].z
        ADD $16, $16, 16              # m_pkPackedColor += 16
        LD $7, 0($25)                 # load m_pSourceTex[uiIndex].xy
        SQ $6, -16($16)               # store m_pkPackedColor
        ADD $25, $15, $14             # $25 = &m_pSourceTex[uiNextIndex]        
        ADD $13, $9, $3               # $13 = &m_pSourceNorm[uiNextIndex]
        PCPYLD $4, $19, $4            # $4 = (0, z, y, x)
        SQ $4, 0($10)                 # store m_pkPackedVert.xyzw
        ADD $10, $10, 16              # m_pkPackedVert += 16
        SWC1 $f4, 0($11)              # store m_pkPackedNorm.x
        SLL $14, $14, 1               # $14 = 16 * uiNextIndex
        SWC1 $f5, 4($11)              # store m_pkPackedNorm.y
        ADD $18, $17, $14             # $18 = &m_pSourceColor[uiNextIndex]
        SWC1 $f6, 8($11)              # store m_pkPackedNorm.z
        ADD $11, $11, 12              # m_pkPackedNorm += 12
        SD $7, 0($24)                 # store m_pkPackedTex.xy
        ADD $24, $24, 8               # m_pkPackedTex += 8
        BNE $5, $10, VertTexColorNormLoop
        LHU $3, 2($1)                 # $3 = uiNextIndex

        LD $16, 48($sp)           # restore regs
        LD $17, 32($sp)
        LD $18, 16($sp)
        LD $19,  0($sp)

        J $31
        ADDIU $sp, $sp, 64        # restore stack pointer
.end PackVertTexColorNorm
