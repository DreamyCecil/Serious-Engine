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

#ifndef SE_INCL_AABBOX_H
#define SE_INCL_AABBOX_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Math/Vector.h>
#include <Engine/Math/Functions.h>

// Template for axis-aligned bounding box of arbitrary dimensions
template<class Type, int iDimensions>
class [[nodiscard]] AABBox
{
private:
  using MyVec = Vector<Type, iDimensions>;

protected:
  MyVec minvect; // Minimum coordinates of the bounding box (no axis should ever be above max)
  MyVec maxvect; // Maximum coordinates of the bounding box (no axis should ever be below min)

public:
  // Default constructor for an empty/invalid box
  constexpr AABBox() {
    SetToNormalizedEmpty();
  };

  // Constructor for one-point bounding box
  constexpr AABBox(const MyVec &vPoint) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = maxvect(i) = vPoint(i);
    }
  };

  // Constructor for one-point and radius bounding box
  constexpr AABBox(const MyVec &vPoint, const Type radius) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = vPoint(i) - radius;
      maxvect(i) = vPoint(i) + radius;
    }
  };

  // Constructor for two diagonal points
  constexpr AABBox(const MyVec &vPoint1, const MyVec &vPoint2) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = ::Min(vPoint1(i), vPoint2(i));
      maxvect(i) = ::Max(vPoint1(i), vPoint2(i));
    }
  };

  // Clear to normalized empty bounding box
  constexpr void SetToNormalizedEmpty(void) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = UpperLimit(Type{});
      maxvect(i) = LowerLimit(Type{});
    }
  };

public:
  // Bounding box for union
  constexpr AABBox<Type, iDimensions> &operator|=(const AABBox<Type, iDimensions> &other) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = ::Min(minvect(i), other.minvect(i));
      maxvect(i) = ::Max(maxvect(i), other.maxvect(i));
    }
    return *this;
  };

  // Bounding box for intersection
  constexpr AABBox<Type, iDimensions> &operator&=(const AABBox<Type, iDimensions> &other) {
    for (int i = 1; i <= iDimensions; i++) {
      minvect(i) = ::Max(minvect(i), other.minvect(i));
      maxvect(i) = ::Min(maxvect(i), other.maxvect(i));
    }

    // If the result is an empty bounding box, normalize it
    if (IsEmpty()) SetToNormalizedEmpty();
    return *this;
  };

  // [Cecil] Bounding box for union
  constexpr AABBox<Type, iDimensions> operator|(const AABBox<Type, iDimensions> &other) const {
    return AABBox<Type, iDimensions>(*this) |= other;
  };

  // Bounding box for intersection
  constexpr AABBox<Type, iDimensions> operator&(const AABBox<Type, iDimensions> &other) const {
    return AABBox<Type, iDimensions>(*this) &= other;
  };

  // Functions for offsetting the bounding box
  constexpr AABBox<Type, iDimensions> &operator+=(const MyVec &vOffset) {
    minvect += vOffset;
    maxvect += vOffset;
    return *this;
  };

  constexpr AABBox<Type, iDimensions> &operator-=(const MyVec &vOffset) {
    minvect -= vOffset;
    maxvect -= vOffset;
    return *this;
  };

  // Comparison
  constexpr bool operator==(const AABBox<Type, iDimensions> &other) const {
    return (minvect == other.minvect && maxvect == other.maxvect);
  };

  constexpr bool operator!=(const AABBox<Type, iDimensions> &other) const {
    return !(*this == other);
  };

  // Check if the bounding box contains another bounding box
  constexpr bool operator>=(const AABBox<Type, iDimensions> &other) const {
    return other <= *this;
  };

  // Check if the bounding box is contained in another bounding box
  constexpr bool operator<=(const AABBox<Type, iDimensions> &other) const {
    for (int i = 1; i <= iDimensions; i++) {
      // Quit if the dimension's span is not contained
      if (minvect(i) < other.minvect(i) || maxvect(i) > other.maxvect(i)) return false;
    }

    // Otherwise, it is contained
    return true;
  };

  // Get diagonal vector (size of the box)
  constexpr const MyVec Size(void) const { return maxvect - minvect; };

  // Get center vector (middle of the box)
  constexpr const MyVec Center(void) const { return (minvect + maxvect) / Type{2}; };

  // Get minimum vector (closest to 0)
  constexpr       MyVec &Min(void)       { return minvect; };
  constexpr const MyVec &Min(void) const { return minvect; };

  // Get specific axis value of the minimum vector (closest to 0)
  constexpr       Type &Min(size_t i)       { return minvect(i); };
  constexpr const Type &Min(size_t i) const { return minvect(i); };

  // Get maximum vector (furthest from 0)
  constexpr       MyVec &Max(void)       { return maxvect; };
  constexpr const MyVec &Max(void) const { return maxvect; };

  // Get specific axis value of maximum vector (furthest from 0)
  constexpr       Type &Max(size_t i)       { return maxvect(i); };
  constexpr const Type &Max(size_t i) const { return maxvect(i); };

  // Check if the box is empty
  constexpr bool IsEmpty(void) const;

  // Check if the box intersects or touches another box
  constexpr bool HasContactWith(const AABBox<Type, iDimensions> &b) const;
  constexpr bool HasContactWith(const AABBox<Type, iDimensions> &b, Type tEpsilon) const;

  // Check if the box intersects or touches a sphere
  constexpr bool TouchesSphere(const MyVec &vSphereCenter, Type fSphereRadius) const;

  // Expand the box by given size in each direction
  constexpr void Expand(Type tEpsilon);

  // Expand the box by given factor of its size along each axis
  constexpr void ExpandByFactor(Type tFactor);

  // Stretch the box by given sizing factor in absolute coordinates
  constexpr void StretchByFactor(Type tSizing);

  // Stretch the box by given sizing vector in absolute coordinates
  constexpr void StretchByVector(const MyVec &vSizing);
};

// [Cecil] Sanity checks
static_assert(sizeof(MEXaabbox2D) == 16);
static_assert(sizeof(PIXaabbox2D) == 16);
static_assert(sizeof(FLOATaabbox2D) == 16);
static_assert(sizeof(FLOATaabbox3D) == 24);
static_assert(sizeof(DOUBLEaabbox2D) == 32);
static_assert(sizeof(DOUBLEaabbox3D) == 48);

// Check if the box is empty
template<class Type, int iDimensions>
constexpr bool AABBox<Type, iDimensions>::IsEmpty(void) const {
  // Any negative size means that it's empty
  for (int i = 1; i <= iDimensions; i++) {
    if (minvect(i) > maxvect(i)) return true;
  }

  return false;
};

// Check if the box intersects or touches another box
template<class Type, int iDimensions>
constexpr bool AABBox<Type, iDimensions>::HasContactWith(const AABBox<Type, iDimensions> &b) const {
  for (int i = 1; i <= iDimensions; i++) {
    // Boxes don't intersect if spans in that dimension don't have contact
    if (maxvect(i) < b.minvect(i)
     || minvect(i) > b.maxvect(i)) {
      return false;
    }
  }

  return true;
};

template<class Type, int iDimensions>
constexpr bool AABBox<Type, iDimensions>::HasContactWith(const AABBox<Type, iDimensions> &b, Type tEpsilon) const {
  for (int i = 1; i <= iDimensions; i++) {
    // Boxes don't intersect if spans with added epsilon in that dimension don't have contact
    if (maxvect(i) + tEpsilon < b.minvect(i)
     || minvect(i) - tEpsilon > b.maxvect(i)) {
      return false;
    }
  }

  return true;
};

// Check if the box intersects or touches a sphere
template<class Type, int iDimensions>
constexpr bool AABBox<Type, iDimensions>::TouchesSphere(const MyVec &vSphereCenter, Type fSphereRadius) const {
  // [Cecil] FIXME: This code merely checks whether the box intersects the "sphere's bounding box",
  // not the sphere itself. The correct code would be as follows:
  /*
  Type fDistSquared{0};

  for (int i = 1; i <= iDimensions; i++) {
    const Type fClosest = Clamp(vSphereCenter(i), minvect(i), maxvect(i));
    const Type fD = vSphereCenter(i) - fClosest;
    fDistSquared += fD * fD;
  }

  return fDistSquared <= fSphereRadius * fSphereRadius;
  */

  for (int i = 1; i <= iDimensions; i++) {
    // Box doesn't intersect the sphere if center points with added radius in that dimension don't have contact
    if (vSphereCenter(i) + fSphereRadius < minvect(i)
     || vSphereCenter(i) - fSphereRadius > maxvect(i)) {
      return false;
    }
  }

  return true;
};

// Expand the box by given size in each direction
template<class Type, int iDimensions>
constexpr void AABBox<Type, iDimensions>::Expand(Type tEpsilon) {
  // Expand each dimension by the specified distance
  for (int i = 1; i <= iDimensions; i++) {
    // [Cecil] FIXME: Negative tEpsilon may result in negative size (minvect(i) > maxvect(i))
    maxvect(i) += tEpsilon;
    minvect(i) -= tEpsilon;
  }
};

// Expand the box by given factor of its size along each axis
template<class Type, int iDimensions>
constexpr void AABBox<Type, iDimensions>::ExpandByFactor(Type tFactor) {
  // Expand each dimension by the specified factor
  for (int i = 1; i <= iDimensions; i++) {
    // [Cecil] FIXME: tFactor may be negative
    const Type tEpsilon = (maxvect(i) - minvect(i)) * tFactor;
    maxvect(i) += tEpsilon;
    minvect(i) -= tEpsilon;
  }
};

// Stretch the box by given sizing factor in absolute coordinates
template<class Type, int iDimensions>
constexpr void AABBox<Type, iDimensions>::StretchByFactor(Type tSizing) {
  tSizing = Abs(tSizing);

  // Stretch each dimension by the specified factor
  for (int i = 1; i <= iDimensions; i++) {
    maxvect(i) *= tSizing;
    minvect(i) *= tSizing;
  }
};

// Stretch the box by given sizing vector in absolute coordinates
template<class Type, int iDimensions>
constexpr void AABBox<Type, iDimensions>::StretchByVector(const MyVec &vSizing) {
  // Stretch each dimension by the respective axis
  for (int i = 1; i <= iDimensions; i++) {
    maxvect(i) *= Abs(vSizing(i));
    minvect(i) *= Abs(vSizing(i));
  }
};

// Helper functions for converting between FLOAT and DOUBLE bounding boxes
constexpr DOUBLEaabbox3D FLOATtoDOUBLE(const FLOATaabbox3D &plf) {
  return DOUBLEaabbox3D(FLOATtoDOUBLE(plf.Min()), FLOATtoDOUBLE(plf.Max()));
};

constexpr FLOATaabbox3D DOUBLEtoFLOAT(const DOUBLEaabbox3D &pld) {
  return FLOATaabbox3D(DOUBLEtoFLOAT(pld.Min()), DOUBLEtoFLOAT(pld.Max()));
};

#endif  /* include-once check. */
