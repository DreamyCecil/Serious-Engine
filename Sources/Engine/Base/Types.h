/* Copyright (c) 2002-2012 Croteam Ltd. 
   Copyright (c) 2023 Dreamy Cecil
This program is free software; you can redistribute it and/or modify
it under the terms of version 2 of the GNU General Public License as published by
the Free Software Foundation


This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program; if not, write to the Free Software Foundation, Inc.,
51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA. */

#ifndef SE_INCL_TYPES_H
#define SE_INCL_TYPES_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Base.h>

#include <cstdint>
#include <type_traits>

// Unsigned integers
typedef unsigned char  UBYTE;
typedef unsigned short UWORD;
typedef unsigned int   UINT;

// Signed integers
typedef signed char	 SBYTE;
typedef signed short SWORD;
typedef signed int   SINT;

typedef int BOOL; // This is for TRUE/FALSE

typedef uint64_t UQUAD;
typedef  int64_t SQUAD;

// [Cecil] Platform-specific types
#include <Engine/OS/PlatformTypes.h>

constexpr SLONG MAX_SLONG = 0x7FFFFFFFL;
constexpr SWORD MAX_SWORD = 0x7FFF;
constexpr SBYTE MAX_SBYTE = 0x7F;

constexpr SLONG MIN_SLONG = SLONG(0x80000000L);
constexpr SWORD MIN_SWORD = SWORD(0x8000);
constexpr SBYTE MIN_SBYTE = SBYTE(0x80);

constexpr ULONG MIN_ULONG = 0x00000000UL;
constexpr UWORD MIN_UWORD = 0x0000;
constexpr UBYTE MIN_UBYTE = 0x00;

constexpr ULONG MAX_ULONG = 0xFFFFFFFFUL;
constexpr UWORD MAX_UWORD = 0xFFFF;
constexpr UBYTE MAX_UBYTE = 0xFF;

#define FALSE 0
#define TRUE  1

#define NONE 0
#define NOTHING ((void) 0)
#define FOREVER for(;;)

#define DECLARE_NOCOPYING(classname)        \
  classname(const classname &c);            \
  classname &operator=(const classname &c); 
#define IMPLEMENT_NOCOPYING(classname)      \
  classname::classname(const classname &c) { ASSERT(FALSE); };            \
  classname &classname::operator=(const classname &c){ ASSERT(FALSE); return *this; }; 

// you need <stddef.h> for this!
#define structptr(structure, member, ptr) \
( (struct structure *) ( ((UBYTE *)(ptr)) - \
 offsetof(struct structure, member)) )

// standard types

// simple types
typedef SLONG   PIX;    // pixel coordinates
typedef SLONG   TEX;    // texel coordinates
typedef SLONG   MEX;    // texels in mip-level 0
typedef float   FLOAT;
typedef double  DOUBLE;
typedef float   ANGLE;
typedef FLOAT   RANGE;
typedef ULONG   COLOR;  // color is always in 32 bit true-color format

// [Cecil] Select timer precision
#if SE1_DOUBLE_TIMER
  typedef double TIME;
#else
  typedef float TIME;
#endif

// [Cecil] In-game tick value
typedef SQUAD TICK;

// [Cecil] Helper type for distinguishing between regular doubles and time in seconds
typedef double SECOND;

// macros for windows/croteam true color conversion
#define CLRF_CLR(clr) ( ((clr & 0xff000000) >> 24) | \
                        ((clr & 0x00ff0000) >>  8) | \
                        ((clr & 0x0000ff00) <<  8))
#define CLR_CLRF(clrref) ( ((clrref & 0x000000ff) << 24) | \
                           ((clrref & 0x0000ff00) <<  8) | \
                           ((clrref & 0x00ff0000) >>  8))

// standard angles
constexpr FLOAT ANGLE_0   =   0.0f;
constexpr FLOAT ANGLE_90  =  90.0f;
constexpr FLOAT ANGLE_180 = 180.0f;
constexpr FLOAT ANGLE_270 = 270.0f;
constexpr FLOAT ANGLE_360 = 360.0f;

// z-buffer depth constants
constexpr FLOAT ZBUF_FRONT = 0.0f;
constexpr FLOAT ZBUF_BACK  = 1.0f;

// alpha factor constants
constexpr UBYTE CT_OPAQUE      = MAX_UBYTE;
constexpr UBYTE CT_TRANSPARENT = MIN_UBYTE;

// line types (masks)
constexpr ULONG _FULL_     = 0xFFFFFFFFUL;
constexpr ULONG _SYMMET16_ = 0xFF88FF88UL;
constexpr ULONG _SYMMET32_ = 0xFFFF0180UL;
constexpr ULONG _POINT_    = 0xAAAAAAAAUL;

constexpr ULONG _DOT2_     = 0xCCCCCCCCUL;
constexpr ULONG _DOT4_     = 0xF0F0F0F0UL;
constexpr ULONG _DOT8_     = 0xFF00FF00UL;
constexpr ULONG _DOT16_    = 0xFFFF0000UL;

constexpr ULONG _TY31_     = 0xEEEEEEEEUL;
constexpr ULONG _TY62_     = 0xFCFCFCFCUL;
constexpr ULONG _TY124_    = 0xFFF0FFF0UL;
constexpr ULONG _TY13_     = 0x88888888UL;
constexpr ULONG _TY26_     = 0xC0C0C0C0UL;
constexpr ULONG _TY412_    = 0xF000F000UL;

// some mexels constants
#define MAX_MEX_LOG2 10
#define MIN_MEX_LOG2  0
#define MAX_MEX     (1L<<MAX_MEX_LOG2)
#define MIN_MEX     (1L<<MIN_MEX_LOG2)

// macro for converting mexels to meters
#define METERS_MEX(mex)    ((FLOAT)(((FLOAT)mex)/MAX_MEX))
#define MEX_METERS(meters) ((MEX)(meters*MAX_MEX))

#define ARRAYCOUNT(array) (sizeof(array)/sizeof((array)[0]))

// sound volume constants
constexpr FLOAT SL_VOLUME_MIN = 0.0f;
constexpr FLOAT SL_VOLUME_MAX = 4.0f;

constexpr DOUBLE FLOATtoDOUBLE(FLOAT f) { return static_cast<DOUBLE>(f); }
constexpr FLOAT DOUBLEtoFLOAT(DOUBLE d) { return static_cast<FLOAT>(d); }

consteval FLOAT UpperLimit(FLOAT x) { return +3E38f; }
consteval FLOAT LowerLimit(FLOAT x) { return -3E38f; }
consteval DOUBLE UpperLimit(DOUBLE x) { return +1E308; }
consteval DOUBLE LowerLimit(DOUBLE x) { return -1E308; }
consteval SLONG UpperLimit(SLONG x) { return MAX_SLONG; }
consteval SLONG LowerLimit(SLONG x) { return MIN_SLONG; }
consteval SWORD UpperLimit(SWORD x) { return MAX_SWORD; }
consteval SWORD LowerLimit(SWORD x) { return MIN_SWORD; }

// [Cecil] Absolute "normal" threshold value per scalar type, below which point it may as well be considered zero
// Must be used like this:
//   length < ZeroThreshold<Type>(); // Check for zero (only below it, i.e. always <)
//   length >= ZeroThreshold<Type>(); // Check for non-zero (equal or above it, especially integers, i.e. always >=)
template<class Type>
consteval Type ZeroThreshold(void) {
  if constexpr (std::is_same_v<Type, DOUBLE>) {
    return 1e-8; // Double-precision floats smaller than 0.00000001 are considered zero
  } else if constexpr (std::is_same_v<Type, FLOAT>) {
    return 1e-4f; // Single-precision floats smaller than 0.0001 are considered zero
  } else {
    return Type{1}; // Integral values smaller than 1 are considered zero (duh)
  }
};

// class predeclarations
class CAnimData;
class CAnimObject;
class CAnimSet;
class CAnyProjection3D;
class CBrush3D;
class CBrushArchive;
class CBrushEdge;
class CBrushEdge;
class CBrushMip;
class CBrushMip;
class CBrushPlane;
class CBrushPolygon;
class CBrushPolygonEdge;
class CBrushSector;
class CBrushShadowLayer;
class CBrushShadowMap;
class CBrushTexture;
class CBrushTexture;
class CBrushVertex;
class CBrushVertex;
class CTerrain;
class CTerrainTile;
class CTerrainLayer;
class CTerrainArchive;
class CCastRay;
class CClipMove;
class CClipTest;
class CCollisionInfo;
class CCompressor;
class CConsole;
class CContentType;
class CDisplayMode;
class CDLLEntityClass;
class CDrawPort;
class CEntity;
class CEntityPointer;
class CEntityPropertyEnumType;
class CEntityClass;
class CFieldSettings;
class CFontData;
class CFontCharData;
class CGfxLibrary;
class CImageInfo;
class CIsometricProjection3D;
class CLastPositions;
class CLayerMaker;
class CLayerMixer;
class CLightSource;
class CListHead;
class CListNode;
class CLiveEntity;
class CMesh;
class CMessageDispatcher;
class CModelInstance;
class CModelObject;
class CModelData;
class CMovableBrushEntity;
class CMovableEntity;
class CMovableModelEntity;
class CNetworkMessage;
class CNetworkNode;
class CNetworkStream;
class CNetworkStreamBlock;
class CPlacement3D;
class CPlanarGradients;
class CProjection3D;
class CPlayerAction;
class CPlayerBuffer;
class CPlayerCharacter;
class CPlayerEntity;
class CPlayerSource;
class CPlayerTarget;
class CRationalEntity;
class CParallelProjection3D;
class CPerspectiveProjection3D;
class CRaster;
class CRelationDst;
class CRelationLnk;
class CRelationSrc;
class CRenderer;
class CRenderer;
class CSCapeLibrary;
class CSCapeTimerHandler;
class CScreenEdge;
class CScreenEdge;
class CScreenPolygon;
class CScreenPolygon;
class CSerial;
class CServer;
class CSessionState;
class CShadingInfo;
class CShadowMap;
class CSimpleProjection3D;
class CSimpleProjection3D_DOUBLE;
class CShadowMapMaker;
class CShell;
class CShellSymbol;
class CSkeleton;
class CStaticLightSource;
class CSoundData;
class CSoundLibrary;
class CSoundObject;
class CSoundListener;
class CSoundParameters;
class CSoundParameters3D;
class CSurfaceType;
class CTCriticalSection;
class CTextureData;
class CTextureObject;
class CTFileStream;
class CTMemoryStream;
class CTSingleLock;
class CTStream;
class CTString;
class CTimer;
class CTimerHandler;
class CTimerValue;
class CObject3D;
class CObjectSector;
class CObjectPolygon;
class CObjectVertex;
class CObjectPlane;
class CObjectMaterial;
class CViewPort;
class CWorkingVertex;
class CWorkingPlane;
class CWorkingEdge;
class CWorld;

// template class predeclarations
template<class Type, int iOffset> class CListIter;
template<class Type> class CDynamicArray;
template<class Type> class CDynamicStackArray;
template<class Type> class CDynamicArrayIterator;
template<class Type> class CStaticArray;
template<class Type> class CStaticStackArray;
template<class Type> class CStaticArrayIterator;
template<class Type> class CLinearAllocator;
template<class Type> class CDynamicContainer;
template<class Type> class Matrix3D;
template<class Type, int iDimensions> class AABBox;
template<class Type, int iDimensions> class Vector;
template<class Type, int iDimensions> class Plane;
template<class Type> class OBBox;
template<class Type> class Quaternion;

class BSPVertex;
class BSPVertexContainer;
class BSPEdge;
class BSPNode;
class BSPPolygon;
class BSPTree;
class BSPCutter;

// vectors
typedef Vector<PIX, 2>          PIX2D;
typedef Vector<MEX, 2>          MEX2D;
typedef Vector<PIX, 3>          PIX3D;
typedef Vector<ANGLE, 3>        ANGLE3D;
typedef Vector<FLOAT, 2>        FLOAT2D;
typedef Vector<FLOAT, 3>        FLOAT3D;
typedef Vector<DOUBLE, 2>       DOUBLE2D;
typedef Vector<DOUBLE, 3>       DOUBLE3D;

// planes
typedef Plane<FLOAT, 3>         FLOATplane3D;
typedef Plane<DOUBLE, 3>        DOUBLEplane3D;

// axis-aligned bounding boxes
typedef AABBox<MEX, 2>          MEXaabbox2D;
typedef AABBox<PIX, 2>          PIXaabbox2D;
typedef AABBox<FLOAT, 2>        FLOATaabbox2D;
typedef AABBox<FLOAT, 3>        FLOATaabbox3D;
typedef AABBox<DOUBLE, 2>       DOUBLEaabbox2D;
typedef AABBox<DOUBLE, 3>       DOUBLEaabbox3D;

// oriented bounding boxes
typedef OBBox<FLOAT>            FLOATobbox3D;
typedef OBBox<DOUBLE>           DOUBLEobbox3D;

// matrices
typedef Matrix3D<FLOAT>  FLOATmatrix3D;
typedef Matrix3D<DOUBLE> DOUBLEmatrix3D;
typedef FLOAT Matrix12[12];

// quaternions
typedef Quaternion<FLOAT>       FLOATquat3D;
typedef Quaternion<DOUBLE>      DOUBLEquat3D;

// BSP types
typedef BSPVertex          DOUBLEbspvertex3D;
typedef BSPVertexContainer DOUBLEbspvertexcontainer3D;
typedef BSPEdge            DOUBLEbspedge3D;
typedef BSPNode            DOUBLEbspnode3D;
typedef BSPPolygon         DOUBLEbsppolygon3D;
typedef BSPTree            DOUBLEbsptree3D;
typedef BSPCutter          DOUBLEbspcutter3D;

// general clearing functions
template<class cType>
inline void Clear(cType &t) { t.Clear(); };

// [Cecil] Clear pointer of any type
template<class cType>
inline void Clear(cType *pt) {};

// specific clearing functions for built-in types
inline void Clear(signed long int sli) {};
inline void Clear(unsigned long int uli) {};
inline void Clear(int i) {};
inline void Clear(float i) {};
inline void Clear(double i) {};
inline void Clear(void *pv) {};

#endif  /* include-once check. */

