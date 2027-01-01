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

Vector Vector::from_polar(float magnitude, const Angle& angle)
{
	return { magnitude * std::sinf(angle.radians()), magnitude * std::cosf(angle.radians()) };
}

float Vector::magnitude() const
{
	return std::sqrtf(std::powf(x, 2) + std::powf(y, 2));
}

Angle Vector::angle() const
{
	return PI / 2 - std::atan2f(y, x);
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

Vector& Vector::operator+=(const Vector& rhs)
{
	*this = *this + rhs;
	return *this;
}

Vector& Vector::operator-=(const Vector& rhs)
{
	*this = *this - rhs;
	return *this;
}

bool Vector::operator==(const Vector& rhs) const
{
	return x == rhs.x && y == rhs.y;
}
} // drunk_vacuum