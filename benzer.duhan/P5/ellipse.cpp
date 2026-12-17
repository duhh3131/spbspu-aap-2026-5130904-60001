#include "ellipse.hpp"

#include <stdexcept>

benzer::Ellipse::Ellipse(double radius_x, double radius_y, const point_t& position):
  radius_x_(radius_x),
  radius_y_(radius_y),
  position_(position)
{
  if (radius_x <= 0.0 || radius_y <= 0.0)
  {
    throw std::invalid_argument("Invalid ellipse dimensions");
  }
}

double benzer::Ellipse::getArea() const
{
  const double pi = 3.14159265358979323846;
  return pi * radius_x_ * radius_y_;
}

benzer::rectangle_t benzer::Ellipse::getFrameRect() const
{
  const double two = 2.0;
  return {two * radius_x_, two * radius_y_, position_};
}

void benzer::Ellipse::move(const point_t& point)
{
  position_ = point;
}

void benzer::Ellipse::move(double dx, double dy)
{
  position_.x += dx;
  position_.y += dy;
}

void benzer::Ellipse::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  radius_x_ *= coefficient;
  radius_y_ *= coefficient;
}
