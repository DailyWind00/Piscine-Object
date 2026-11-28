#pragma once

#include "shape.hpp"
#include <stdexcept>

class Rectangle : public Shape
{
	protected:
		float _length;
		float _width;

	public:
		Rectangle(float length, float width) : _length(length), _width(width)
		{
			if (length <= 0 || width <= 0)
				throw std::invalid_argument("Length and width of a rectangle must be greater than 0");
		}
		~Rectangle() {}

		inline float getArea() const override
		{
			return _length * _width;
		}

		inline float getPerimeter() const override
		{
			return (_length * 2.0f) + (_width * 2.0f);
		}
};