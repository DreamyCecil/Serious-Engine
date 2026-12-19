/* Copyright (c) 2002-2012 Croteam Ltd.
   Copyright (c) 2026 Dreamy Cecil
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

#ifndef SE_INCL_VECTOR_H
#define SE_INCL_VECTOR_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Assert.h>
#include <Engine/Math/Functions.h>
#include <Engine/Math/Matrix.h>

// Template class for vector of arbitrary dimensions and an arbitrary type
template<class Type, int iDimensions>
class [[nodiscard]] Vector
{
protected:
  Type vector[iDimensions]{}; // Array of vector axes

public:
  // Default constructor
  constexpr Vector() = default;

  // Constructor from coordinates
  constexpr Vector(Type x1, Type x2) : vector{x1, x2} {
    static_assert(iDimensions == 2);
  };

  constexpr Vector(Type x1, Type x2, Type x3) : vector{x1, x2, x3} {
    static_assert(iDimensions == 3);
  };

  constexpr Vector(Type x1, Type x2, Type x3, Type x4) : vector{x1, x2, x3, x4} {
    static_assert(iDimensions == 4);
  };

  // Clear function
  __forceinline void Clear(void) {};

  // [Cecil] Check if the vector is considered empty (all zeroes)
  constexpr bool IsEmpty(void) const;

  // [Cecil] Check if the vector is normalized (has an approximate length of 1)
  constexpr bool IsNormalized(void) const;

  // [Cecil] Squared length of the vector for fast calculations
  constexpr Type LengthSquared(void) const;

  // Length (Euclidian distance) of the vector
  __forceinline Type Length(void) const;

  // Manhattan/Taxicab/L1 distance of the vector
  constexpr Type ManhattanNorm(void) const;

  // Value of the longest vector axis
  constexpr Type MaxNorm(void) const;

  // Reference vector member by it's index (1-based indices!)
  constexpr       Type &operator()(size_t i)       { return vector[i - 1]; };
  constexpr const Type &operator()(size_t i) const { return vector[i - 1]; };

  // Normalize vector, i.e. make it a unit vector
  __forceinline void Normalize(void);

  // [Cecil] Return normalized vector
  __forceinline Vector<Type, iDimensions> Normalized(void) const;

  // Normalize vector, i.e. make it a unit vector (returns forward-facing vector if it's too short)
  __forceinline void SafeNormalize(void);

  // [Cecil] Return safely normalized vector
  __forceinline Vector<Type, iDimensions> SafeNormalized(void) const;

  // [Cecil] Normalize vector, i.e. make it a unit vector (returns custom default direction if it's too short)
  __forceinline void SafeNormalize(const Vector<Type, iDimensions> &vDefaultDir);

  // [Cecil] Return safely normalized vector with custom default direction
  __forceinline Vector<Type, iDimensions> SafeNormalized(const Vector<Type, iDimensions> &vDefaultDir) const;

public:
  // Negation
  constexpr Vector<Type, iDimensions> operator-(void) const;
  constexpr void Flip(void) { *this = -(*this); };

  // Sum of two vectors
  constexpr Vector<Type, iDimensions> operator+(const Vector<Type, iDimensions> &vector2) const;
  constexpr Vector<Type, iDimensions> &operator+=(const Vector<Type, iDimensions> &vector2) {
    *this = *this + vector2;
    return *this;
  };

  // Difference between two vectors
  constexpr Vector<Type, iDimensions> operator-(const Vector<Type, iDimensions> &vector2) const;
  constexpr Vector<Type, iDimensions> &operator-=(const Vector<Type, iDimensions> &vector2) {
    *this = *this - vector2;
    return *this;
  };

  // Multiplication by a scalar
  constexpr Vector<Type, iDimensions> operator*(const Type scalar) const;
  constexpr Vector<Type, iDimensions> &operator*=(const Type scalar) {
    *this = *this * scalar;
    return *this;
  };

  // Division by a scalar
  constexpr Vector<Type, iDimensions> operator/(const Type scalar) const;
  constexpr Vector<Type, iDimensions> &operator/=(const Type scalar) {
    *this = *this / scalar;
    return *this;
  };

  // Multiplication by a square matrix (sides swapped - see implementation for notes)
  constexpr Vector<Type, 3> operator*(const Matrix3D<Type> &matrix) const;
  constexpr Vector<Type, 3> &operator*=(const Matrix3D<Type> &matrix) {
    *this = *this * matrix;
    return *this;
  };

  // Dot product between two vectors (inner product)
  constexpr Type operator%(const Vector<Type, iDimensions> &vector2) const;

  // [Cecil] Removed 'operator*=' method between two vectors to avoid ambiguity of whether multiplying the current vector by the second one
  // results in multiplication of each individual axis or whether it results in calculation of a cross product back into the current vector
  // Cross product between two 3D vectors (outer product)
  constexpr Vector<Type, 3> operator*(const Vector<Type, 3> &vector2) const;

  // Comparison
  constexpr bool operator==(const Vector<Type, iDimensions> &vector2) const;
  constexpr bool operator!=(const Vector<Type, iDimensions> &vector2) const {
    return !(*this == vector2);
  };

  // Stream operations
  friend __forceinline CTStream &operator>>(CTStream &strm, Vector<Type, iDimensions> &vector) {
    strm.Read_t(&vector, sizeof(vector));
    return strm;
  };

  friend __forceinline CTStream &operator<<(CTStream &strm, const Vector<Type, iDimensions> &vector) {
    strm.Write_t(&vector, sizeof(vector));
    return strm;
  };
};

// [Cecil] Sanity checks
static_assert(sizeof(FLOAT2D) == 8);
static_assert(sizeof(FLOAT3D) == 12);
static_assert(sizeof(DOUBLE2D) == 16);
static_assert(sizeof(DOUBLE3D) == 24);

// [Cecil] Check if the vector is considered empty (all zeroes)
template<class Type, int iDimensions>
constexpr bool Vector<Type, iDimensions>::IsEmpty(void) const {
  return LengthSquared() < ZeroThreshold<Type>() * ZeroThreshold<Type>();
};

// [Cecil] Check if the vector is normalized (has an approximate length of 1)
template<class Type, int iDimensions>
constexpr bool Vector<Type, iDimensions>::IsNormalized(void) const {
  const Type tLengthSq = LengthSquared();

  // Specialized case for integral vectors
  if constexpr (std::is_integral_v<Type>) {
    return tLengthSq == 1;

  } else {
    // Faster than doing Abs(Length() - 1) < ZeroThreshold<Type>()
    constexpr Type tEps = ZeroThreshold<Type>();
    constexpr Type tDn = (Type{1} - tEps) * (Type{1} - tEps);
    constexpr Type tUp = (Type{1} + tEps) * (Type{1} + tEps);

    return tLengthSq >= tDn && tLengthSq <= tUp; // Must be closer to 1 than squared thresholds from each side of 1
  }
};

// [Cecil] Squared length of the vector for fast calculations
template<class Type, int iDimensions>
constexpr Type Vector<Type, iDimensions>::LengthSquared(void) const {
  // Squared vector length is equal to the dot product with itself
  return *this % *this;
};

// Length (Euclidian distance) of the vector
template<class Type, int iDimensions>
__forceinline Type Vector<Type, iDimensions>::Length(void) const {
  const DOUBLE fLengthSq = static_cast<DOUBLE>(LengthSquared());
  return static_cast<Type>(std::sqrt(fLengthSq));
};

// Manhattan/Taxicab/L1 distance of the vector
template<class Type, int iDimensions>
constexpr Type Vector<Type, iDimensions>::ManhattanNorm(void) const {
  // [Cecil] Specialized calculation for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return Abs(vector[0]) + Abs(vector[1]);

  } else if constexpr (iDimensions == 3) {
    return Abs(vector[0]) + Abs(vector[1]) + Abs(vector[2]);

  } else {
    Type result{0};
    for (int i = 0; i < iDimensions; i++) {
      result += Abs(vector[i]);
    }
    return result;
  }
};

// Value of the longest vector axis
template<class Type, int iDimensions>
constexpr Type Vector<Type, iDimensions>::MaxNorm(void) const {
  // [Cecil] Specialized calculation for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return Max(Abs(vector[0]), Abs(vector[1]));

  } else if constexpr (iDimensions == 3) {
    return Max(Abs(vector[0]), Max(Abs(vector[1]), Abs(vector[2])));

  } else {
    Type result{0};
    for (int i = 0; i < iDimensions; i++) {
      result = Max(result, Abs(vector[i]));
    }
    return result;
  }
};

// Normalize vector, i.e. make it a unit vector
template<class Type, int iDimensions>
__forceinline void Vector<Type, iDimensions>::Normalize(void) {
  const Type tLength = Length();
  //ASSERT(tLength >= ZeroThreshold<Type>());
  *this /= tLength;
};

// [Cecil] Return normalized vector
template<class Type, int iDimensions>
__forceinline Vector<Type, iDimensions> Vector<Type, iDimensions>::Normalized(void) const {
  const Type tLength = Length();
  //ASSERT(tLength >= ZeroThreshold<Type>());
  return *this / tLength;
};

// Normalize vector, i.e. make it a unit vector (returns forward-facing vector if it's too short)
template<class Type, int iDimensions>
__forceinline void Vector<Type, iDimensions>::SafeNormalize(void) {
  static_assert(iDimensions == 2 || iDimensions == 3); // [Cecil] Others are unsupported right now
  const Type tLen = Length();

  if (tLen < ZeroThreshold<Type>()) {
    if constexpr (iDimensions == 2) {
      *this = {1, 0};
    } else {
      *this = {0, 0, -1};
    }
  } else {
    *this /= tLen;
  }
};

// [Cecil] Return safely normalized vector
template<class Type, int iDimensions>
__forceinline Vector<Type, iDimensions> Vector<Type, iDimensions>::SafeNormalized(void) const {
  Vector<Type, iDimensions> v(*this);
  v.SafeNormalize();
  return v;
};

// [Cecil] Normalize vector, i.e. make it a unit vector (returns custom default direction if it's too short)
template<class Type, int iDimensions>
__forceinline void Vector<Type, iDimensions>::SafeNormalize(const Vector<Type, iDimensions> &vDefaultDir) {
  const Type tLen = Length();

  if (tLen < ZeroThreshold<Type>()) {
    *this = vDefaultDir;
  } else {
    *this /= tLen;
  }
};

// [Cecil] Return safely normalized vector with custom default direction
template<class Type, int iDimensions>
__forceinline Vector<Type, iDimensions> Vector<Type, iDimensions>::SafeNormalized(const Vector<Type, iDimensions> &vDefaultDir) const {
  Vector<Type, iDimensions> v(*this);
  v.SafeNormalize(vDefaultDir);
  return v;
};

// Negation
template<class Type, int iDimensions>
constexpr Vector<Type, iDimensions> Vector<Type, iDimensions>::operator-(void) const {
  // [Cecil] Specialized flipping of 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return { -vector[0], -vector[1] };

  } else if constexpr (iDimensions == 3) {
    return { -vector[0], -vector[1], -vector[2] };

  } else {
    Vector<Type, iDimensions> result(*this);

    for (int i = 0; i < iDimensions; i++) {
      result.vector[i] = -result.vector[i];
    }

    return result;
  }
};

// Sum of two vectors
template<class Type, int iDimensions>
constexpr Vector<Type, iDimensions> Vector<Type, iDimensions>::operator+(const Vector<Type, iDimensions> &vector2) const {
  // [Cecil] Specialized addition for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return {
      vector[0] + vector2.vector[0],
      vector[1] + vector2.vector[1],
    };

  } else if constexpr (iDimensions == 3) {
    return {
      vector[0] + vector2.vector[0],
      vector[1] + vector2.vector[1],
      vector[2] + vector2.vector[2],
    };

  } else {
    Vector<Type, iDimensions> result(*this);

    for (int i = 0; i < iDimensions; i++) {
      result.vector[i] += vector2.vector[i];
    }

    return result;
  }
};

// Difference between two vectors
template<class Type, int iDimensions>
constexpr Vector<Type, iDimensions> Vector<Type, iDimensions>::operator-(const Vector<Type, iDimensions> &vector2) const {
  // [Cecil] Specialized subtraction for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return {
      vector[0] - vector2.vector[0],
      vector[1] - vector2.vector[1],
    };

  } else if constexpr (iDimensions == 3) {
    return {
      vector[0] - vector2.vector[0],
      vector[1] - vector2.vector[1],
      vector[2] - vector2.vector[2],
    };

  } else {
    Vector<Type, iDimensions> result(*this);

    for (int i = 0; i < iDimensions; i++) {
      result.vector[i] -= vector2.vector[i];
    }

    return result;
  }
};

// Multiplication by a scalar
template<class Type, int iDimensions>
constexpr Vector<Type, iDimensions> Vector<Type, iDimensions>::operator*(const Type scalar) const {
  // [Cecil] Specialized multiplication for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return {
      vector[0] * scalar,
      vector[1] * scalar,
    };

  } else if constexpr (iDimensions == 3) {
    return {
      vector[0] * scalar,
      vector[1] * scalar,
      vector[2] * scalar,
    };

  } else {
    Vector<Type, iDimensions> result(*this);

    for (int i = 0; i < iDimensions; i++) {
      result.vector[i] * scalar;
    }

    return result;
  }
};

// Division by a scalar
template<class Type, int iDimensions>
constexpr Vector<Type, iDimensions> Vector<Type, iDimensions>::operator/(const Type scalar) const {
  const DOUBLE rcp = 1.0 / static_cast<DOUBLE>(scalar);

  // [Cecil] Specialized division for 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return {
      static_cast<Type>(vector[0] * rcp),
      static_cast<Type>(vector[1] * rcp),
    };

  } else if constexpr (iDimensions == 3) {
    return {
      static_cast<Type>(vector[0] * rcp),
      static_cast<Type>(vector[1] * rcp),
      static_cast<Type>(vector[2] * rcp),
    };

  } else {
    Vector<Type, iDimensions> result(*this);

    for (int i = 0; i < iDimensions; i++) {
      result.vector[i] *= rcp;
    }

    return result;
  }
};

// Multiplication by a square matrix
// NOTE: The matrix should have been on the left side of the vector, but the template syntax wouldn't allow that
template<class Type, int iDimensions>
constexpr Vector<Type, 3> Vector<Type, iDimensions>::operator*(const Matrix3D<Type> &matrix) const {
  static_assert(iDimensions == 3);

  return {
    matrix(1, 1) * vector[0] + matrix(1, 2) * vector[1] + matrix(1, 3) * vector[2],
    matrix(2, 1) * vector[0] + matrix(2, 2) * vector[1] + matrix(2, 3) * vector[2],
    matrix(3, 1) * vector[0] + matrix(3, 2) * vector[1] + matrix(3, 3) * vector[2],
  };
};

// Dot product between two vectors (inner product)
template<class Type, int iDimensions>
constexpr Type Vector<Type, iDimensions>::operator%(const Vector<Type, iDimensions> &vector2) const {
  // [Cecil] Specialized dot product of 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return vector[0] * vector2.vector[0] + vector[1] * vector2.vector[1];

  } else if constexpr (iDimensions == 3) {
    return vector[0] * vector2.vector[0] + vector[1] * vector2.vector[1] + vector[2] * vector2.vector[2];

  } else {
    Type result{0};
    for (int i = 0; i < iDimensions; i++) {
      result += vector[i] * vector2.vector[i];
    }
    return result;
  }
};

// Cross product between two 3D vectors (outer product)
template<class Type, int iDimensions>
constexpr Vector<Type, 3> Vector<Type, iDimensions>::operator*(const Vector<Type, 3> &vector2) const {
  // Cross product is only defined for 3D vectors, hence the argument and the return value
  static_assert(iDimensions == 3);

  // Formula: C = A * B
  // Cx = Ay*Bz - Az*By
  // Cy = Az*Bx - Ax*Bz
  // Cz = Ax*By - Ay*Bx
  return {
    vector[1] * vector2.vector[2] - vector[2] * vector2.vector[1],
    vector[2] * vector2.vector[0] - vector[0] * vector2.vector[2],
    vector[0] * vector2.vector[1] - vector[1] * vector2.vector[0],
  };
};

template<class Type, int iDimensions>
constexpr bool Vector<Type, iDimensions>::operator==(const Vector<Type, iDimensions> &vector2) const {
  // [Cecil] Specialized comparison of 2D and 3D vectors
  if constexpr (iDimensions == 2) {
    return vector[0] == vector2.vector[0] && vector[1] == vector2.vector[1];

  } else if constexpr (iDimensions == 3) {
    return vector[0] == vector2.vector[0] && vector[1] == vector2.vector[1] && vector[2] == vector2.vector[2];

  } else {
    for (int i = 0; i < iDimensions; i++) {
      if (vector[i] != vector2.vector[i]) return false;
    }
    return true;
  }
};

// Helper functions for converting between FLOAT and DOUBLE vectors
constexpr DOUBLE3D FLOATtoDOUBLE(const FLOAT3D &vf) {
  return DOUBLE3D(FLOATtoDOUBLE(vf(1)), FLOATtoDOUBLE(vf(2)), FLOATtoDOUBLE(vf(3)));
};

constexpr FLOAT3D DOUBLEtoFLOAT(const DOUBLE3D &vd) {
  return FLOAT3D(DOUBLEtoFLOAT(vd(1)), DOUBLEtoFLOAT(vd(2)), DOUBLEtoFLOAT(vd(3)));
};

#endif  /* include-once check. */
