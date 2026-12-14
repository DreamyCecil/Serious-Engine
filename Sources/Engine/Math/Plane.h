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

#ifndef SE_INCL_PLANE_H
#define SE_INCL_PLANE_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Base/Assert.h>

// Template class for plane in space of arbitrary dimensions and an arbitrary type
template<class Type, int iDimensions>
class [[nodiscard]] Plane : public Vector<Type, iDimensions>
{
private:
  using MyVec = Vector<Type, iDimensions>;

protected:
  Type pl_distance{};      // distance from point 0 along the normal vector

public:
  // Default constructor
  constexpr Plane() = default;

  // Constructor from a normal vector and a distance
  constexpr Plane(const MyVec &normal, const Type distance) : MyVec(normal), pl_distance(distance) {
    // Normalize normal vector
    this->Normalize();
  };

  // Constructor from a normal vector and a point on plane
  constexpr Plane(const MyVec &normal, const MyVec &point) : MyVec(normal) {
    // Normalize normal vector
    this->Normalize();
    pl_distance = (*this) % point; // Dot product between the normal and the point
  };

  // Constructor from 3 points on a plane (counter-clockwise order)
  constexpr Plane(const MyVec &point0, const MyVec &point1, const MyVec &point2) :
    // Construct plane with a normal (cross product) and one point
    Plane((point2 - point1) * (point0 - point1), point0) {};

  // Reference distance
  constexpr       Type &Distance(void)       { return pl_distance; };
  constexpr const Type &Distance(void) const { return pl_distance; };

  // Offset the plane forward/backward by a given distance
  constexpr void Offset(Type offset) { pl_distance += offset; };

  // Get a reference point on the plane
  constexpr MyVec ReferencePoint(void) const {
    // Let the reference point be from (0,0,0) along the normal vector
    return static_cast<const MyVec &>(*this) * pl_distance;
  };

  // Get a reference point on the plane, if origin is at given vector
  constexpr MyVec ReferencePoint(const MyVec &vOrigin) const {
    // Let the reference point be from the origin along the normal vector, as far as the origin is away from the plane
    return vOrigin - static_cast<const MyVec &>(*this) * PointDistance(vOrigin);
  };

  // Get distance of a point from the plane
  constexpr const Type PointDistance(const MyVec &point) const {
    // Distance of the point from (0,0,0) along the normal vector of the plane minus
    // the distance of the plane from (0,0,0) along the normal vector of the plane
    return (*this % point) - pl_distance;
  };

  // Get missing coordinate value
  constexpr void GetCoordinate(const size_t iIndex, MyVec &vPoint) const;

  // Get distance of a plane from this plane
  constexpr const Type PlaneDistance(const Plane<Type, iDimensions> &plOther) const {
    // Distance of the reference point of the other plane
    return PointDistance(plOther.ReferencePoint());
  };

  // Project a point to the plane
  constexpr MyVec ProjectPoint(const MyVec &vPoint) const {
    return ReferencePoint(vPoint);
  };

  // Project a direction vector to the plane
  constexpr MyVec ProjectDirection(const MyVec &direction) const {
    // Projected direction is a vector between the projected endpoint and the projected origin
    return ProjectPoint(direction) - ReferencePoint();
  };

  // Get index of the greatest coordinate of normal
  constexpr INDEX GetMaxNormal(void) const;

  // Deproject a point to the plane
  constexpr MyVec DeprojectPoint(const Plane<Type, iDimensions> &plOther, const MyVec &vPoint) const {
    const MyVec &vNormal      = static_cast<const MyVec &>(*this);
    const MyVec &vNormalOther = static_cast<const MyVec &>(plOther);
    return vPoint - vNormalOther * (PointDistance(vPoint) / (vNormal % vNormalOther));
  };

  // Deproject a direction vector to the plane
  constexpr MyVec DeprojectDirection(const Plane<Type, iDimensions> &plOther, const MyVec &vPoint) const {
    const MyVec &vNormal      = static_cast<const MyVec &>(*this);
    const MyVec &vNormalOther = static_cast<const MyVec &>(plOther);
    return vPoint - vNormalOther * ((vPoint % vNormal) / (vNormal % vNormalOther));
  };

public:
  // Negation
  constexpr Plane<Type, iDimensions> operator-(void) const {
    return Plane<Type, iDimensions>(-static_cast<const MyVec &>(*this), -pl_distance);
  };

  // Plane offsetting by a vector
  constexpr Plane<Type, iDimensions> &operator+=(const MyVec &vOffset) {
    // Add length of the offset projection on the plane normal to the plane distance
    pl_distance += static_cast<const MyVec &>(*this) % vOffset;
    return *this;
  };

  constexpr Plane<Type, iDimensions> operator+(const MyVec &vOffset) const {
    return Plane<Type, iDimensions>(*this) += vOffset;
  };

  constexpr Plane<Type, iDimensions> &operator-=(const MyVec &vOffset) {
    // Subtract length of the offset projection on the plane normal from the plane distance
    pl_distance -= static_cast<const MyVec &>(*this) % vOffset;
    return *this;
  };

  constexpr Plane<Type, iDimensions> operator-(const MyVec &vOffset) const {
    return Plane<Type, iDimensions>(*this) -= vOffset;
  };

  // Multiplication by a square matrix
  // NOTE: The matrix should have been on the left side of the vector, but the template syntax wouldn't allow that
  constexpr Plane<Type, iDimensions> &operator*=(const Matrix3D<Type> &matrix2) {
    static_cast<MyVec &>(*this) *= matrix2;
    return *this;
  };

  constexpr Plane<Type, iDimensions> operator*(const Matrix3D<Type> &matrix2) const {
    return Plane<Type, iDimensions>(*this) *= matrix2;
  };
};

// [Cecil] Sanity checks
static_assert(sizeof(FLOATplane3D) == 16);
static_assert(sizeof(DOUBLEplane3D) == 32);

// Get missing coordinate value
template<class Type, int iDimensions>
constexpr void Plane<Type, iDimensions>::GetCoordinate(const size_t iIndex, MyVec &vPoint) const {
  Type sum = pl_distance;

  for (int i = 1; i <= iDimensions; i++) {
    if (i != iIndex) sum -= (*this)(i) * vPoint(i);
  }

  vPoint(iIndex) = sum / (*this)(iIndex);
};

// Get index of the greatest coordinate of normal
template<class Type, int iDimensions>
constexpr INDEX Plane<Type, iDimensions>::GetMaxNormal(void) const {
  int iMax = 1;
  Type tMax = Abs((*this)(1));

  for (int i = 2; i <= iDimensions; i++) {
    if (Abs((*this)(i)) > tMax) {
      tMax = Abs((*this)(i));
      iMax = i;
    }
  }

  return iMax;
};

// Helper functions for converting between FLOAT and DOUBLE planes
constexpr DOUBLEplane3D FLOATtoDOUBLE(const FLOATplane3D &plf) {
  return DOUBLEplane3D(FLOATtoDOUBLE(static_cast<const FLOAT3D &>(plf)), FLOATtoDOUBLE(plf.Distance()));
};

constexpr FLOATplane3D DOUBLEtoFLOAT(const DOUBLEplane3D &pld) {
  return FLOATplane3D(DOUBLEtoFLOAT(static_cast<const DOUBLE3D &>(pld)), DOUBLEtoFLOAT(pld.Distance()));
};

#endif  /* include-once check. */
