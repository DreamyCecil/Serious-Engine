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

#ifndef SE_INCL_OBBOX_H
#define SE_INCL_OBBOX_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

#include <Engine/Math/Vector.h>
#include <Engine/Math/Matrix.h>
#include <Engine/Math/Functions.h>
#include <Engine/Math/Plane.h>
#include <Engine/Math/OBBox.h>

// Template for oriented bounding box of arbitrary type in 3D space
template<class Type>
class [[nodiscard]] OBBox
{
private:
  using MyVec = Vector<Type, 3>;

protected:
  MyVec box_vO;        // Center of the box
  MyVec box_avAxis[3]; // Axis direction vectors (i.e. rows of a 3D rotation matrix)
  MyVec box_vSize;     // Size of each axis in both directions

public:
  // Default constructor for an empty/invalid box
  constexpr OBBox(void) {
    SetToNormalizedEmpty();
  };

  // Constructor from components
  constexpr OBBox(const MyVec &vO, const MyVec &vAxis0, const MyVec &vAxis1, const MyVec &vAxis2, const MyVec &vSize);

  // Constructor from an axis-aligned bounding box and a placement
  constexpr OBBox(const AABBox<Type, 3> &box, const MyVec &vPos, const Matrix3D<Type> &mRot);

  // Constructor from an axis-aligned bounding without placement
  constexpr OBBox(const AABBox<Type, 3> &box);

  // Clear to normalized empty bounding box
  constexpr void SetToNormalizedEmpty(void) {
    for (int i = 1; i <= 3; i++) {
      box_vSize(i) = LowerLimit(Type{});
    }
  };

  // [Cecil] Get center of the box
  constexpr const MyVec &GetCenter(void) const { return box_vO; };

  // [Cecil] Get specific row of axis directions (corresponds to each index in box_vSize, i.e. 1-3 and not 0-2)
  constexpr const MyVec &GetAxisRow(size_t i) const { return box_avAxis[i - 1]; };

  // [Cecil] Get axis sizes
  constexpr const MyVec &GetSize(void) const { return box_vSize; };

  // Check if the box is empty
  constexpr bool IsEmpty(void) const;

  // Classify a box with respect to a plane
  constexpr int TestAgainstPlane(const Plane<Type, 3> &pl) const;

  // Check if two boxes intersect/touch using the Separating Axis Theorem
  constexpr bool HasContactWith(const OBBox<Type> &boxB) const;
};

// [Cecil] Sanity checks
static_assert(sizeof(FLOATobbox3D) == 60);
static_assert(sizeof(DOUBLEobbox3D) == 120);

// Constructor from components
template<class Type>
constexpr OBBox<Type>::OBBox(const MyVec &vO, const MyVec &vAxis0, const MyVec &vAxis1, const MyVec &vAxis2, const MyVec &vSize) {
  box_vO = vO;
  box_avAxis[0] = vAxis0;
  box_avAxis[1] = vAxis1;
  box_avAxis[2] = vAxis2;
  box_vSize = vSize;
};

// Constructor from an axis-aligned bounding box and a placement
template<class Type>
constexpr OBBox<Type>::OBBox(const AABBox<Type, 3> &box, const MyVec &vPos, const Matrix3D<Type> &mRot) {
  // Translate and rotate the center
  box_vO = box.Center() * mRot + vPos;

  // Copy orientation from the rotation matrix
  box_avAxis[0](1) = mRot(1, 1); box_avAxis[0](2) = mRot(2, 1); box_avAxis[0](3) = mRot(3, 1);
  box_avAxis[1](1) = mRot(1, 2); box_avAxis[1](2) = mRot(2, 2); box_avAxis[1](3) = mRot(3, 2);
  box_avAxis[2](1) = mRot(1, 3); box_avAxis[2](2) = mRot(2, 3); box_avAxis[2](3) = mRot(3, 3);

  // Get sizes from the center point
  box_vSize = box.Size() * 0.5f;
};

// Constructor from an axis-aligned bounding without placement
template<class Type>
constexpr OBBox<Type>::OBBox(const AABBox<Type, 3> &box) {
  box_vO = box.Center();
  box_avAxis[0] = { 1, 0, 0 };
  box_avAxis[1] = { 0, 1, 0 };
  box_avAxis[2] = { 0, 0, 1 };
  box_vSize = box.Size() * 0.5f;
};

// Check if the box is empty
template<class Type>
constexpr bool OBBox<Type>::IsEmpty(void) const {
  // Any negative size means that it's empty
  for (int i = 1; i <= 3; i++) {
    if (box_vSize(i) < Type{0}) return true;
  }

  return false;
};

// Classify a box with respect to a plane
template<class Type>
constexpr int OBBox<Type>::TestAgainstPlane(const Plane<Type, 3> &pl) const {
  // Project each axis to the plane normal
  const Type tNX = static_cast<const MyVec &>(pl) % box_avAxis[0];
  const Type tNY = static_cast<const MyVec &>(pl) % box_avAxis[1];
  const Type tNZ = static_cast<const MyVec &>(pl) % box_avAxis[2];

  // Calculate overall size of the box along the plane normal
  const Type tSize = Abs(tNX * box_vSize(1)) + Abs(tNY * box_vSize(2)) + Abs(tNZ * box_vSize(3));

  // Get distance of the center point from the plane
  const Type tCenterD = pl.PointDistance(box_vO);

  // If the center point is further front than the box's size
  if (tCenterD > tSize) {
    return +1; // Completely in front

  // If the center point is further back than the box's size
  } else if (tCenterD < -tSize) {
    return -1; // Completely behind

  } else {
    return 0; // Otherwise, touches the plane
  }
};

// Check if two boxes intersect/touch using the Separating Axis Theorem
template<class Type>
constexpr bool OBBox<Type>::HasContactWith(const OBBox<Type> &boxB) const {
  const OBBox<Type> &boxA = *this;

  // Find offset in absolute space
  const MyVec vOffAbs = boxB.box_vO - boxA.box_vO;

  // Rotate offset to A space
  const Type vOffA[3] = {
    vOffAbs % boxA.box_avAxis[0],
    vOffAbs % boxA.box_avAxis[1],
    vOffAbs % boxA.box_avAxis[2],
  };

  // Calculate rotation matrix from B to A
  Type mR[3][3];
  Type mRAbs[3][3]; // [Cecil] Precalculated matrix with absolute values

  for (int iRow = 0; iRow < 3; iRow++) {
    for (int iCol = 0; iCol < 3; iCol++) {
      mR[iRow][iCol] = boxA.box_avAxis[iRow] % boxB.box_avAxis[iCol];
      mRAbs[iRow][iCol] = Abs(mR[iRow][iCol]);
    }
  }

  Type tRa, tRb, tT;
  int i;

  // Check each axis of A
  for (i = 0; i < 3; i++) {
    tRa = boxA.box_vSize(i + 1);
    tRb = boxB.box_vSize(1) * mRAbs[i][0] + boxB.box_vSize(2) * mRAbs[i][1] + boxB.box_vSize(3) * mRAbs[i][2];
    tT = Abs(vOffA[i]);
    if (tT > tRa + tRb) return false;
  }

  // Check each axis of B
  for (i = 0; i < 3; i++) {
    tRa = boxA.box_vSize(1) * mRAbs[0][i] + boxA.box_vSize(2) * mRAbs[1][i] + boxA.box_vSize(3) * mRAbs[2][i];
    tRb = boxB.box_vSize(i + 1);
    tT = Abs(vOffA[0] * mR[0][i] + vOffA[1] * mR[1][i] + vOffA[2] * mR[2][i]);
    if (tT > tRa + tRb) return false;
  }

  // Check A0 x B0
  tRa = boxA.box_vSize(2) * mRAbs[2][0] + boxA.box_vSize(3) * mRAbs[1][0];
  tRb = boxB.box_vSize(2) * mRAbs[0][2] + boxB.box_vSize(3) * mRAbs[0][1];
  tT =  Abs( vOffA[2]*mR[1][0] - vOffA[1]*mR[2][0] );
  if (tT > tRa + tRb) return false;
  
  // Check A0 x B1
  tRa = boxA.box_vSize(2) * mRAbs[2][1] + boxA.box_vSize(3) * mRAbs[1][1];
  tRb = boxB.box_vSize(1) * mRAbs[0][2] + boxB.box_vSize(3) * mRAbs[0][0];
  tT = Abs(vOffA[2] * mR[1][1] - vOffA[1] * mR[2][1]);
  if (tT > tRa + tRb) return false;
  
  // Check A0 x B2
  tRa = boxA.box_vSize(2) * mRAbs[2][2] + boxA.box_vSize(3) * mRAbs[1][2];
  tRb = boxB.box_vSize(1) * mRAbs[0][1] + boxB.box_vSize(2) * mRAbs[0][0];
  tT = Abs(vOffA[2] * mR[1][2] - vOffA[1] * mR[2][2]);
  if (tT > tRa + tRb) return false;
  
  // Check A1 x B0
  tRa = boxA.box_vSize(1) * mRAbs[2][0] + boxA.box_vSize(3) * mRAbs[0][0];
  tRb = boxB.box_vSize(2) * mRAbs[1][2] + boxB.box_vSize(3) * mRAbs[1][1];
  tT = Abs(vOffA[0] * mR[2][0] - vOffA[2] * mR[0][0]);
  if (tT > tRa + tRb) return false;
  
  // Check A1 x B1
  tRa = boxA.box_vSize(1) * mRAbs[2][1] + boxA.box_vSize(3) * mRAbs[0][1];
  tRb = boxB.box_vSize(1) * mRAbs[1][2] + boxB.box_vSize(3) * mRAbs[1][0];
  tT = Abs(vOffA[0] * mR[2][1] - vOffA[2] * mR[0][1]);
  if (tT > tRa + tRb) return false;
  
  // Check A1 x B2
  tRa = boxA.box_vSize(1) * mRAbs[2][2] + boxA.box_vSize(3) * mRAbs[0][2];
  tRb = boxB.box_vSize(1) * mRAbs[1][1] + boxB.box_vSize(2) * mRAbs[1][0];
  tT = Abs(vOffA[0] * mR[2][2] - vOffA[2] * mR[0][2]);
  if (tT > tRa + tRb) return false;
  
  // Check A2 x B0
  tRa = boxA.box_vSize(1) * mRAbs[1][0] + boxA.box_vSize(2) * mRAbs[0][0];
  tRb = boxB.box_vSize(2) * mRAbs[2][2] + boxB.box_vSize(3) * mRAbs[2][1];
  tT = Abs(vOffA[1] * mR[0][0] - vOffA[0] * mR[1][0]);
  if (tT > tRa + tRb) return false;
  
  // Check A2 x B1
  tRa = boxA.box_vSize(1) * mRAbs[1][1] + boxA.box_vSize(2) * mRAbs[0][1];
  tRb = boxB.box_vSize(1) * mRAbs[2][2] + boxB.box_vSize(3) * mRAbs[2][0];
  tT = Abs(vOffA[1] * mR[0][1] - vOffA[0] * mR[1][1]);
  if (tT > tRa + tRb) return false;
  
  // Check A2 x B2
  tRa = boxA.box_vSize(1) * mRAbs[1][2] + boxA.box_vSize(2) * mRAbs[0][2];
  tRb = boxB.box_vSize(1) * mRAbs[2][1] + boxB.box_vSize(2) * mRAbs[2][0];
  tT = Abs(vOffA[1] * mR[0][2] - vOffA[0] * mR[1][2]);
  if (tT > tRa + tRb) return false;

  return true;
};

// Helper functions for converting between FLOAT and DOUBLE bounding box
constexpr DOUBLEobbox3D FLOATtoDOUBLE(const FLOATobbox3D &boxf) {
  return DOUBLEobbox3D( 
    FLOATtoDOUBLE(boxf.GetCenter()),
    FLOATtoDOUBLE(boxf.GetAxisRow(1)),
    FLOATtoDOUBLE(boxf.GetAxisRow(2)),
    FLOATtoDOUBLE(boxf.GetAxisRow(3)),
    FLOATtoDOUBLE(boxf.GetSize())
  );
};

constexpr FLOATobbox3D DOUBLEtoFLOAT(const DOUBLEobbox3D &boxd) {
  return FLOATobbox3D(
    DOUBLEtoFLOAT(boxd.GetCenter()),
    DOUBLEtoFLOAT(boxd.GetAxisRow(1)),
    DOUBLEtoFLOAT(boxd.GetAxisRow(2)),
    DOUBLEtoFLOAT(boxd.GetAxisRow(3)),
    DOUBLEtoFLOAT(boxd.GetSize())
  );
};

#endif  /* include-once check. */
