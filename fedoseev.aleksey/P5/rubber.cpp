#include "rubber.hpp"
#include <stdexcept>
#include <cmath>

fedoseev::Rubber::Rubber(const point_t& innerCenter, double innerRadius,
    const point_t& outerCenter, double outerRadius):
  innerCenter_(innerCenter),
  innerRadius_(innerRadius),
  outerCenter_(outerCenter),
  outerRadius_(outerRadius)
{
  double dx = outerCenter_.x - innerCenter_.x;
  double dy = outerCenter_.y - innerCenter_.y;
  if (outerRadius_ < innerRadius_ * std::sqrt(dx * dx + dy * dy))
  {
    throw std::invalid_argument("");
  }
}
double fedoseev::Rubber::getArea() const
{
  const double pi = 3.1415;
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}
rectangle_t fedoseev::Rubber::getFrameRect() const
{
  rectangle_t temp{outerRadius_, outerRadius_, innerCenter_};
  return temp;
}
void fedoseev::Rubber::move(const point& point) const
{
  double dx = outerCenter_.x - innerCenter_.x;
  double dy = outerCenter_.y - innerCenter_.y;
  innerCenter_ = point;
  outerCenter_.x = innerCenter_.x + dx;
  outerCenter_.y = innerCenter_.y + dy;
}
void fedoseev::Rubber::move(double dx, double dy)
{
  outerCenter_.x += dx;
  outerCenter_.y += dy;
  innerCenter_.x += dx;
  innerCenter_.y += dy;
}
void fedoseev::Rubber::scale(double factor)
{
  if (factor < 0)
  {
    throw std::invalid_argument("");
  }
  innerRadius_ *= factor;
  outerRadius_ *= factor;
}
