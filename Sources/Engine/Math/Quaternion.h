/* Copyright (c) 2002-2012 Croteam Ltd. 
   Copyright (c) 2023-2026 Dreamy Cecil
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

#ifndef SE_INCL_QUATERNION_H
#define SE_INCL_QUATERNION_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Assert.h>
#include <Engine/Math/Functions.h>

// Template class for quaternion of arbitrary precision
template<class Type>
class [[nodiscard]] Quaternion
{
protected:
  // [Cecil] Forward-facing by default
  Type q_w{1}, q_x{0}, q_y{0}, q_z{0};

public:
  // Default constructor
  constexpr Quaternion() = default;

  // Constructor from four scalar values
  constexpr Quaternion(Type w, Type x, Type y, Type z) : q_w{w}, q_x{x}, q_y{y}, q_z{z} {};

  // [Cecil] Manual getters and setters
  constexpr Type GetW(void) const { return q_w; };
  constexpr Type GetX(void) const { return q_x; };
  constexpr Type GetY(void) const { return q_y; };
  constexpr Type GetZ(void) const { return q_z; };
  constexpr void SetW(Type w) { q_w = w; };
  constexpr void SetX(Type x) { q_x = x; };
  constexpr void SetY(Type y) { q_y = y; };
  constexpr void SetZ(Type z) { q_z = z; };

  // Euler angles conversion
  inline void FromEuler(const Vector<Type, 3> &a);

  // Rotation matrix conversion
  inline void FromMatrix(const Matrix3D<Type> &m);
  inline void ToMatrix(Matrix3D<Type> &m) const;

  // Axis-angle conversion
  inline void FromAxisAngle(const Vector<Type, 3> &n, Type a);
  inline void ToAxisAngle(Vector<Type, 3> &n, Type &a) const;

  // Negation
  constexpr Quaternion<Type> operator-(void) const { return { -q_w, -q_x, -q_y, -q_z }; };

  // Conjugation
  constexpr Quaternion<Type> operator~(void) const { return { q_w, -q_x, -q_y, -q_z }; };

  // Multiplicative inversion
  constexpr Quaternion<Type> Inv(void) const { return (~(*this)) / Norm(); };

  // Multiplication by a scalar
  constexpr Quaternion<Type> operator*(Type t) const {
    return { q_w * t, q_x * t, q_y * t, q_z * t };
  };

  constexpr Quaternion<Type> &operator*=(Type t) {
    q_w *= t; q_x *= t; q_y *= t; q_z *= t;
    return *this;
  };

  friend constexpr Quaternion<Type> operator*(Type t, Quaternion<Type> q) {
    return { q.q_w * t, q.q_x * t, q.q_y * t, q.q_z * t };
  };

  // Division by a scalar
  constexpr Quaternion<Type> operator/(Type t) const {
    return { q_w / t, q_x / t, q_y / t, q_z / t };
  };

  constexpr Quaternion<Type> &operator/=(Type t) {
    q_w /= t; q_x /= t; q_y /= t; q_z /= t;
    return *this;
  };

  // Addition
  constexpr Quaternion<Type> operator+(const Quaternion<Type> &q2) const {
    return { q_w + q2.q_w, q_x + q2.q_x, q_y + q2.q_y, q_z + q2.q_z };
  };

  constexpr Quaternion<Type> &operator+=(const Quaternion<Type> &q2) {
    q_w += q2.q_w; q_x += q2.q_x; q_y += q2.q_y; q_z += q2.q_z;
    return *this;
  };

  // Subtraction
  constexpr Quaternion<Type> operator-(const Quaternion<Type> &q2) const {
    return { q_w - q2.q_w, q_x - q2.q_x, q_y - q2.q_y, q_z - q2.q_z };
  };

  constexpr Quaternion<Type> &operator-=(const Quaternion<Type> &q2) {
    q_w -= q2.q_w; q_x -= q2.q_x; q_y -= q2.q_y; q_z -= q2.q_z;
    return *this;
  };

  // Multiplication
  constexpr Quaternion<Type> operator*(const Quaternion<Type> &q2) const {
    return {
      q_w*q2.q_w - q_x*q2.q_x - q_y*q2.q_y - q_z*q2.q_z,
      q_w*q2.q_x + q_x*q2.q_w + q_y*q2.q_z - q_z*q2.q_y,
      q_w*q2.q_y - q_x*q2.q_z + q_y*q2.q_w + q_z*q2.q_x,
      q_w*q2.q_z + q_x*q2.q_y - q_y*q2.q_x + q_z*q2.q_w,
    };
  };

  constexpr Quaternion<Type> &operator*=(const Quaternion<Type> &q2) {
    *this = *this * q2;
    return *this;
  };

  // Dot product
  constexpr Type operator%(const Quaternion<Type> &q2) const {
    return q_w * q2.q_w + q_x * q2.q_x + q_y * q2.q_y + q_z * q2.q_z;
  };

  // Quaternion norm (Euclidian length of a 4D vector)
  inline Type Norm(void) const {
    return static_cast<Type>(std::sqrt(static_cast<DOUBLE>(q_w * q_w + q_x * q_x + q_y * q_y + q_z * q_z)));
  };

  // Transcendental functions
  friend inline Quaternion<Type> Exp(const Quaternion<Type> &q) {
    const DOUBLE fAngle = std::sqrt(static_cast<DOUBLE>(q.q_x * q.q_x + q.q_y * q.q_y + q.q_z * q.q_z));
    // [Cecil] NOTE: Not the same as Sin() & Cos(), which operate in degrees
    const DOUBLE fSin = std::sin(fAngle);
    const DOUBLE fCos = std::cos(fAngle);

    if (Abs(fSin) < ZeroThreshold<DOUBLE>()) {
      return { static_cast<Type>(fCos), q.q_x, q.q_y, q.q_z };
    }

    const DOUBLE fRatio = fSin / fAngle;

    return {
      static_cast<Type>(fCos),
      static_cast<Type>(q.q_x * fRatio),
      static_cast<Type>(q.q_y * fRatio),
      static_cast<Type>(q.q_z * fRatio),
    };
  };

  friend inline Quaternion<Type> Log(const Quaternion<Type> &q) {
    if (Abs(q.q_w) < Type{1}) {
      // [Cecil] NOTE: Not the same as ACos() & Sin(), which operate in degrees
      const DOUBLE fAngle = std::acos(static_cast<DOUBLE>(q.q_w));
      const DOUBLE fSin   = std::sin(fAngle);

      if (Abs(fSin) >= ZeroThreshold<DOUBLE>()) {
        const DOUBLE fRatio = fAngle / fSin;

        return {
          0,
          static_cast<Type>(q.q_x * fRatio),
          static_cast<Type>(q.q_y * fRatio),
          static_cast<Type>(q.q_z * fRatio),
        };
      }
    }

    return { 0, q.q_x, q.q_y, q.q_z };
  };
};

// [Cecil] Sanity checks
static_assert(sizeof(FLOATquat3D) == 16);
static_assert(sizeof(DOUBLEquat3D) == 32);

// [Cecil] Accept different types
// Spherical linear interpolation
template<class TypeFactor, class Type>
inline Quaternion<Type> Slerp(TypeFactor tT, const Quaternion<Type> &q1, const Quaternion<Type> &q2)
{
  const DOUBLE fFactor{tT};
  DOUBLE fCos = static_cast<DOUBLE>(q1 % q2);
  Quaternion<Type> qTemp;

  if (fCos < 0.0) {
    fCos = -fCos;
    qTemp = -q2;
  } else  {
    qTemp = q2;
  }

  DOUBLE fF1, fF2;

  if (1.0 - fCos >= ZeroThreshold<DOUBLE>()) {
    // Standard case (slerp)
    // [Cecil] NOTE: Not the same as ACos() & Sin(), which operate in degrees
    const DOUBLE fAngle = std::acos(fCos);
    const DOUBLE fSin   = std::sin(fAngle);
    fF1 = std::sin((1.0 - fFactor) * fAngle) / fSin;
    fF2 = std::sin(fFactor * fAngle) / fSin;

  } else {
    // Linear interpolation
    fF1 = 1.0 - fFactor;
    fF2 = fFactor;
  }

  return q1 * fF1 + qTemp * fF2;
};

// [Cecil] Accept different types
// Spherical quadratic interpolation
template<class TypeFactor, class Type>
inline Quaternion<Type> Squad(TypeFactor tT,
  const Quaternion<Type> &q1, const Quaternion<Type> &q2, const Quaternion<Type> &qa, const Quaternion<Type> &qb)
{
  return Slerp(2 * tT * (1 - tT), Slerp(tT, q1, q2), Slerp(tT, qa, qb));
};

// Euler angles conversion
template<class Type>
inline void Quaternion<Type>::FromEuler(const Vector<Type, 3> &a) {
  const Quaternion<Type> qH {
    Cos(a(1) / 2),
    0,
    Sin(a(1) / 2),
    0,
  };

  const Quaternion<Type> qP {
    Cos(a(2) / 2),
    Sin(a(2) / 2),
    0,
    0,
  };

  const Quaternion<Type> qB {
    Cos(a(3) / 2),
    0,
    0,
    Sin(a(3) / 2),
  };

  *this = qH * qP * qB;
};

// Rotation matrix conversion
template<class Type>
inline void Quaternion<Type>::FromMatrix(const Matrix3D<Type> &m) {
  const DOUBLE fTrace{ m(1, 1) + m(2, 2) + m(3, 3) };

  if (fTrace > 0.0) {
    // |w| > 1/2, may as well choose w > 1/2
    DOUBLE fRoot = std::sqrt(fTrace + 1.0); // 2w
    q_w = static_cast<Type>(0.5 * fRoot);

    fRoot = 0.5 / fRoot; // 1/(4w)
    q_x = static_cast<Type>((m(3, 2) - m(2, 3)) * fRoot);
    q_y = static_cast<Type>((m(1, 3) - m(3, 1)) * fRoot);
    q_z = static_cast<Type>((m(2, 1) - m(1, 2)) * fRoot);

  } else {
    // |w| <= 1/2
    constexpr int aNext[3] = { 1, 2, 0 };

    int i = 0;
    if (m(2, 2) > m(1, 1)) i = 1;
    if (m(3, 3) > m(i+1, i+1)) i = 2;

    const int j = aNext[i];
    const int k = aNext[j];
    Type *quat[3] = { &q_x, &q_y, &q_z };

    DOUBLE fRoot = std::sqrt(static_cast<DOUBLE>(m(i+1, i+1) - m(j+1, j+1) - m(k+1, k+1)) + 1.0);
    *quat[i] = static_cast<Type>(0.5 * fRoot);

    fRoot = 0.5 / fRoot;
    q_w      = static_cast<Type>((m(k+1, j+1) - m(j+1, k+1)) * fRoot);
    *quat[j] = static_cast<Type>((m(j+1, i+1) + m(i+1, j+1)) * fRoot);
    *quat[k] = static_cast<Type>((m(k+1, i+1) + m(i+1, k+1)) * fRoot);
  }
};

template<class Type>
inline void Quaternion<Type>::ToMatrix(Matrix3D<Type> &m) const {
  const Type xx = 2 * q_x * q_x; const Type xy = 2 * q_x * q_y; const Type xz = 2 * q_x * q_z;
  const Type yy = 2 * q_y * q_y; const Type yz = 2 * q_y * q_z; const Type zz = 2 * q_z * q_z;
  const Type wx = 2 * q_w * q_x; const Type wy = 2 * q_w * q_y; const Type wz = 2 * q_w * q_z;

  // [Cecil] FIXME: Eps() introduces imprecision in the long run by constantly cutting off tiny fractions
  auto Eps = [](Type value) {
    if (value < ZeroThreshold<Type>() && value > -ZeroThreshold<Type>()) return Type{0};
    return value;
  };

  m(1, 1) = Type{1} - Eps(yy + zz); m(1, 2) = Eps(xy - wz);           m(1, 3) = Eps(xz + wy);
  m(2, 1) = Eps(xy + wz);           m(2, 2) = Type{1} - Eps(xx + zz); m(2, 3) = Eps(yz - wx);
  m(3, 1) = Eps(xz - wy);           m(3, 2) = Eps(yz + wx);           m(3, 3) = Type{1} - Eps(xx + yy);
};

// Axis-angle conversion
template<class Type>
inline void Quaternion<Type>::FromAxisAngle(const Vector<Type, 3> &n, Type a) {
  // [Cecil] NOTE: Not the same as Sin() & Cos(), which operate in degrees
  const Type tSin = std::sin(a / 2);
  const Type tCos = std::cos(a / 2);
  q_x = n(1) * tSin;
  q_y = n(2) * tSin;
  q_z = n(3) * tSin;
  q_w = tCos;
};

template<class Type>
inline void Quaternion<Type>::ToAxisAngle(Vector<Type, 3> &n, Type &a) const {
  const DOUBLE fCos = static_cast<DOUBLE>(q_w);
  const DOUBLE fSin = std::sqrt(1.0 - fCos * fCos);
  a = static_cast<Type>(2.0 * std::acos(fCos)); // [Cecil] NOTE: Not the same as ACos(), which operates in degrees

  // If angle is not zero
  if (Abs(fSin) >= ZeroThreshold<DOUBLE>()) {
    n = {
      static_cast<Type>(q_x / fSin),
      static_cast<Type>(q_y / fSin),
      static_cast<Type>(q_z / fSin),
    };

  // If angle is zero
  } else {
    n = { 1, 0, 0 };
  }
};

#endif  /* include-once check. */
