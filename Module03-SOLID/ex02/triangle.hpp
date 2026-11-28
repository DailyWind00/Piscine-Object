#pragma once

#include "shape.hpp"
#include <stdexcept>
#include <cmath>

class Triangle : public Shape
{
	protected:
		float _sizeX;
		float _sizeY;
		float _sizeZ;

	public:
		Triangle(float sizeX, float sizeY, float sizeZ) : _sizeX(sizeX), _sizeY(sizeY), _sizeZ(sizeZ)
		{
			if (sizeX < 0 || sizeY < 0 || sizeZ < 0)
				throw std::invalid_argument("Triangle sides cannot be negatives");

			if (sizeX + sizeY <= sizeZ || sizeX + sizeZ <= sizeY || sizeY + sizeZ <= sizeX)
				throw std::invalid_argument("Given sides sizes cannot create a legal triangle");
		}
		virtual ~Triangle() {}

		inline float getArea() const override
		{
            const float s = (_sizeX + _sizeY + _sizeZ) / 2.0f;

            return std::sqrt(s *
				(s - _sizeX) *
                (s - _sizeY) *
                (s - _sizeZ)
            );
		}

		inline float getPerimeter() const override
		{
			return _sizeX + _sizeY + _sizeZ;
		}
};