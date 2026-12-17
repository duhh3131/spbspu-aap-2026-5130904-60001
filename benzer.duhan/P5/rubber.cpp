#include "rubber.hpp"

#include <stdexcept>

benzer::Rubber::Rubber(
    double outer_radius, double inner_radius, const point_t& outer_position, const point_t& inner_position):
  outer_radius_(outer_radius),
  inner_radius_(inner_radius),
  outer_position_(outer_position),
  inner_position_(inner_position)
{
  const double dx = outer_position.x - inner_position.x;
  const double dy = outer_position.y - inner_position.y;
  const double distance_squared = dx * dx + dy * dy;
  const double max_distance = outer_radius - inner_radius;

  if (outer_radius <= 0.0 || inner_radius <= 0.0 || inner_radius >= outer_radius || distance_squared <= 0.0
      || distance_squared > max_distance * max_distance)
  {
    throw std::invalid_argument("Invalid rubber dimensions");
  }
}

double benzer::Rubber::getArea() const
{
  const double pi = 3.14159265358979323846;
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

benzer::rectangle_t benzer::Rubber::getFrameRect() const
{
  const double two = 2.0;
  return {two * outer_radius_, two * outer_radius_, outer_position_};
}

void benzer::Rubber::move(const point_t& point)
{
  const double dx = point.x - outer_position_.x;
  const double dy = point.y - outer_position_.y;

  move(dx, dy);
}

void benzer::Rubber::move(double dx, double dy)
{
  outer_position_.x += dx;
  outer_position_.y += dy;
  inner_position_.x += dx;
  inner_position_.y += dy;
}

void benzer::Rubber::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid scale coefficient");
  }

  inner_position_.x = outer_position_.x + (inner_position_.x - outer_position_.x) * coefficient;
  inner_position_.y = outer_position_.y + (inner_position_.y - outer_position_.y) * coefficient;

  outer_radius_ *= coefficient;
  inner_radius_ *= coefficient;
}
