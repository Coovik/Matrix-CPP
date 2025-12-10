#include <gtest/gtest.h>

#include "s21_matrix_oop.h"

TEST(MatrixConstructor, Default) {
  S21Matrix m;
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 3);
}

TEST(MatrixConstructor, Param) {
  S21Matrix m(2, 4);
  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 4);
}

TEST(MatrixConstructor, CopyConstructor) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  S21Matrix m2(m1);
  EXPECT_EQ(m2.GetRows(), 2);
  EXPECT_EQ(m2.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m2(0, 0), 1);
  EXPECT_DOUBLE_EQ(m2(0, 1), 2);
  EXPECT_DOUBLE_EQ(m2(1, 0), 3);
  EXPECT_DOUBLE_EQ(m2(1, 1), 4);
  m1(0, 0) = 100;
  EXPECT_DOUBLE_EQ(m2(0, 0), 1);
}

TEST(MatrixConstructor, MoveConstructor) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 5;
  m1(0, 1) = 6;
  m1(1, 0) = 7;
  m1(1, 1) = 8;
  S21Matrix m2(std::move(m1));
  EXPECT_EQ(m2.GetRows(), 2);
  EXPECT_EQ(m2.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m2(0, 0), 5);
  EXPECT_DOUBLE_EQ(m2(0, 1), 6);
  EXPECT_DOUBLE_EQ(m2(1, 0), 7);
  EXPECT_DOUBLE_EQ(m2(1, 1), 8);
  EXPECT_EQ(m1.GetRows(), 0);
  EXPECT_EQ(m1.GetCols(), 0);
}

TEST(MatrixConstructor, CopyAssignment) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 10;
  m1(0, 1) = 20;
  m1(1, 0) = 30;
  m1(1, 1) = 40;
  S21Matrix m2;
  m2 = m1;
  EXPECT_EQ(m2.GetRows(), 2);
  EXPECT_EQ(m2.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m2(0, 0), 10);
  EXPECT_DOUBLE_EQ(m2(0, 1), 20);
  EXPECT_DOUBLE_EQ(m2(1, 0), 30);
  EXPECT_DOUBLE_EQ(m2(1, 1), 40);
  m1(0, 0) = 99;
  EXPECT_DOUBLE_EQ(m2(0, 0), 10);
}

TEST(MatrixConstructor, MoveAssignment) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 11;
  m1(0, 1) = 22;
  m1(1, 0) = 33;
  m1(1, 1) = 44;
  S21Matrix m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.GetRows(), 2);
  EXPECT_EQ(m2.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m2(0, 0), 11);
  EXPECT_DOUBLE_EQ(m2(0, 1), 22);
  EXPECT_DOUBLE_EQ(m2(1, 0), 33);
  EXPECT_DOUBLE_EQ(m2(1, 1), 44);
  EXPECT_EQ(m1.GetRows(), 0);
  EXPECT_EQ(m1.GetCols(), 0);
}

TEST(MatrixEqMatrix, EqualMatrices) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;
  m2(0, 0) = 1.0;
  m2(0, 1) = 2.0;
  m2(1, 0) = 3.0;
  m2(1, 1) = 4.0;
  EXPECT_TRUE(m1.EqMatrix(m2));
  EXPECT_TRUE(m2.EqMatrix(m1));
}

TEST(MatrixEqMatrix, DifferentSize) {
  S21Matrix m1(2, 2), m2(3, 2);
  EXPECT_FALSE(m1.EqMatrix(m2));
  EXPECT_FALSE(m2.EqMatrix(m1));
}

TEST(MatrixEqMatrix, DifferentValues) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;
  m2(0, 0) = 1.0;
  m2(0, 1) = 2.0;
  m2(1, 0) = 3.0;
  m2(1, 1) = 5.0;
  EXPECT_FALSE(m1.EqMatrix(m2));
  EXPECT_FALSE(m2.EqMatrix(m1));
}

TEST(MatrixEqMatrix, SelfEquality) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;
  EXPECT_TRUE(m1.EqMatrix(m1));
}

TEST(MatrixEqMatrix, AfterChange) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;
  m2 = m1;
  EXPECT_TRUE(m1.EqMatrix(m2));
  m2(1, 1) = 100.0;
  EXPECT_FALSE(m1.EqMatrix(m2));
}

TEST(MatrixBasic, SumMatrix) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 5;
  m2(0, 1) = 6;
  m2(1, 0) = 7;
  m2(1, 1) = 8;
  m1.SumMatrix(m2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 6);
  EXPECT_DOUBLE_EQ(m1(0, 1), 8);
  EXPECT_DOUBLE_EQ(m1(1, 0), 10);
  EXPECT_DOUBLE_EQ(m1(1, 1), 12);
}

TEST(MatrixBasic, MulNumber) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m.MulNumber(2.5);
  EXPECT_DOUBLE_EQ(m(0, 0), 2.5);
  EXPECT_DOUBLE_EQ(m(0, 1), 5.0);
  EXPECT_DOUBLE_EQ(m(1, 0), 7.5);
  EXPECT_DOUBLE_EQ(m(1, 1), 10.0);
}

TEST(MatrixBasic, SubMatrix) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 5;
  m1(0, 1) = 7;
  m1(1, 0) = 9;
  m1(1, 1) = 11;
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 4;
  m1.SubMatrix(m2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 4);
  EXPECT_DOUBLE_EQ(m1(0, 1), 5);
  EXPECT_DOUBLE_EQ(m1(1, 0), 6);
  EXPECT_DOUBLE_EQ(m1(1, 1), 7);
}

TEST(MatrixBasic, SubMatrixWithZeros) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 0;
  m1(0, 1) = 0;
  m1(1, 0) = 0;
  m1(1, 1) = 0;
  m2(0, 0) = 1;
  m2(0, 1) = -1;
  m2(1, 0) = 2;
  m2(1, 1) = -2;
  m1.SubMatrix(m2);
  EXPECT_DOUBLE_EQ(m1(0, 0), -1);
  EXPECT_DOUBLE_EQ(m1(0, 1), 1);
  EXPECT_DOUBLE_EQ(m1(1, 0), -2);
  EXPECT_DOUBLE_EQ(m1(1, 1), 2);
}

TEST(MatrixBasic, SubMatrixNegative) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = -5;
  m1(0, 1) = -7;
  m1(1, 0) = -9;
  m1(1, 1) = -11;
  m2(0, 0) = -1;
  m2(0, 1) = -2;
  m2(1, 0) = -3;
  m2(1, 1) = -4;
  m1.SubMatrix(m2);
  EXPECT_DOUBLE_EQ(m1(0, 0), -4);
  EXPECT_DOUBLE_EQ(m1(0, 1), -5);
  EXPECT_DOUBLE_EQ(m1(1, 0), -6);
  EXPECT_DOUBLE_EQ(m1(1, 1), -7);
}

TEST(MatrixBasic, MulMatrix) {
  S21Matrix m1(2, 3), m2(3, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;

  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 10;
  m2(2, 0) = 11;
  m2(2, 1) = 12;
  m1.MulMatrix(m2);
  EXPECT_DOUBLE_EQ(m1.GetRows(), 2);
  EXPECT_DOUBLE_EQ(m1.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 58);
  EXPECT_DOUBLE_EQ(m1(0, 1), 64);
  EXPECT_DOUBLE_EQ(m1(1, 0), 139);
  EXPECT_DOUBLE_EQ(m1(1, 1), 154);
}

TEST(MatrixBasic, MulMatrixIdentity) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix id(2, 2);
  id(0, 0) = 1;
  id(0, 1) = 0;
  id(1, 0) = 0;
  id(1, 1) = 1;
  m.MulMatrix(id);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
}

TEST(MatrixBasic, MulMatrixZero) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix zero(2, 2);
  zero(0, 0) = 0;
  zero(0, 1) = 0;
  zero(1, 0) = 0;
  zero(1, 1) = 0;
  m.MulMatrix(zero);
  EXPECT_DOUBLE_EQ(m(0, 0), 0);
  EXPECT_DOUBLE_EQ(m(0, 1), 0);
  EXPECT_DOUBLE_EQ(m(1, 0), 0);
  EXPECT_DOUBLE_EQ(m(1, 1), 0);
}

TEST(MatrixTranspose, TransposeSquare) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix t = m.Transpose();
  EXPECT_EQ(t.GetRows(), 2);
  EXPECT_EQ(t.GetCols(), 2);
  EXPECT_DOUBLE_EQ(t(0, 0), 1);
  EXPECT_DOUBLE_EQ(t(0, 1), 3);
  EXPECT_DOUBLE_EQ(t(1, 0), 2);
  EXPECT_DOUBLE_EQ(t(1, 1), 4);
}

TEST(MatrixTranspose, TransposeRect) {
  S21Matrix m(2, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;
  S21Matrix t = m.Transpose();
  EXPECT_EQ(t.GetRows(), 3);
  EXPECT_EQ(t.GetCols(), 2);
  EXPECT_DOUBLE_EQ(t(0, 0), 1);
  EXPECT_DOUBLE_EQ(t(1, 0), 2);
  EXPECT_DOUBLE_EQ(t(2, 0), 3);
  EXPECT_DOUBLE_EQ(t(0, 1), 4);
  EXPECT_DOUBLE_EQ(t(1, 1), 5);
  EXPECT_DOUBLE_EQ(t(2, 1), 6);
}

TEST(MatrixTranspose, TransposeTwice) {
  S21Matrix m(2, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;
  S21Matrix t = m.Transpose().Transpose();
  EXPECT_EQ(t.GetRows(), 2);
  EXPECT_EQ(t.GetCols(), 3);
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_DOUBLE_EQ(t(i, j), m(i, j));
}

TEST(MatrixTranspose, TransposeIdentity) {
  S21Matrix id(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) id(i, j) = (i == j) ? 1 : 0;
  S21Matrix t = id.Transpose();
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_DOUBLE_EQ(t(i, j), id(i, j));
}

TEST(MatrixTranspose, TransposeZero) {
  S21Matrix zero(2, 4);
  S21Matrix t = zero.Transpose();
  EXPECT_EQ(t.GetRows(), 4);
  EXPECT_EQ(t.GetCols(), 2);
  for (int i = 0; i < t.GetRows(); ++i)
    for (int j = 0; j < t.GetCols(); ++j) EXPECT_DOUBLE_EQ(t(i, j), 0);
}

TEST(MatrixComplements, Complements1x1) {
  S21Matrix m(1, 1);
  m(0, 0) = 42;
  S21Matrix c = m.CalcComplements();
  EXPECT_EQ(c.GetRows(), 1);
  EXPECT_EQ(c.GetCols(), 1);
  EXPECT_DOUBLE_EQ(c(0, 0), 1.0);
}

TEST(MatrixComplements, Complements2x2) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix c = m.CalcComplements();
  EXPECT_EQ(c.GetRows(), 2);
  EXPECT_EQ(c.GetCols(), 2);
  EXPECT_DOUBLE_EQ(c(0, 0), 4);
  EXPECT_DOUBLE_EQ(c(0, 1), -3);
  EXPECT_DOUBLE_EQ(c(1, 0), -2);
  EXPECT_DOUBLE_EQ(c(1, 1), 1);
}

TEST(MatrixComplements, Complements3x3) {
  S21Matrix m(3, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 0;
  m(1, 1) = 4;
  m(1, 2) = 2;
  m(2, 0) = 5;
  m(2, 1) = 2;
  m(2, 2) = 1;
  S21Matrix c = m.CalcComplements();
  EXPECT_EQ(c.GetRows(), 3);
  EXPECT_EQ(c.GetCols(), 3);
  EXPECT_DOUBLE_EQ(c(0, 0), 0);
  EXPECT_DOUBLE_EQ(c(0, 1), 10);
  EXPECT_DOUBLE_EQ(c(0, 2), -20);
  EXPECT_DOUBLE_EQ(c(1, 0), 4);
  EXPECT_DOUBLE_EQ(c(1, 1), -14);
  EXPECT_DOUBLE_EQ(c(1, 2), 8);
  EXPECT_DOUBLE_EQ(c(2, 0), -8);
  EXPECT_DOUBLE_EQ(c(2, 1), -2);
  EXPECT_DOUBLE_EQ(c(2, 2), 4);
}

TEST(MatrixDeterminant, Determinant) {
  S21Matrix m(3, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;
  m(2, 0) = 7;
  m(2, 1) = 8;
  m(2, 2) = 9;
  EXPECT_DOUBLE_EQ(m.Determinant(), 0);
}

TEST(MatrixDeterminant, Determinant1x1) {
  S21Matrix m(1, 1);
  m(0, 0) = 7.5;
  EXPECT_DOUBLE_EQ(m.Determinant(), 7.5);
}

TEST(MatrixDeterminant, Determinant2x2) {
  S21Matrix m(2, 2);
  m(0, 0) = 3;
  m(0, 1) = 8;
  m(1, 0) = 4;
  m(1, 1) = 6;
  EXPECT_DOUBLE_EQ(m.Determinant(), 3 * 6 - 8 * 4);
}

TEST(MatrixDeterminant, Determinant2x2Zero) {
  S21Matrix m(2, 2);
  m(0, 0) = 0;
  m(0, 1) = 0;
  m(1, 0) = 0;
  m(1, 1) = 0;
  EXPECT_DOUBLE_EQ(m.Determinant(), 0);
}

TEST(MatrixDeterminant, Determinant2x2Negative) {
  S21Matrix m(2, 2);
  m(0, 0) = -1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = -4;
  EXPECT_DOUBLE_EQ(m.Determinant(), (-1) * (-4) - 2 * 3);
}

TEST(MatrixDeterminant, Determinant3x3Identity) {
  S21Matrix m(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) m(i, j) = (i == j) ? 1 : 0;
  EXPECT_DOUBLE_EQ(m.Determinant(), 1);
}

TEST(MatrixDeterminant, Determinant3x3Zero) {
  S21Matrix m(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) m(i, j) = 0;
  EXPECT_DOUBLE_EQ(m.Determinant(), 0);
}

TEST(MatrixInverse, Inverse) {
  S21Matrix m(2, 2);
  m(0, 0) = 4;
  m(0, 1) = 7;
  m(1, 0) = 2;
  m(1, 1) = 6;
  S21Matrix inv = m.InverseMatrix();
  EXPECT_NEAR(inv(0, 0), 0.6, 1e-6);
  EXPECT_NEAR(inv(0, 1), -0.7, 1e-6);
  EXPECT_NEAR(inv(1, 0), -0.2, 1e-6);
  EXPECT_NEAR(inv(1, 1), 0.4, 1e-6);
}

TEST(MatrixInverse, Inverse1x1) {
  S21Matrix m(1, 1);
  m(0, 0) = 2.0;
  S21Matrix inv = m.InverseMatrix();
  EXPECT_EQ(inv.GetRows(), 1);
  EXPECT_EQ(inv.GetCols(), 1);
  EXPECT_DOUBLE_EQ(inv(0, 0), 0.5);
}

TEST(MatrixInverse, Inverse2x2Negative) {
  S21Matrix m(2, 2);
  m(0, 0) = -2;
  m(0, 1) = -1;
  m(1, 0) = -1;
  m(1, 1) = -1;
  S21Matrix inv = m.InverseMatrix();
  EXPECT_NEAR(inv(0, 0), -1.0, 1e-6);
  EXPECT_NEAR(inv(0, 1), 1.0, 1e-6);
  EXPECT_NEAR(inv(1, 0), 1.0, 1e-6);
  EXPECT_NEAR(inv(1, 1), -2.0, 1e-6);
}

TEST(MatrixInverse, Inverse2x2Fractional) {
  S21Matrix m(2, 2);
  m(0, 0) = 0.5;
  m(0, 1) = 1.5;
  m(1, 0) = 2.0;
  m(1, 1) = 4.0;
  S21Matrix inv = m.InverseMatrix();
  EXPECT_NEAR(inv(0, 0), -4.0, 1e-6);
  EXPECT_NEAR(inv(0, 1), 1.5, 1e-6);
  EXPECT_NEAR(inv(1, 0), 2.0, 1e-6);
  EXPECT_NEAR(inv(1, 1), -0.5, 1e-6);
}

TEST(MatrixInverse, Inverse3x3Identity) {
  S21Matrix m(3, 3);
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) m(i, j) = (i == j) ? 1 : 0;
  S21Matrix inv = m.InverseMatrix();
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 3; ++j) EXPECT_DOUBLE_EQ(inv(i, j), m(i, j));
}

TEST(MatrixInverse, InverseProductIsIdentity) {
  S21Matrix m(2, 2);
  m(0, 0) = 2;
  m(0, 1) = 3;
  m(1, 0) = 1;
  m(1, 1) = 2;
  S21Matrix inv = m.InverseMatrix();
  S21Matrix prod = m * inv;
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      EXPECT_NEAR(prod(i, j), (i == j) ? 1.0 : 0.0, 1e-6);
}

TEST(MatrixExceptions, SumMatrixDifferentSize) {
  S21Matrix m1(2, 2), m2(3, 2);
  EXPECT_THROW(m1.SumMatrix(m2), std::invalid_argument);
}

TEST(MatrixExceptions, SubMatrixDifferentSize) {
  S21Matrix m1(2, 2), m2(2, 3);
  EXPECT_THROW(m1.SubMatrix(m2), std::invalid_argument);
}

TEST(MatrixExceptions, MulMatrixWrongShape) {
  S21Matrix m1(2, 3), m2(2, 2);
  EXPECT_THROW(m1.MulMatrix(m2), std::invalid_argument);
}

TEST(MatrixExceptions, CalcComplementsNotSquare) {
  S21Matrix m(2, 3);
  EXPECT_THROW(m.CalcComplements(), std::invalid_argument);
}

TEST(MatrixExceptions, DeterminantNotSquare) {
  S21Matrix m(2, 3);
  EXPECT_THROW(m.Determinant(), std::invalid_argument);
}

TEST(MatrixExceptions, InverseMatrixNotSquare) {
  S21Matrix m(2, 3);
  EXPECT_THROW(m.InverseMatrix(), std::invalid_argument);
}

TEST(MatrixExceptions, InverseMatrixZeroDet) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 2;
  m(1, 1) = 4;
  EXPECT_THROW(m.InverseMatrix(), std::invalid_argument);
}

TEST(MatrixOperators, PlusBasic) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 5;
  m2(0, 1) = 6;
  m2(1, 0) = 7;
  m2(1, 1) = 8;
  S21Matrix res = m1 + m2;
  EXPECT_DOUBLE_EQ(res(0, 0), 6);
  EXPECT_DOUBLE_EQ(res(0, 1), 8);
  EXPECT_DOUBLE_EQ(res(1, 0), 10);
  EXPECT_DOUBLE_EQ(res(1, 1), 12);
}

TEST(MatrixOperators, PlusSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix res = m + m;
  EXPECT_DOUBLE_EQ(res(0, 0), 2);
  EXPECT_DOUBLE_EQ(res(0, 1), 4);
  EXPECT_DOUBLE_EQ(res(1, 0), 6);
  EXPECT_DOUBLE_EQ(res(1, 1), 8);
}

TEST(MatrixOperators, MinusBasic) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 5;
  m1(0, 1) = 7;
  m1(1, 0) = 9;
  m1(1, 1) = 11;
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 4;
  S21Matrix res = m1 - m2;
  EXPECT_DOUBLE_EQ(res(0, 0), 4);
  EXPECT_DOUBLE_EQ(res(0, 1), 5);
  EXPECT_DOUBLE_EQ(res(1, 0), 6);
  EXPECT_DOUBLE_EQ(res(1, 1), 7);
}

TEST(MatrixOperators, MinusSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix res = m - m;
  EXPECT_DOUBLE_EQ(res(0, 0), 0);
  EXPECT_DOUBLE_EQ(res(0, 1), 0);
  EXPECT_DOUBLE_EQ(res(1, 0), 0);
  EXPECT_DOUBLE_EQ(res(1, 1), 0);
}

TEST(MatrixOperators, MulMatrixBasic) {
  S21Matrix m1(2, 3), m2(3, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;
  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 10;
  m2(2, 0) = 11;
  m2(2, 1) = 12;
  S21Matrix res = m1 * m2;
  EXPECT_DOUBLE_EQ(res(0, 0), 58);
  EXPECT_DOUBLE_EQ(res(0, 1), 64);
  EXPECT_DOUBLE_EQ(res(1, 0), 139);
  EXPECT_DOUBLE_EQ(res(1, 1), 154);
}

TEST(MatrixOperators, MulMatrixSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix res = m * m;
  EXPECT_DOUBLE_EQ(res(0, 0), 7);
  EXPECT_DOUBLE_EQ(res(0, 1), 10);
  EXPECT_DOUBLE_EQ(res(1, 0), 15);
  EXPECT_DOUBLE_EQ(res(1, 1), 22);
}

TEST(MatrixOperators, MulNumberRight) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix res = m * 2.0;
  EXPECT_DOUBLE_EQ(res(0, 0), 2);
  EXPECT_DOUBLE_EQ(res(0, 1), 4);
  EXPECT_DOUBLE_EQ(res(1, 0), 6);
  EXPECT_DOUBLE_EQ(res(1, 1), 8);
}

TEST(MatrixOperators, MulNumberLeft) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  S21Matrix res = 3.0 * m;
  EXPECT_DOUBLE_EQ(res(0, 0), 3);
  EXPECT_DOUBLE_EQ(res(0, 1), 6);
  EXPECT_DOUBLE_EQ(res(1, 0), 9);
  EXPECT_DOUBLE_EQ(res(1, 1), 12);
}

TEST(MatrixOperators, EqualBasic) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 4;
  EXPECT_TRUE(m1 == m2);
}

TEST(MatrixOperators, EqualSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  EXPECT_TRUE(m == m);
}

TEST(MatrixOperators, NotEqual) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 5;
  EXPECT_FALSE(m1 == m2);
}

TEST(MatrixOperators, AssignmentBasic) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  S21Matrix m2;
  m2 = m1;
  EXPECT_TRUE(m1 == m2);
  m1(0, 0) = 100;
  EXPECT_DOUBLE_EQ(m2(0, 0), 1);
}

TEST(MatrixOperators, AssignmentSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m = m;
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
}

TEST(MatrixOperators, AssignmentMoveTemporary) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  S21Matrix m2;
  m2 = S21Matrix(m1);
  EXPECT_TRUE(m2 == m1);
}

TEST(MatrixOperators, AssignmentMoveStdMove) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 5;
  m1(0, 1) = 6;
  m1(1, 0) = 7;
  m1(1, 1) = 8;
  S21Matrix m2;
  m2 = std::move(m1);
  EXPECT_EQ(m2.GetRows(), 2);
  EXPECT_EQ(m2.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m2(0, 0), 5);
  EXPECT_DOUBLE_EQ(m2(0, 1), 6);
  EXPECT_DOUBLE_EQ(m2(1, 0), 7);
  EXPECT_DOUBLE_EQ(m2(1, 1), 8);
  EXPECT_EQ(m1.GetRows(), 0);
  EXPECT_EQ(m1.GetCols(), 0);
}

TEST(MatrixOperators, PlusEqualBasic) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 5;
  m2(0, 1) = 6;
  m2(1, 0) = 7;
  m2(1, 1) = 8;
  m1 += m2;
  EXPECT_DOUBLE_EQ(m1(0, 0), 6);
  EXPECT_DOUBLE_EQ(m1(0, 1), 8);
  EXPECT_DOUBLE_EQ(m1(1, 0), 10);
  EXPECT_DOUBLE_EQ(m1(1, 1), 12);
}

TEST(MatrixOperators, PlusEqualSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m += m;
  EXPECT_DOUBLE_EQ(m(0, 0), 2);
  EXPECT_DOUBLE_EQ(m(0, 1), 4);
  EXPECT_DOUBLE_EQ(m(1, 0), 6);
  EXPECT_DOUBLE_EQ(m(1, 1), 8);
}

TEST(MatrixOperators, MinusEqualBasic) {
  S21Matrix m1(2, 2), m2(2, 2);
  m1(0, 0) = 5;
  m1(0, 1) = 7;
  m1(1, 0) = 9;
  m1(1, 1) = 11;
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 4;
  m1 -= m2;
  EXPECT_DOUBLE_EQ(m1(0, 0), 4);
  EXPECT_DOUBLE_EQ(m1(0, 1), 5);
  EXPECT_DOUBLE_EQ(m1(1, 0), 6);
  EXPECT_DOUBLE_EQ(m1(1, 1), 7);
}

TEST(MatrixOperators, MinusEqualSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m -= m;
  EXPECT_DOUBLE_EQ(m(0, 0), 0);
  EXPECT_DOUBLE_EQ(m(0, 1), 0);
  EXPECT_DOUBLE_EQ(m(1, 0), 0);
  EXPECT_DOUBLE_EQ(m(1, 1), 0);
}

TEST(MatrixOperators, MulEqualMatrix) {
  S21Matrix m1(2, 3), m2(3, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;
  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 10;
  m2(2, 0) = 11;
  m2(2, 1) = 12;
  m1 *= m2;
  EXPECT_DOUBLE_EQ(m1(0, 0), 58);
  EXPECT_DOUBLE_EQ(m1(0, 1), 64);
  EXPECT_DOUBLE_EQ(m1(1, 0), 139);
  EXPECT_DOUBLE_EQ(m1(1, 1), 154);
}

TEST(MatrixOperators, MulEqualNumber) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m *= 2.5;
  EXPECT_DOUBLE_EQ(m(0, 0), 2.5);
  EXPECT_DOUBLE_EQ(m(0, 1), 5.0);
  EXPECT_DOUBLE_EQ(m(1, 0), 7.5);
  EXPECT_DOUBLE_EQ(m(1, 1), 10.0);
}

TEST(MatrixOperators, MulEqualSelf) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m *= m;
  EXPECT_DOUBLE_EQ(m(0, 0), 7);
  EXPECT_DOUBLE_EQ(m(0, 1), 10);
  EXPECT_DOUBLE_EQ(m(1, 0), 15);
  EXPECT_DOUBLE_EQ(m(1, 1), 22);
}

TEST(MatrixOperators, OutOfRangeThrows) {
  S21Matrix m(2, 2);
  EXPECT_THROW(m(-1, 0), std::out_of_range);
  EXPECT_THROW(m(0, -1), std::out_of_range);
  EXPECT_THROW(m(2, 0), std::out_of_range);
  EXPECT_THROW(m(0, 2), std::out_of_range);
}

TEST(MatrixOperators, PlusException) {
  S21Matrix m1(2, 2), m2(3, 2);
  EXPECT_THROW(m1 + m2, std::invalid_argument);
}

TEST(MatrixOperators, MinusException) {
  S21Matrix m1(2, 2), m2(2, 3);
  EXPECT_THROW(m1 - m2, std::invalid_argument);
}

TEST(MatrixOperators, MulMatrixException) {
  S21Matrix m1(2, 3), m2(2, 2);
  EXPECT_THROW(m1 * m2, std::invalid_argument);
}

TEST(MatrixOperators, PlusEqualException) {
  S21Matrix m1(2, 2), m2(3, 2);
  EXPECT_THROW(m1 += m2, std::invalid_argument);
}

TEST(MatrixOperators, MinusEqualException) {
  S21Matrix m1(2, 2), m2(2, 3);
  EXPECT_THROW(m1 -= m2, std::invalid_argument);
}

TEST(MatrixOperators, MulEqualMatrixException) {
  S21Matrix m1(2, 3), m2(2, 2);
  EXPECT_THROW(m1 *= m2, std::invalid_argument);
}

TEST(MatrixAccessors, GetRowsCols) {
  S21Matrix m(3, 5);
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 5);
}

TEST(MatrixMutators, SetRowsIncrease) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m.SetRows(3);
  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
  EXPECT_DOUBLE_EQ(m(2, 0), 0);
  EXPECT_DOUBLE_EQ(m(2, 1), 0);
}

TEST(MatrixMutators, SetRowsDecrease) {
  S21Matrix m(3, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m(2, 0) = 5;
  m(2, 1) = 6;
  m.SetRows(2);
  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
}

TEST(MatrixMutators, SetRowsException) {
  S21Matrix m(2, 2);
  EXPECT_THROW(m.SetRows(0), std::invalid_argument);
  EXPECT_THROW(m.SetRows(-1), std::invalid_argument);
}

TEST(MatrixMutators, SetColsIncrease) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m.SetCols(3);
  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 3);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
  EXPECT_DOUBLE_EQ(m(0, 2), 0);
  EXPECT_DOUBLE_EQ(m(1, 2), 0);
}

TEST(MatrixMutators, SetColsDecrease) {
  S21Matrix m(2, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;
  m.SetCols(2);
  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(1, 1), 5);
}

TEST(MatrixMutators, SetColsException) {
  S21Matrix m(2, 2);
  EXPECT_THROW(m.SetCols(0), std::invalid_argument);
  EXPECT_THROW(m.SetCols(-1), std::invalid_argument);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
