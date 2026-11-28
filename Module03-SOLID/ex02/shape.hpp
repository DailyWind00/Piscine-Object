#pragma once

class Shape
{
	public:
		virtual ~Shape() {};

		virtual float getArea() const = 0;
		virtual float getPerimeter() const = 0;
};