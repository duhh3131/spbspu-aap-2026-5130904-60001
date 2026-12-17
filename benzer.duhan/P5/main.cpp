#include "rectangle.hpp"
#include "ellipse.hpp"
#include "rubber.hpp"

#include <iostream>
#include <iomanip>
#include <stdexcept>

namespace
{
  void scaleShapes(benzer::Shape** shapes, int count, const benzer::point_t& point, double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    for (int i = 0; i < count; ++i)
    {
      const benzer::rectangle_t frame = shapes[i]->getFrameRect();
      const double dx = (frame.pos.x - point.x) * (coefficient - 1.0);
      const double dy = (frame.pos.y - point.y) * (coefficient - 1.0);

      shapes[i]->move(dx, dy);
      shapes[i]->scale(coefficient);
    }
  }

  void printInfo(benzer::Shape** shapes, int count)
  {
    const double two = 2.0;
    double total_area = 0.0;
    double min_x = 0.0;
    double max_x = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;

    for (int i = 0; i < count; ++i)
    {
      const benzer::rectangle_t frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / two;
      const double right = frame.pos.x + frame.width / two;
      const double bottom = frame.pos.y - frame.height / two;
      const double top = frame.pos.y + frame.height / two;

      if (i == 0)
      {
        min_x = left;
        max_x = right;
        min_y = bottom;
        max_y = top;
      }
      else
      {
        if (left < min_x)
        {
          min_x = left;
        }
        if (right > max_x)
        {
          max_x = right;
        }
        if (bottom < min_y)
        {
          min_y = bottom;
        }
        if (top > max_y)
        {
          max_y = top;
        }
      }

      total_area += shapes[i]->getArea();

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "Area: " << shapes[i]->getArea() << '\n';
      std::cout << "Frame: " << frame.width << " x " << frame.height << ", center (" << frame.pos.x << ", "
                << frame.pos.y << ")\n";
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Common frame: " << max_x - min_x << " x " << max_y - min_y << ", center (" << (min_x + max_x) / two
              << ", " << (min_y + max_y) / two << ")\n";
  }
}

int main()
{
  benzer::Shape* shapes[3] = {nullptr, nullptr, nullptr};

  try
  {
    const double rect_width = 8.0;
    const double rect_height = 4.0;
    const benzer::point_t rect_pos = {2.0, 3.0};
    shapes[0] = new benzer::Rectangle(rect_width, rect_height, rect_pos);
    const double ellipse_rx = 3.0;
    const double ellipse_ry = 2.0;
    const benzer::point_t ellipse_pos = {-4.0, 1.0};
    shapes[1] = new benzer::Ellipse(ellipse_rx, ellipse_ry, ellipse_pos);
    const double outer_r = 5.0;
    const double inner_r = 2.0;
    const benzer::point_t outer_pos = {6.0, 2.0};
    const benzer::point_t inner_pos = {5.0, 2.0};
    shapes[2] = new benzer::Rubber(outer_r, inner_r, outer_pos, inner_pos);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printInfo(shapes, 3);

    benzer::point_t point = {};
    double coefficient = 0.0;

    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> point.x >> point.y))
    {
      throw std::invalid_argument("Invalid point");
    }

    std::cout << "Enter scale coefficient: ";
    if (!(std::cin >> coefficient) || coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    scaleShapes(shapes, 3, point, coefficient);

    std::cout << "\nAfter scaling:\n";
    printInfo(shapes, 3);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';

    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  for (int i = 0; i < 3; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
