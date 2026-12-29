#include <iostream>
#include <fstream>
#include <cstdlib>
namespace fedoseev
{
  void processMatrix(int* matrix, size_t rows, size_t cols)
  {
    int k = 1;
    size_t top = 0;
    size_t bottom = rows;
    size_t left = 0;
    size_t right = cols;
    while (top < bottom && left < right)
    {
      for (size_t i = bottom; i > top; --i)
      {
        matrix[(i - 1) * cols + left] -= k;
        ++k;
      }
      ++left;
      for (size_t i = left; i < right; ++i)
      {
        matrix[top * cols + i] -= k;
        ++k;
      }
      ++top;
      if (left < right)
      {
        for (size_t i = top; i < bottom; ++i)
        {
          matrix[i * cols + right - 1] -= k;
          ++k;
        }
        --right;
      }
      if (top < bottom)
      {
        for (size_t i = right; i > left; --i)
        {
          matrix[(bottom - 1) * cols + i - 1] -= k;
          ++k;
        }
        --bottom;
      }
    }
  }

  bool checkLowerTriangular(const int* matrix, size_t rows, size_t cols)
  {
    const size_t size = rows < cols ? rows : cols;
    if (size == 0)
    {
      return false;
    }
    for (size_t i = 0; i < size; ++i)
    {
      for (size_t j = i + 1; j < size; ++j)
      {
        if (matrix[i * cols + j] != 0)
        {
          return false;
        }
      }
    }
    return true;
  }
}

int main(int argc, char* argv[])
{
  using namespace fedoseev;
  const size_t maxSize = 10000;
  if (argc < 4)
  {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  if (argc > 4)
  {
    std::cerr << "Too many arguments\n";
    return 1;
  }

  char* end = nullptr;
  const long num = std::strtol(argv[1], &end, 10);
  if (end == argv[1] || *end != '\0')
  {
    std::cerr << "First parameter is not a number\n";
    return 1;
  }
  if (num < 1 || num > 2)
  {
    std::cerr << "First parameter is out of range\n";
    return 1;
  }
  std::ifstream fin(argv[2]);
  if (!fin.is_open())
  {
    std::cerr << "Cannot open input file\n";
    return 2;
  }

  size_t rows = 0;
  size_t cols = 0;

  if (!(fin >> rows >> cols))
  {
    std::cerr << "Cannot read file\n";
    return 2;
  }

  int* matrix = nullptr;
  int* dynamic = nullptr;
  int fixed_matrix[maxSize] = {};
  if (num == 1)
  {
    if (rows * cols > maxSize)
    {
      std::cerr << "Matrix is too large\n";
      return 2;
    }
    matrix = fixed_matrix;
  }
  else
  {
    try
    {
      matrix = new int[rows * cols];
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "Cannot allocate memory\n";
      return 2;
    }
    dynamic = matrix;
  }

  for (size_t i = 0; i < rows; ++i)
  {
    for (size_t j = 0; j < cols; ++j)
    {
      int value = 0;
      if (!(fin >> value))
      {
        std::cerr << "Invalid input\n";
        delete[] dynamic;
        return 2;
      }
      matrix[i * cols + j] = value;
    }
  }

  fin.close();
  const bool is_lower = checkLowerTriangular(matrix, rows, cols);
  processMatrix(matrix, rows, cols);

  std::ofstream fout(argv[3]);
  if (!fout.is_open())
  {
    std::cerr << "Cannot open output file\n";
    delete[] dynamic;
    return 2;
  }

  fout << std::boolalpha << is_lower << "\n";
  fout << rows << " " << cols;
  for (size_t i = 0; i < rows * cols; ++i)
  {
    fout << " " << matrix[i];
  }
  fout << "\n";
  fout.close();
  delete[] dynamic;
}
