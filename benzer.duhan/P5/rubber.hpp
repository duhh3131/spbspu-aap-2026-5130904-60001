#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace benzer
{
  class Rubber: public Shape
  {
  public:
    Rubber(double outer_radius, double inner_radius, const point_t& outer_position, const point_t& inner_position);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    double outer_radius_;
    double inner_radius_;
    point_t outer_position_;
    point_t inner_position_;
  };
}

#endif
