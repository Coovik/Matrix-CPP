#include "s21_matrix_oop.h"

#include <cmath>

void S21Matrix::Create_matrix() {
  matrix_ = new double *[rows_];
  for (int i = 0; i < rows_; i++) {
    matrix_[i] = new double[cols_]{0.0};
  }
}
void S21Matrix::DeleteMatrix() noexcept {
  if (matrix_) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] matrix_;
    matrix_ = nullptr;
  }
  rows_ = 0;
  cols_ = 0;
}
S21Matrix::S21Matrix() : rows_(3), cols_(3), matrix_(nullptr) {
  Create_matrix();
}
S21Matrix::S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  if (rows_ < 1 || cols_ < 1)
    throw std::invalid_argument(
        "The value of columns or rows of matrix can't be less than 1");
  Create_matrix();
}
S21Matrix::S21Matrix(const S21Matrix &other)
    : S21Matrix(other.rows_, other.cols_) {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}
S21Matrix::S21Matrix(S21Matrix &&other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}
S21Matrix::~S21Matrix() noexcept { DeleteMatrix(); }

void S21Matrix::Resize(int new_rows, int new_cols) {
  if (new_rows <= 0 || new_cols <= 0) {
    throw std::invalid_argument("Matrix dimensions must be positive");
  }
  S21Matrix temp(new_rows, new_cols);
  int min_rows = rows_ < new_rows ? rows_ : new_rows;
  int min_cols = cols_ < new_cols ? cols_ : new_cols;
  for (int i = 0; i < min_rows; ++i) {
    for (int j = 0; j < min_cols; ++j) {
      temp.matrix_[i][j] = matrix_[i][j];
    }
  }
  *this = std::move(temp);
}

void S21Matrix::SetRows(int rows) { Resize(rows, cols_); }

void S21Matrix::SetCols(int cols) { Resize(rows_, cols); }

int S21Matrix::GetRows() const noexcept { return rows_; }

int S21Matrix::GetCols() const noexcept { return cols_; }

void S21Matrix::CheckSameSize(const S21Matrix &other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::invalid_argument("Matrices must have the same dimensions");
  }
  if (!matrix_ || !other.matrix_) {
    throw std::invalid_argument("Matrix is empty");
  }
}

bool S21Matrix::EqMatrix(const S21Matrix &other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    return false;
  }
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      if (std::fabs(matrix_[i][j] - other.matrix_[i][j]) >= EPSILON)
        return false;
    }
  }
  return true;
}  // Проверяет матрицы на равенство между собой.

void S21Matrix::SumMatrix(const S21Matrix &other) {
  CheckSameSize(other);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] += other.matrix_[i][j];
    }
  }

}  // Прибавляет вторую матрицу к текущей(различная размерность матриц.)

void S21Matrix::SubMatrix(const S21Matrix &other) {
  CheckSameSize(other);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] -= other.matrix_[i][j];
    }
  }
}  // Вычитает из текущей матрицы другую(различная размерность матриц.

void S21Matrix::MulNumber(const double num) {
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] *= num;
    }
  }
}  // Умножает текущую матрицу на число.

void S21Matrix::MulMatrix(const S21Matrix &other) {
  if (cols_ != other.rows_ || matrix_ == nullptr || other.matrix_ == nullptr)
    throw std::invalid_argument(
        "Invalid dimensions for matrix multiplication or empty matrix");
  S21Matrix new_matrix(rows_, other.cols_);
  for (int i = 0; i < new_matrix.rows_; i++) {
    for (int j = 0; j < new_matrix.cols_; j++) {
      double sum = 0;
      for (int k = 0; k < cols_; k++) {
        sum += matrix_[i][k] * other.matrix_[k][j];
      }
      new_matrix.matrix_[i][j] = sum;
    }
  }
  *this = std::move(new_matrix);

}  // Умножает текущую матрицу на вторую.(число столбцов первой матрицы не равно
   // числу строк второй матрицы.)

S21Matrix S21Matrix::Transpose() {
  S21Matrix transposed_matrix(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      transposed_matrix.matrix_[j][i] = matrix_[i][j];
    }
  }
  return transposed_matrix;
}  // Создает новую транспонированную матрицу из текущей и возвращает ее.

S21Matrix S21Matrix::CalcComplements() const {
  if (rows_ != cols_) {
    throw std::invalid_argument("Matrix isn't square");
  }
  S21Matrix result(rows_, cols_);
  if (rows_ == 1) {
    result.matrix_[0][0] = 1.0;
    return result;
  }
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      S21Matrix minor(rows_ - 1, cols_ - 1);
      extractMinor(i, j, minor);
      double det = minor.Determinant();
      result.matrix_[i][j] = std::pow(-1, i + j) * det;
    }
  }
  return result;
}

void S21Matrix::extractMinor(int row_to_remove, int col_to_remove,
                             S21Matrix &minor) const {
  int mi = 0;
  for (int i = 0; i < rows_; ++i) {
    if (i == row_to_remove) continue;
    int mj = 0;
    for (int j = 0; j < cols_; ++j) {
      if (j == col_to_remove) continue;
      minor.matrix_[mi][mj] = matrix_[i][j];
      ++mj;
    }
    ++mi;
  }
}

double S21Matrix::Determinant() const {
  if (rows_ != cols_) {
    throw std::invalid_argument(
        "Matrix must be square to calculate determinant");
  }
  if (rows_ == 1) {
    return matrix_[0][0];
  }
  if (rows_ == 2) {
    return matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  }
  double det = 0.0;
  for (int j = 0; j < cols_; ++j) {
    S21Matrix minor(rows_ - 1, cols_ - 1);
    extractMinor(0, j, minor);
    det += std::pow(-1, j) * matrix_[0][j] * minor.Determinant();
  }
  return det;
}

S21Matrix S21Matrix::InverseMatrix() const {
  if (rows_ != cols_) {
    throw std::invalid_argument("Matrix must be square to calculate inverse");
  }
  double det = Determinant();
  if (std::fabs(det) < EPSILON) {
    throw std::invalid_argument(
        "Determinant is zero, inverse matrix does not exist");
  }
  if (rows_ == 1) {
    S21Matrix result(1, 1);
    result.matrix_[0][0] = 1.0 / matrix_[0][0];
    return result;
  }
  S21Matrix complements = CalcComplements();
  S21Matrix transposed = complements.Transpose();
  transposed.MulNumber(1.0 / det);
  return transposed;
}

S21Matrix S21Matrix::operator+(const S21Matrix &other) {
  S21Matrix newMatrix(*this);
  newMatrix.SumMatrix(other);
  return newMatrix;
}  // Сложение двух матриц.(Различная размерность матриц.)

S21Matrix S21Matrix::operator-(const S21Matrix &other) {
  S21Matrix newMatrix(*this);
  newMatrix.SubMatrix(other);
  return newMatrix;
}  // Вычитание одной матрицы из другой.(Различная размерность матриц.)

S21Matrix S21Matrix::operator*(const S21Matrix &other) {
  S21Matrix newMatrix(*this);
  newMatrix.MulMatrix(other);
  return newMatrix;
}  // Умножение матриц и умножение матрицы на число.(Число столбцов первой
   // матрицы не равно числу строк второй матрицы.)

S21Matrix S21Matrix::operator*(const double &other) {
  S21Matrix newMatrix(*this);
  newMatrix.MulNumber(other);
  return newMatrix;
}
S21Matrix operator*(double num, const S21Matrix &matrix) {
  S21Matrix result(matrix);
  result.MulNumber(num);
  return result;
}

bool S21Matrix::operator==(const S21Matrix &other) const {
  return EqMatrix(other);
}  // Проверка на равенство матриц (EqMatrix).

void S21Matrix::Swap(S21Matrix &a, S21Matrix &b) noexcept {
  using std::swap;
  swap(a.rows_, b.rows_);
  swap(a.cols_, b.cols_);
  swap(a.matrix_, b.matrix_);
}

S21Matrix &S21Matrix::operator=(S21Matrix other) noexcept {
  Swap(*this, other);
  return *this;
}  // Присвоение матрице значений другой матрицы.

S21Matrix &S21Matrix::operator+=(const S21Matrix &other) {
  SumMatrix(other);
  return *this;
}  // Присвоение сложения (SumMatrix).(Различная размерность матриц.)

S21Matrix &S21Matrix::operator-=(const S21Matrix &other) {
  SubMatrix(other);
  return *this;
}  // Присвоение разности (SubMatrix).(Различная размерность матриц.)

S21Matrix &S21Matrix::operator*=(const S21Matrix &other) {
  MulMatrix(other);
  return *this;
}  // Присвоение умножения (MulMatrix/MulNumber).(Число столбцов первой матрицы
   // не равно числу строк второй матрицы.)
S21Matrix &S21Matrix::operator*=(const double &other) {
  MulNumber(other);
  return *this;
}  // Присвоение умножения (MulMatrix/MulNumber).(Число столбцов первой матрицы
   // не равно числу строк второй матрицы.)

double &S21Matrix::operator()(int i, int j) {
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw std::out_of_range("Matrix indices are out of range");
  }
  return matrix_[i][j];
}
// Индексация по элементам матрицы (строка, колонка).(Индекс за пределами
// матрицы.)
// const double &S21Matrix::operator()(int i, int j) const {
//   if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
//     throw std::out_of_range("Matrix indices are out of range");
//   }
//   return matrix_[i][j];
// }
// Индексация по элементам матрицы (строка, колонка).(Индекс за пределами
// матрицы.)