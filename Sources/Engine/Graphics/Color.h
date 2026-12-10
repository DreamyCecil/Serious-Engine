/* Copyright (c) 2002-2012 Croteam Ltd. 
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

#ifndef SE_INCL_COLOR_H
#define SE_INCL_COLOR_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Math/Functions.h>

// color definition constants (in CroTeam RGBA format)
constexpr COLOR C_BLACK     = 0x00000000UL;
constexpr COLOR C_vdGRAY    = 0x1F1F1F00UL;
constexpr COLOR C_dGRAY     = 0x3F3F3F00UL;
constexpr COLOR C_mdGRAY    = 0x5F5F5F00UL;
constexpr COLOR C_GRAY      = 0x7F7F7F00UL;
constexpr COLOR C_mlGRAY    = 0x9F9F9F00UL;
constexpr COLOR C_lGRAY     = 0xBFBFBF00UL;
constexpr COLOR C_vlGRAY    = 0xDFDFDF00UL;
constexpr COLOR C_WHITE     = 0xFFFFFF00UL;

constexpr COLOR C_vdRED     = 0x3F000000UL;
constexpr COLOR C_dRED      = 0x7F000000UL;
constexpr COLOR C_mdRED     = 0xBF000000UL;
constexpr COLOR C_RED       = 0xFF000000UL;
constexpr COLOR C_mlRED     = 0xFF3F3F00UL;
constexpr COLOR C_lRED      = 0xFF7F7F00UL;
constexpr COLOR C_vlRED     = 0xFFBFBF00UL;

constexpr COLOR C_vdGREEN   = 0x003F0000UL;
constexpr COLOR C_dGREEN    = 0x007F0000UL;
constexpr COLOR C_mdGREEN   = 0x00BF0000UL;
constexpr COLOR C_GREEN     = 0x00FF0000UL;
constexpr COLOR C_mlGREEN   = 0x3FFF3F00UL;
constexpr COLOR C_lGREEN    = 0x7FFF7F00UL;
constexpr COLOR C_vlGREEN   = 0xBFFFBF00UL;

constexpr COLOR C_vdBLUE    = 0x00003F00UL;
constexpr COLOR C_dBLUE     = 0x00007F00UL;
constexpr COLOR C_mdBLUE    = 0x0000BF00UL;
constexpr COLOR C_BLUE      = 0x0000FF00UL;
constexpr COLOR C_mlBLUE    = 0x3F3FFF00UL;
constexpr COLOR C_lBLUE     = 0x7F7FFF00UL;
constexpr COLOR C_vlBLUE    = 0xBFBFFF00UL;

constexpr COLOR C_vdCYAN    = 0x003F3F00UL;
constexpr COLOR C_dCYAN     = 0x007F7F00UL;
constexpr COLOR C_mdCYAN    = 0x00BFBF00UL;
constexpr COLOR C_CYAN      = 0x00FFFF00UL;
constexpr COLOR C_mlCYAN    = 0x3FFFFF00UL;
constexpr COLOR C_lCYAN     = 0x7FFFFF00UL;
constexpr COLOR C_vlCYAN    = 0xBFFFFF00UL;

constexpr COLOR C_vdMAGENTA = 0x3F003F00UL;
constexpr COLOR C_dMAGENTA  = 0x7F007F00UL;
constexpr COLOR C_mdMAGENTA = 0xBF00BF00UL;
constexpr COLOR C_MAGENTA   = 0xFF00FF00UL;
constexpr COLOR C_mlMAGENTA = 0xFF3FFF00UL;
constexpr COLOR C_lMAGENTA  = 0xFF7FFF00UL;
constexpr COLOR C_vlMAGENTA = 0xFFBFFF00UL;

constexpr COLOR C_vdYELLOW  = 0x3F3F0000UL;
constexpr COLOR C_dYELLOW   = 0x7F7F0000UL;
constexpr COLOR C_mdYELLOW  = 0xBFBF0000UL;
constexpr COLOR C_YELLOW    = 0xFFFF0000UL;
constexpr COLOR C_mlYELLOW  = 0xFFFF3F00UL;
constexpr COLOR C_lYELLOW   = 0xFFFF7F00UL;
constexpr COLOR C_vlYELLOW  = 0xFFFFBF00UL;

constexpr COLOR C_vdORANGE  = 0x5F1F0000UL;
constexpr COLOR C_dORANGE   = 0x7F3F0000UL;
constexpr COLOR C_mdORANGE  = 0x9F5F0000UL;
constexpr COLOR C_ORANGE    = 0xFF7F3F00UL;
constexpr COLOR C_mlORANGE  = 0xFF9F5F00UL;
constexpr COLOR C_lORANGE   = 0xFFBF7F00UL;
constexpr COLOR C_vlORANGE  = 0xFFFF9F00UL;

constexpr COLOR C_vdBROWN   = 0x3F1F0000UL;
constexpr COLOR C_dBROWN    = 0x5F3F0F00UL;
constexpr COLOR C_mdBROWN   = 0x7F5F1F00UL;
constexpr COLOR C_BROWN     = 0x8C271700UL;
constexpr COLOR C_mlBROWN   = 0xBF3F0F00UL;
constexpr COLOR C_lBROWN    = 0xBF7F1F00UL;
constexpr COLOR C_vlBROWN   = 0xBFBF3F00UL;

constexpr COLOR C_vdPINK    = 0x9A545400UL;
constexpr COLOR C_dPINK     = 0xAA646400UL;
constexpr COLOR C_mdPINK    = 0xBA747400UL;
constexpr COLOR C_PINK      = 0xC8787800UL;
constexpr COLOR C_mlPINK    = 0xD67C7C00UL;
constexpr COLOR C_lPINK     = 0xE68C8C00UL;
constexpr COLOR C_vlPINK    = 0xF68C8C00UL;

// CT RGBA masks and shifts
constexpr COLOR CT_RMASK  = 0xFF000000UL;
constexpr COLOR CT_GMASK  = 0x00FF0000UL;
constexpr COLOR CT_BMASK  = 0x0000FF00UL;
constexpr COLOR CT_AMASK  = 0x000000FFUL;
constexpr COLOR CT_RSHIFT = 24;
constexpr COLOR CT_GSHIFT = 16;
constexpr COLOR CT_BSHIFT =  8;
constexpr COLOR CT_ASHIFT =  0;

// reversed (OpenGL) RGBA masks and shifts
constexpr COLOR CT_rRMASK  = 0x000000FFUL;
constexpr COLOR CT_rGMASK  = 0x0000FF00UL;
constexpr COLOR CT_rBMASK  = 0x00FF0000UL;
constexpr COLOR CT_rAMASK  = 0xFF000000UL;
constexpr COLOR CT_rRSHIFT =  0;
constexpr COLOR CT_rGSHIFT =  8;
constexpr COLOR CT_rBSHIFT = 16;
constexpr COLOR CT_rASHIFT = 24;

// global factors for saturation and stuff
extern SLONG _slTexSaturation;
extern SLONG _slTexHueShift;
extern SLONG _slShdSaturation; 
extern SLONG _slShdHueShift;


// COLOR FORMAT CONVERSION ROUTINES

// convert separate R,G and B color components to CroTeam COLOR format (ULONG type)
constexpr COLOR RGBToColor(const UBYTE ubR, const UBYTE ubG, const UBYTE ubB) {
  return ((ULONG)ubR << CT_RSHIFT) | ((ULONG)ubG << CT_GSHIFT) | ((ULONG)ubB << CT_BSHIFT);
};

// convert CroTeam COLOR format to separate R,G and B color components
constexpr void ColorToRGB(const COLOR col, UBYTE &ubR, UBYTE &ubG, UBYTE &ubB) {
  ubR = UBYTE((col & CT_RMASK) >> CT_RSHIFT);
  ubG = UBYTE((col & CT_GMASK) >> CT_GSHIFT);
  ubB = UBYTE((col & CT_BMASK) >> CT_BSHIFT);
};

// combine CroTeam COLOR format from separate R,G and B color components
constexpr COLOR RGBAToColor(const UBYTE ubR, const UBYTE ubG, const UBYTE ubB, const UBYTE ubA) {
  return ((ULONG)ubR << CT_RSHIFT) | ((ULONG)ubG << CT_GSHIFT)
       | ((ULONG)ubB << CT_BSHIFT) | ((ULONG)ubA << CT_ASHIFT);
};

// separate CroTeam COLOR format to R,G and B color components
constexpr void ColorToRGBA(const COLOR col, UBYTE &ubR, UBYTE &ubG, UBYTE &ubB, UBYTE &ubA) {
  ubR = UBYTE((col & CT_RMASK) >> CT_RSHIFT);
  ubG = UBYTE((col & CT_GMASK) >> CT_GSHIFT);
  ubB = UBYTE((col & CT_BMASK) >> CT_BSHIFT);
  ubA = UBYTE((col & CT_AMASK) >> CT_ASHIFT);
};

// convert HSV components to CroTeam COLOR format
ENGINE_API extern COLOR HSVToColor( UBYTE const ubH, UBYTE const ubS, UBYTE const ubV);
// convert CroTeam COLOR format to HSV components
ENGINE_API extern void  ColorToHSV( COLOR const colSrc, UBYTE &ubH, UBYTE &ubS, UBYTE &ubV);

// convert HSVA components to CroTeam COLOR format
__forceinline COLOR HSVAToColor( UBYTE const ubH, UBYTE const ubS, UBYTE const ubV, UBYTE const ubA) {
  return HSVToColor( ubH,ubS,ubV) | ((ULONG)ubA<<CT_ASHIFT);
}

// convert CroTeam COLOR format to HSVA components
__forceinline void ColorToHSVA( COLOR const colSrc, UBYTE &ubH, UBYTE &ubS, UBYTE &ubV, UBYTE &ubA) {
  ColorToHSV( colSrc, ubH,ubS,ubV);
  ubA = (colSrc&CT_AMASK)>>CT_ASHIFT;
}

// is color gray, black or white?
ENGINE_API extern BOOL IsGray(  COLOR const col);
ENGINE_API extern BOOL IsBlack( COLOR const col);
ENGINE_API extern BOOL IsWhite( COLOR const col);

// find corresponding desaturated color (it's not same as gray!)
ENGINE_API extern COLOR DesaturateColor( COLOR const col);

// is color1 bigger than color2 (gray comparison)
ENGINE_API extern BOOL IsBigger( COLOR const col1, COLOR const col2);
// has color same hue and saturation (with little tolerance) ?
ENGINE_API extern BOOL CompareChroma( COLOR col1, COLOR col2);

// adjust color saturation and/or hue (hue shift in 0-255 range!)
ENGINE_API extern COLOR AdjustColor( COLOR const col, SLONG const slHueShift, SLONG const slSaturation);
ENGINE_API extern COLOR AdjustGamma( COLOR const col, FLOAT const fGamma);
// color lerping functions
ENGINE_API extern COLOR LerpColor( COLOR col0, COLOR col1, FLOAT fRatio);
ENGINE_API extern void  LerpColor( COLOR col0, COLOR col1, FLOAT fRatio, UBYTE &ubR, UBYTE &ubG, UBYTE &ubB);

// some fast color manipulation functions
ENGINE_API extern COLOR MulColors( COLOR col1, COLOR col2); // fast color multiply function - RES = 1ST * 2ND /255
ENGINE_API extern COLOR AddColors( COLOR col1, COLOR col2); // fast color additon function - RES = clamp (1ST + 2ND)



// converts colors between Croteam, OpenGL and DirectX

constexpr ULONG rgba2argb(ULONG col) {
  return ((col << 24) | (col >> 8));
};

__forceinline ULONG abgr2argb(ULONG ul) {
  ul = ByteSwap32(ul);
  return ((ul << 24) | (ul >> 8));
};


// multiple conversion from OpenGL color to DirectX color
extern void abgr2argb( ULONG *pulSrc, ULONG *pulDst, INDEX ct);


// fast memory copy of ULONGs
inline void CopyLongs( ULONG *pulSrc, ULONG *pulDst, INDEX ctLongs)
{
#if SE1_USE_ASM
  __asm {
    cld
    mov   esi,dword ptr [pulSrc]
    mov   edi,dword ptr [pulDst]
    mov   ecx,dword ptr [ctLongs]
    rep   movsd
  }
#else
  memcpy(pulDst, pulSrc, ctLongs * 4);
#endif
}


// fast memory set of ULONGs
inline void StoreLongs( ULONG ulVal, ULONG *pulDst, INDEX ctLongs)
{
#if SE1_USE_ASM
  __asm {
    cld
    mov   eax,dword ptr [ulVal]
    mov   edi,dword ptr [pulDst]
    mov   ecx,dword ptr [ctLongs]
    rep   stosd
  }
#else
  for (INDEX i = 0; i < ctLongs; i++) {
    pulDst[i] = ulVal;
  }
#endif
}


#endif  /* include-once check. */
