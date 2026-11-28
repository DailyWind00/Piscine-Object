#pragma once

#include "shape.hpp"
#include <stdexcept>

#define PI 3.14159274101257324f

class Circle : public Shape
{
	protected:
		float _radius;

	public:
		Circle(float radius) : _radius(radius)
		{
			if (radius <= 0.0f)
        		throw std::invalid_argument("Radius must be positive");
		}
		~Circle() {}

		inline float getArea() const override
		{
			return PI * _radius * _radius;
		}

		inline float getPerimeter() const override
		{
			return PI * 2.0f * _radius;
		}
};