#ifndef S21_MATRIX_OOP
#define S21_MATRIX_OOP

// #include <initializer_list>
#include <stdexcept>

#define EPSILON 1e-6

class S21Matrix {
 private:
  int rows_{}, cols_{};
  double **matrix_{};

  void Create_matrix();
  void DeleteMatrix() noexcept;
  void extractMinor(int row_to_remove, int col_to_remove,
                    S21Matrix &minor) const;
  void Swap(S21Matrix &a, S21Matrix &b) noexcept;
  void CheckSameSize(const S21Matrix &other) const;

 public:
  S21Matrix();  // Базовый конструктор, инициализирующий матрицу
                // некоторой заранее заданной размерностью.
  explicit S21Matrix(int rows, int cols);  // Параметризированный конструктор с
                                           // количеством строк и столбцов.
  S21Matrix(const S21Matrix &other);  // Конструктор копирования.
  S21Matrix(S21Matrix &&other) noexcept;  // Конструктор переноса.
  ~S21Matrix() noexcept;                  // Деструктор.

  void SetRows(int rows);
  void SetCols(int cols);
  int GetRows() const noexcept;
  int GetCols() const noexcept;
  void Resize(int new_rows, int new_cols);

  bool EqMatrix(const S21Matrix &other) const;
  // Проверяет матрицы на равенство между собой.
  void SumMatrix(const S21Matrix &other);
  // Прибавляет вторую матрицу к текущей(различная размерность матриц.)
  void SubMatrix(const S21Matrix &other);
  // Вычитает из текущей матрицы другую(различная размерность матриц.
  void MulNumber(const double num);
  // Умножает текущую матрицу на число.
  void MulMatrix(const S21Matrix &other);
  // Умножает текущую матрицу на вторую.(число столбцов первой матрицы не равно
  // числу строк второй матрицы.)
  S21Matrix Transpose();
  // Создает новую транспонированную матрицу из текущей и возвращает ее.
  S21Matrix CalcComplements() const;
  // Вычисляет матрицу алгебраических дополнений текущей матрицы и возвращает
  // ее.(Матрица не является квадратной.)
  double Determinant() const;
  // Вычисляет и возвращает определитель текущей матрицы.(Матрица не является
  // квадратной.)
  S21Matrix InverseMatrix() const;
  // Вычисляет и возвращает обратную матрицу.(Определитель матрицы равен 0.)

  S21Matrix operator+(const S21Matrix &other);
  // Сложение двух матриц.(Различная размерность матриц.)
  S21Matrix operator-(const S21Matrix &other);
  // Вычитание одной матрицы из другой.(Различнаяразмерность матриц.)
  S21Matrix operator*(const S21Matrix &other);
  friend S21Matrix operator*(double num, const S21Matrix &matrix);
  // Умножение матриц и умножение матрицы на число.(Число столбцов первой
  // матрицы не равно числу строк второй матрицы.)
  S21Matrix operator*(const double &other);
  bool operator==(const S21Matrix &other) const;
  // Проверка на равенство матриц (EqMatrix).
  S21Matrix &operator=(S21Matrix other) noexcept;
  //   S21Matrix &operator=(const S21Matrix &other);
  // Присвоение матрице значений другой матрицы.
  //   S21Matrix &operator=(S21Matrix &&other) noexcept;
  // Присвоение матрице значений другой матрицы.
  S21Matrix &operator+=(const S21Matrix &other);
  // Присвоение сложения (SumMatrix).(Различная размерность матриц.)
  S21Matrix &operator-=(const S21Matrix &other);
  // Присвоение разности (SubMatrix).(Различная размерность матриц.)
  S21Matrix &operator*=(const S21Matrix &other);
  // Присвоение умножения (MulMatrix/MulNumber).(Число столбцов первой матрицы
  // не равно числу строк второй матрицы.)
  S21Matrix &operator*=(const double &other);
  // Присвоение умножения (MulMatrix/MulNumber).(Число столбцов первой матрицы
  // не равно числу строк второй матрицы.)
  double &operator()(int i, int j);
  // Индексация по элементам матрицы (строка, колонка).(Индекс за пределами
  // матрицы.)
  const double &operator()(int i, int j) const;
  // Индексация по элементам матрицы (строка, колонка).(Индекс за пределами
  // матрицы.)
};
#endif
// Реализуй доступ к приватным полям rows_ и cols_ через accessor и mutator. При
// увеличении размера матрица дополняется нулевыми элементами, при уменьшении
// лишнее просто отбрасывается.