/*********************************************************************NVMH4****
Path:  SDK\DEMOS\Direct3D8\src\cg_Glow
File:  Constants.h

Copyright NVIDIA Corporation 2002
TO THE MAXIMUM EXTENT PERMITTED BY APPLICABLE LAW, THIS SOFTWARE IS PROVIDED
*AS IS* AND NVIDIA AND ITS SUPPLIERS DISCLAIM ALL WARRANTIES, EITHER EXPRESS
OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS FOR A PARTICULAR PURPOSE.  IN NO EVENT SHALL NVIDIA OR ITS SUPPLIERS
BE LIABLE FOR ANY SPECIAL, INCIDENTAL, INDIRECT, OR CONSEQUENTIAL DAMAGES
WHATSOEVER (INCLUDING, WITHOUT LIMITATION, DAMAGES FOR LOSS OF BUSINESS PROFITS,
BUSINESS INTERRUPTION, LOSS OF BUSINESS INFORMATION, OR ANY OTHER PECUNIARY LOSS)
ARISING OUT OF THE USE OF OR INABILITY TO USE THIS SOFTWARE, EVEN IF NVIDIA HAS
BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.



Comments:





******************************************************************************/


#define CV_WORLDVIEWPROJ_0   0
#define CG_WORLDVIEWPROJ_0   C0

#define CV_WORLDVIEWPROJ_1   1
#define CG_WORLDVIEWPROJ_1   C1

#define CV_WORLDVIEWPROJ_2   2
#define CG_WORLDVIEWPROJ_2   C2

#define CV_WORLDVIEWPROJ_3   3
#define CG_WORLDVIEWPROJ_3   C3

#define	CV_CONSTS_1			 5
#define	CG_CONSTS_1			 C5


// Previous versions used several sets of 
//  texture coordinate offsets in the constant
//  memory.  This approach used a lot of constants and did not
//  lend itself to having many different procedural effects running 
//  side by side.
// Now there is only one set of offsets ( one 4-vector for each texture
///  coordinate) and these values must be updated by the C++ code each
//   time different texture coord offsets are needed.


#define CV_T0_OFFSET	10
#define CG_T0_OFFSET	C10

#define CV_T1_OFFSET	11
#define CG_T1_OFFSET	C11

#define CV_T2_OFFSET	12
#define CG_T2_OFFSET	C12

#define CV_T3_OFFSET	13
#define CG_T3_OFFSET	C13


		// required by TextureDisplay
#define CV_PTS_BASE		21
#define CG_PTS_BASE		C21
// requires more		22
//						23
//						24

/////////////////////////////////////////////
// Pixel constants

#define		PCN_MULTFACTOR_0	0
#define		MF0					C0

#define		PCN_MULTFACTOR_1	1
#define		MF1					C1

#define		PCN_MULTFACTOR_2	2
#define		MF2					C2

#define		PCN_MULTFACTOR_3	3
#define		MF3					C3
