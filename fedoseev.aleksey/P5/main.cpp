#include <cstddef>
#include <algorithm>
#include <exception>
#include <iostream>

#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "rubber.hpp"

int main()
{
  const int result = 0;
  const int internalError = 2;

  const size_t shapesCount = 3;

  fedoseev::Shape* shapes[shapesCount] = {nullptr, nullptr, nullptr};

  try
  {
    shapes[0] = new fedoseev::Rectangle({0.0, 0.0}, 4.0, 5.0);
    shapes[1] = new fedoseev::Xquare({1.0, 1.0}, 3.0);
    shapes[2] = new fedoseev::Rubber({-1.0, -1.0}, 2.0, {0.0, 0.0}, 3.0);
  } catch (...) {
    result = internalError;
  }

  for (size_t i = 0; i < shapesCount; ++i)
  {
    delete shapes[i];
  }
  return result;
}
