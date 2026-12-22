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

#ifndef SE_INCL_FUNCTIONS_H
#define SE_INCL_FUNCTIONS_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <cmath>

/* 
 *  template implementations
 */

template<class Type>
constexpr Type Abs(const Type x) {
  if (std::is_constant_evaluated()) {
    return (x >= Type(0) ? x : -x);
  } else {
    return std::abs(x);
  }
};

// [Cecil] Accept different types
template<typename Type1, typename Type2>
constexpr Type1 Max(const Type1 a, const Type2 b) {
  if (std::is_constant_evaluated()) {
    return (a < static_cast<Type1>(b) ? static_cast<Type1>(b) : a);
  } else {
    return (std::max)(a, static_cast<Type1>(b));
  }
};

// [Cecil] Accept different types
template<typename Type1, typename Type2>
constexpr Type1 Min(const Type1 a, const Type2 b) {
  if (std::is_constant_evaluated()) {
    return (a > static_cast<Type1>(b) ? static_cast<Type1>(b) : a);
  } else {
    return (std::min)(a, static_cast<Type1>(b));
  }
};

// linear interpolation
template<class Type>
constexpr Type Lerp( const Type x0, const Type x1, const FLOAT fRatio) {
  if constexpr (std::is_floating_point<Type>()) {
    return std::lerp(x0, x1, fRatio);
  } else if (fRatio == 0) {
    return x0;
  } else if (fRatio == 1) {
    return x1;
  } else {
    return x0 + (x1 - x0) * fRatio;
  }
}

template<class Type>
constexpr Type Sgn(const Type x) {
  return x > Type(0) ? Type(1) : (x < Type(0) ? Type(-1) : Type(0));
};

template<class Type>
constexpr Type SgnNZ(const Type x) {
  return x >= Type(0) ? Type(1) : Type(-1);
};

template<class Type>
constexpr void Swap(Type &a, Type &b) {
  std::swap(a, b);
};

// [Cecil] Accept different types
template<typename Type1, typename Type2>
constexpr Type1 ClampUp(const Type1 x, const Type2 uplimit) {
  return (x <= (Type1)uplimit ? x : (Type1)uplimit);
};

// [Cecil] Accept different types
template<typename Type1, typename Type2>
constexpr Type1 ClampDn(const Type1 x, const Type2 dnlimit) {
  return (x >= (Type1)dnlimit ? x : (Type1)dnlimit);
};

// [Cecil] Accept different types
template<typename Type1, typename Type2, typename Type3>
constexpr Type1 Clamp(const Type1 x, const Type2 dnlimit, const Type3 uplimit) {
  return (x >= (Type1)dnlimit ? (x <= (Type1)uplimit ? x : (Type1)uplimit) : (Type1)dnlimit);
};

// [Cecil] constexpr versions of rounding functions
template<class Type>
constexpr Type ConstExprFloor(Type x) {
  if (std::is_constant_evaluated()) {
    SQUAD i = static_cast<SQUAD>(x); // Rounds towards 0
    if (static_cast<Type>(i) > x) --i; // Go down if the value became higher after casting (when x < 0)
    return static_cast<Type>(i);

  } else {
    return std::floor(x);
  }
};

template<class Type>
constexpr Type ConstExprCeil(Type x) {
  if (std::is_constant_evaluated()) {
    SQUAD i = static_cast<SQUAD>(x); // Rounds towards 0
    if (static_cast<Type>(i) < x) ++i; // Go up if the value became lower after casting (when x > 0)
    return static_cast<Type>(i);

  } else {
    return std::ceil(x);
  }
};

template<class Type>
constexpr Type ConstExprRound(Type x) {
  if (std::is_constant_evaluated()) {
    return x >= 0 ? ConstExprFloor(x + 0.5) : ConstExprFloor(x - 0.5);
  } else {
    return std::round(x);
  }
};

/* 
 *  fast functions
 */

// convert float from 0.0f to 1.0f -> ulong form 0 to 255
inline ULONG NormFloatToByte(FLOAT f) {
  ASSERT(f >= 0.0f && f <= 1.0f);
  // [Cecil] Convert using round-to-nearest-even in extended precision, matching the original ASM
  return static_cast<ULONG>(lrintl((long double)f * 255.0L));
};

// convert ulong from 0 to 255 -> float form 0.0f to 255.0f
constexpr FLOAT NormByteToFloat(ULONG ul) {
  constexpr DOUBLE fMul = 1.0 / 255.0;
  return static_cast<FLOAT>(static_cast<DOUBLE>(ul) * fMul);
};

// fast float to int conversion
inline SLONG FloatToInt(FLOAT f) {
  // [Cecil] Convert using round-to-nearest-even in extended precision, matching the original ASM
  return static_cast<SLONG>(lrintf(f));
};

// [Cecil] Double to integer conversion
inline SLONG DoubleToInt(DOUBLE f) {
  // Convert using round-to-nearest-even in extended precision
  return static_cast<SLONG>(lrint(f));
};

// log base 2 of any float numero
inline FLOAT Log2( FLOAT f) {
  return std::log2f(f);
};

#if SE1_WIN

// returns accurate values only for integers that are power of 2
inline SLONG FastLog2(SLONG x) {
  ULONG r = 0;
  _BitScanReverse(&r, x);
  return r;
};

#else

// returns accurate values only for integers that are power of 2
inline SLONG FastLog2(SLONG x) { // [Cecil] May be 'constexpr' but is simply 'inline' for cross-platform consistency
  if (x == 0) return 0;
  return 31 - (SLONG)__builtin_clz(x);
};

#endif // !SE1_WIN

// square root (works with negative numbers)
inline FLOAT Sqrt(FLOAT x) {
  return (FLOAT)std::sqrt(ClampDn(x, 0.0f));
};



/*
 * Trigonometrical functions
 */

//#define ANGLE_MASK 0x3fff
#define ANGLE_SNAP (0.25f)   //0x0010
// Wrap angle to be between 0 and 360 degrees
inline ANGLE WrapAngle(ANGLE a) {
  return (ANGLE)fmod(fmod(a, 360.0f) + 360.0f, 360.0f);  // 0..360
}

// Normalize angle to be between -180 and +180 degrees
inline ANGLE NormalizeAngle(ANGLE a) {
  return WrapAngle(a+ANGLE_180)-ANGLE_180;
}

// math constants
static constexpr FLOAT PI = FLOAT(3.14159265359);

// convert degrees into angle
constexpr ANGLE AngleDeg(FLOAT fDegrees) {
  //return ANGLE (fDegrees*ANGLE_180/FLOAT(180.0));
  return fDegrees;
};

// convert radians into angle
constexpr ANGLE AngleRad(FLOAT fRadians) {
  return ANGLE(fRadians * ANGLE_180 / PI);
};

// convert radians into angle
constexpr ANGLE AngleRad(DOUBLE dRadians) {
  return ANGLE(dRadians * ANGLE_180 / PI);
};

// convert angle into degrees
inline FLOAT DegAngle(ANGLE aAngle) {
  //return FLOAT (WrapAngle(aAngle)*FLOAT(180.0)/ANGLE_180);
  return WrapAngle(aAngle);
};

// convert angle into radians
constexpr FLOAT RadAngle(ANGLE aAngle) {
  // [Cecil] Removed WrapAngle() from the angle to preserve the sign
  return FLOAT(aAngle * PI / ANGLE_180);
};

// [Cecil] NOTE: Returned the original Sin/Cos/Tan functions for proper calculations instead of simply using the
// fast functions because they *do* end up affecting certain things in a different way, for some reason.
// The main purpose of these functions is to calculate sin/cos of just the first quadrant to avoid any potential
// precision loss with larger angles (especially the ones that go below 0 or above 360, which is redundant) and
// then add the remaining difference to shift them to the right quadrant.
// One clear difference that I could observe when replacing them with direct calls of sin/cos is weird shading on
// the spikes models in "Valley Of The Jaguar" inside the windy spike room, where some of the spikes looked like
// they were straight up full bright, compared to vanilla classics that had them shaded more properly. I have no
// idea what the exact cause of this is but it seems to disappear specifically upon returning these functions.
inline FLOAT Sin(ANGLE a) {
  const DOUBLE aWrapped = WrapAngle(a);
  const DOUBLE aIn90 = std::fmod(aWrapped, 90.0);

  constexpr DOUBLE adSinQuadrants[4][2] = {
    {1.0, 0.0}, {-1.0, -90.0}, {-1.0, 0.0}, {1.0, -90.0},
  };

  // [Cecil] Wrapping around by 4 in case WrapAngle() results in 360.0 for whatever reason:
  // https://github.com/Croteam-official/Serious-Engine/pull/49
  const DOUBLE *aQuad = adSinQuadrants[int(aWrapped / 90.0) % 4];
  const DOUBLE fSin = aQuad[0] * std::sin((aIn90 + aQuad[1]) * PI / ANGLE_180);
  return static_cast<FLOAT>(fSin);
};

inline FLOAT Cos(ANGLE a) {
  const DOUBLE aWrapped = WrapAngle(a);
  const DOUBLE aIn90 = std::fmod(aWrapped, 90.0);

  constexpr DOUBLE adCosQuadrants[4][2] = {
    {-1.0, -90.0}, {-1.0, 0.0}, {1.0, -90.0}, {1.0, 0.0},
  };

  // [Cecil] Wrapping around by 4 in case WrapAngle() results in 360.0 for whatever reason:
  // https://github.com/Croteam-official/Serious-Engine/pull/49
  const DOUBLE *aQuad = adCosQuadrants[int(aWrapped / 90.0) % 4];
  const DOUBLE fCos = aQuad[0] * std::sin((aIn90 + aQuad[1]) * PI / ANGLE_180);
  return static_cast<FLOAT>(fCos);
};

inline FLOAT Tan(ANGLE a) { return Sin(a) / Cos(a); };

inline FLOAT SinFast(ANGLE a) {
  return (FLOAT)std::sin(a * (PI / ANGLE_180));
};

inline FLOAT CosFast(ANGLE a) {
  return (FLOAT)std::cos(a * (PI / ANGLE_180));
};

inline FLOAT TanFast(ANGLE a) {
  return (FLOAT)std::tan(a * (PI / ANGLE_180));
};

inline ANGLE ASin(FLOAT y) {
  return AngleRad(std::asin(Clamp(y, -1.0f, 1.0f)));
};

inline ANGLE ASin(DOUBLE y) {
  return AngleRad(std::asin(Clamp(y, -1.0, 1.0)));
};

inline ANGLE ACos(FLOAT x) {
  return AngleRad(std::acos(Clamp(x, -1.0f, 1.0f)));
};

inline ANGLE ACos(DOUBLE x) {
  return AngleRad(std::acos(Clamp(x, -1.0, 1.0)));
};

inline ANGLE ATan(FLOAT z) {
  return AngleRad(std::atan(z));
};

inline ANGLE ATan(DOUBLE z) {
  return AngleRad(std::atan(z));
};

inline ANGLE ATan2(FLOAT y, FLOAT x) {
  return AngleRad(std::atan2(y, x));
};

inline ANGLE ATan2(DOUBLE y, DOUBLE x) {
  return AngleRad(std::atan2(y, x));
};

// does "snap to grid" for given coordinate
ENGINE_API void Snap( FLOAT &fDest, FLOAT fStep);
ENGINE_API void Snap( DOUBLE &fDest, DOUBLE fStep);
// does "snap to grid" for given angle
//ENGINE_API void Snap( ANGLE &angDest, ANGLE angStep);


/* 
 *  linear interpolation, special functions for floats and angles
 */

inline ANGLE LerpANGLE(ANGLE a0, ANGLE a1, FLOAT fFactor)
{
  // calculate delta
  ANGLE aDelta = WrapAngle(a1)-WrapAngle(a0);
  // adjust delta not to wrap around 360
  if (aDelta>ANGLE_180) {
    aDelta-=ANGLE(ANGLE_360);
  } else if (aDelta<-ANGLE_180) {
    aDelta+=ANGLE(ANGLE_360);
  }
  // interpolate the delta
  return a0+ANGLE(fFactor*aDelta);
}

// Calculates ratio function /~~\ where 0<x<1, taking in consideration fade in and fade out percentages
// (ie. 0.2f means 20% fade in, 0.1f stands for 10% fade out)
constexpr FLOAT CalculateRatio(FLOAT fCurr, FLOAT fMin, FLOAT fMax, FLOAT fFadeInRatio, FLOAT fFadeOutRatio)
{
  if(fCurr<=fMin || fCurr>=fMax)
  {
    return 0.0f;
  }
  FLOAT fDelta = fMax-fMin;
  FLOAT fRatio=(fCurr-fMin)/fDelta;
  if(fRatio<fFadeInRatio) {
    fRatio = Clamp( fRatio/fFadeInRatio, 0.0f, 1.0f);
  } else if(fRatio>(1-fFadeOutRatio)) {
    fRatio = Clamp( (1.0f-fRatio)/fFadeOutRatio, 0.0f, 1.0f);
  } else {
    fRatio = 1.0f;
  }
  return fRatio;
}

#endif  /* include-once check. */
