#include "xquare.hpp"
#include <cmath>
#include <stdexcept>

fedoseev::Xquare::Xquare(const point_t& center, double side):
  center_(center),
  side_(size)
{
  if (side < 0)
  {
    throw std::invalid_argument("");
  }
}
double fedoseev::Xquare::getArea() const
{
  return side_ * side_;
}
rectangle_t fedoseev::Xquare::getFrameRect() const
{
  const double diagonal = side_ * std::sqrt(2);
  rectangle_t temp{diagonal, diagonal, center_};
  return temp;
}
void fedoseev::Xquare::move(const point_t& point)
{
  center_ = point;
}
void fedoseev::Xquare::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}
void fedoseev::Xquare::scale(double factor)
{
  if (factor <= 0)
  {
    throw std::invalid_argument("");
  }
  side_ *= factor;
}
