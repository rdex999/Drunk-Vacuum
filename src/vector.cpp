/*
 * Drunk Vacuum - The cheapest open source and 3d printed robot vacuum.
 * Copyright (C) 2026 David Weizman
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "vector.hpp"

#include <cmath>
#include <iostream>

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
Vector::Vector(float x, float y)
	: x(x), y(y)
{
}

double Vector::magnitude() const
{
	return std::sqrt(std::pow(x, 2) + std::pow(y, 2));
}

double Vector::angle() const
{
	return std::numbers::pi / 2 - std::atan2(static_cast<double>(y), static_cast<double>(x));
}

Vector Vector::increase(float value) const
{
	if (x == 0 && y == 0)
		ErrorService::fuck(Error::unsuitable_vector, "Cannot increase a vector of (0, 0).");

	const double mag = magnitude();
	const double frac = (value + mag) / mag;

	return { x * static_cast<float>(frac), y * static_cast<float>(frac) };
}

void Vector::print() const
{
	std::cout << "(" << x << ", " << y << ")";
}

Vector operator+(const Vector& lhs, const Vector& rhs)
{
	return { lhs.x + rhs.x, lhs.y + rhs.y };
}

Vector operator-(const Vector& lhs, const Vector& rhs)
{
	return { lhs.x - rhs.x, lhs.y - rhs.y };
}
} // drunk_vacuum