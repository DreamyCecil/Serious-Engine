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

#ifndef SE_INCL_MATRIX_H
#define SE_INCL_MATRIX_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

// Template class for a 3D rotation matrix for an arbitrary underlying type
template<class Type>
class [[nodiscard]] Matrix3D
{
protected:
  // [Cecil] Diagonal (forward-facing) by default
  Type matrix[3][3] = {
    { 1, 0, 0 },
    { 0, 1, 0 },
    { 0, 0, 1 },
  };

public:
  // Default constructor
  constexpr Matrix3D() = default;

  // Constructor for setting the entire matrix to some number
  constexpr Matrix3D(Type x) {
    matrix[0][0] = matrix[0][1] = matrix[0][2] =
    matrix[1][0] = matrix[1][1] = matrix[1][2] =
    matrix[2][0] = matrix[2][1] = matrix[2][2] = x;
  };

  // Reference matrix member by it's 1-based row and column indices (i.e. 1-3, not 0-2)
  constexpr       Type &operator()(size_t iRow, size_t iColumn)       { return matrix[iRow - 1][iColumn - 1]; };
  constexpr const Type &operator()(size_t iRow, size_t iColumn) const { return matrix[iRow - 1][iColumn - 1]; };

  /* Set matrix main diagonal. */
  constexpr void Diagonal(Type x);
  constexpr void Diagonal(const Vector<Type, 3> &v);

  // get main vectors of matrix
  constexpr Vector<Type, 3> GetRow(size_t iRow) const;
  constexpr Vector<Type, 3> GetColumn(size_t iColumn) const;

public:
  // Make a transposed matrix
  constexpr Matrix3D<Type> operator!(void) const { return Matrix3D<Type>() != *this; };
  constexpr Matrix3D<Type> &operator!=(const Matrix3D<Type> &matrix2);

  // Mathematical operations with matrices
  constexpr Matrix3D<Type> operator+(const Matrix3D<Type> &matrix2) const;
  constexpr Matrix3D<Type> &operator+=(const Matrix3D<Type> &matrix2);
  constexpr Matrix3D<Type> operator-(const Matrix3D<Type> &matrix2) const;
  constexpr Matrix3D<Type> &operator-=(const Matrix3D<Type> &matrix2);
  constexpr Matrix3D<Type> operator*(const Matrix3D<Type> &matrix2) const;
  constexpr Matrix3D<Type> &operator*=(const Matrix3D<Type> &matrix2);

  // Mathematical operations with scalars
  constexpr Matrix3D<Type> operator*(Type tMul) const;
  constexpr Matrix3D<Type> &operator*=(Type tMul);
  constexpr Matrix3D<Type> operator/(Type tMul) const;
  constexpr Matrix3D<Type> &operator/=(Type tMul);

  // Stream operations
  friend __forceinline CTStream &operator>>(CTStream &strm, Matrix3D<Type> &matrix) {
    strm.Read_t(&matrix, sizeof(matrix));
    return strm;
  };

  friend __forceinline CTStream &operator<<(CTStream &strm, const Matrix3D<Type> &matrix) {
    strm.Write_t(&matrix, sizeof(matrix));
    return strm;
  };
};

// [Cecil] Sanity checks
static_assert(sizeof(FLOATmatrix3D) == 36);
static_assert(sizeof(DOUBLEmatrix3D) == 72);

// Set matrix main diagonal
template<class Type>
constexpr void Matrix3D<Type>::Diagonal(Type x) {
  // Set non-diagonals to 0
  matrix[0][1] = matrix[1][0] =
  matrix[0][2] = matrix[2][0] =
  matrix[1][2] = matrix[2][1] = Type(0);

  // Set the main diagonal to the number
  matrix[0][0] = matrix[1][1] = matrix[2][2] = x;
};

template<class Type>
constexpr void Matrix3D<Type>::Diagonal(const Vector<Type, 3> &v) {
  // Set non-diagonals to 0
  matrix[0][1] = matrix[1][0] =
  matrix[0][2] = matrix[2][0] =
  matrix[1][2] = matrix[2][1] = Type(0);

  // Set the main diagonal to the vector numbers
  matrix[0][0] = v(1);
  matrix[1][1] = v(2);
  matrix[2][2] = v(3);
};

template<class Type>
constexpr Vector<Type, 3> Matrix3D<Type>::GetRow(size_t iRow) const {
  return Vector<Type, 3>(
    matrix[iRow - 1][0],
    matrix[iRow - 1][1],
    matrix[iRow - 1][2]
  );
};

template<class Type>
constexpr Vector<Type, 3> Matrix3D<Type>::GetColumn(size_t iColumn) const {
  return Vector<Type, 3>(
    matrix[0][iColumn - 1],
    matrix[1][iColumn - 1],
    matrix[2][iColumn - 1]
  );
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator!=(const Matrix3D<Type> &matrix2) {
  (*this)(1, 1) = matrix2(1, 1); (*this)(1, 2) = matrix2(2, 1); (*this)(1, 3) = matrix2(3, 1);
  (*this)(2, 1) = matrix2(1, 2); (*this)(2, 2) = matrix2(2, 2); (*this)(2, 3) = matrix2(3, 2);
  (*this)(3, 1) = matrix2(1, 3); (*this)(3, 2) = matrix2(2, 3); (*this)(3, 3) = matrix2(3, 3);
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator+=(const Matrix3D<Type> &matrix2) {
  (*this)(1, 1) += matrix2(1, 1); (*this)(1, 2) += matrix2(1, 2); (*this)(1, 3) += matrix2(1, 3);
  (*this)(2, 1) += matrix2(2, 1); (*this)(2, 2) += matrix2(2, 2); (*this)(2, 3) += matrix2(2, 3);
  (*this)(3, 1) += matrix2(3, 1); (*this)(3, 2) += matrix2(3, 2); (*this)(3, 3) += matrix2(3, 3);
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> Matrix3D<Type>::operator+(const Matrix3D<Type> &matrix2) const {
  return Matrix3D<Type>(*this) += matrix2;
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator-=(const Matrix3D<Type> &matrix2) {
  (*this)(1, 1) -= matrix2(1, 1); (*this)(1, 2) -= matrix2(1, 2); (*this)(1, 3) -= matrix2(1, 3);
  (*this)(2, 1) -= matrix2(2, 1); (*this)(2, 2) -= matrix2(2, 2); (*this)(2, 3) -= matrix2(2, 3);
  (*this)(3, 1) -= matrix2(3, 1); (*this)(3, 2) -= matrix2(3, 2); (*this)(3, 3) -= matrix2(3, 3);
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> Matrix3D<Type>::operator-(const Matrix3D<Type> &matrix2) const {
  return Matrix3D<Type>(*this) -= matrix2;
};


// Multiplication of two square matrices of same dimensions
//
// Dimensions: A(n,k), B(k,p), C(n,p)
// Formula: C=AxB --> Cij=Sum(s=1..k)(Ais*Bsj)
template<class Type>
constexpr Matrix3D<Type> Matrix3D<Type>::operator*(const Matrix3D<Type> &matrix2) const {
  Matrix3D<Type> result;
  result(1, 1) = (*this)(1, 1) * matrix2(1, 1) + (*this)(1, 2) * matrix2(2, 1) + (*this)(1, 3) * matrix2(3, 1);
  result(1, 2) = (*this)(1, 1) * matrix2(1, 2) + (*this)(1, 2) * matrix2(2, 2) + (*this)(1, 3) * matrix2(3, 2);
  result(1, 3) = (*this)(1, 1) * matrix2(1, 3) + (*this)(1, 2) * matrix2(2, 3) + (*this)(1, 3) * matrix2(3, 3);
  result(2, 1) = (*this)(2, 1) * matrix2(1, 1) + (*this)(2, 2) * matrix2(2, 1) + (*this)(2, 3) * matrix2(3, 1);
  result(2, 2) = (*this)(2, 1) * matrix2(1, 2) + (*this)(2, 2) * matrix2(2, 2) + (*this)(2, 3) * matrix2(3, 2);
  result(2, 3) = (*this)(2, 1) * matrix2(1, 3) + (*this)(2, 2) * matrix2(2, 3) + (*this)(2, 3) * matrix2(3, 3);
  result(3, 1) = (*this)(3, 1) * matrix2(1, 1) + (*this)(3, 2) * matrix2(2, 1) + (*this)(3, 3) * matrix2(3, 1);
  result(3, 2) = (*this)(3, 1) * matrix2(1, 2) + (*this)(3, 2) * matrix2(2, 2) + (*this)(3, 3) * matrix2(3, 2);
  result(3, 3) = (*this)(3, 1) * matrix2(1, 3) + (*this)(3, 2) * matrix2(2, 3) + (*this)(3, 3) * matrix2(3, 3);
  return result;
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator*=(const Matrix3D<Type> &matrix2) {
  *this = *this * matrix2;
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator*=(Type tMul) {
  (*this)(1, 1) *= tMul; (*this)(1, 2) *= tMul; (*this)(1, 3) *= tMul;
  (*this)(2, 1) *= tMul; (*this)(2, 2) *= tMul; (*this)(2, 3) *= tMul;
  (*this)(3, 1) *= tMul; (*this)(3, 2) *= tMul; (*this)(3, 3) *= tMul;
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> Matrix3D<Type>::operator*(Type tMul) const {
  return Matrix3D<Type>(*this)*=tMul;
};

template<class Type>
constexpr Matrix3D<Type> &Matrix3D<Type>::operator/=(Type tDiv) {
  // Multiply with reciprocal
  *this *= (Type(1) / tDiv);
  return *this;
};

template<class Type>
constexpr Matrix3D<Type> Matrix3D<Type>::operator/(Type tDiv) const {
  // Multiply with reciprocal
  return Matrix3D<Type>(*this) *= (Type(1) / tDiv);
};

// Helper functions for converting between FLOAT and DOUBLE matrices
constexpr DOUBLEmatrix3D FLOATtoDOUBLE(const FLOATmatrix3D &mf) {
  DOUBLEmatrix3D m;
  m(1, 1) = FLOATtoDOUBLE(mf(1, 1)); m(1, 2) = FLOATtoDOUBLE(mf(1, 2)); m(1, 3) = FLOATtoDOUBLE(mf(1, 3));
  m(2, 1) = FLOATtoDOUBLE(mf(2, 1)); m(2, 2) = FLOATtoDOUBLE(mf(2, 2)); m(2, 3) = FLOATtoDOUBLE(mf(2, 3));
  m(3, 1) = FLOATtoDOUBLE(mf(3, 1)); m(3, 2) = FLOATtoDOUBLE(mf(3, 2)); m(3, 3) = FLOATtoDOUBLE(mf(3, 3));
  return m;
};

constexpr FLOATmatrix3D DOUBLEtoFLOAT(const DOUBLEmatrix3D &md) {
  FLOATmatrix3D m;
  m(1, 1) = DOUBLEtoFLOAT(md(1, 1)); m(1, 2) = DOUBLEtoFLOAT(md(1, 2)); m(1, 3) = DOUBLEtoFLOAT(md(1, 3));
  m(2, 1) = DOUBLEtoFLOAT(md(2, 1)); m(2, 2) = DOUBLEtoFLOAT(md(2, 2)); m(2, 3) = DOUBLEtoFLOAT(md(2, 3));
  m(3, 1) = DOUBLEtoFLOAT(md(3, 1)); m(3, 2) = DOUBLEtoFLOAT(md(3, 2)); m(3, 3) = DOUBLEtoFLOAT(md(3, 3));
  return m;
};

#endif  /* include-once check. */
