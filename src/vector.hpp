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

#pragma once
#include "angle.hpp"

namespace drunk_vacuum
{
class Vector
{
public:
	Vector(float x, float y);
	Vector() = default;

	static Vector from_polar(float magnitude, const Angle& angle);

	[[nodiscard]] float magnitude() const;
	[[nodiscard]] Angle angle() const;
	[[nodiscard]] Vector increase(float value) const;
	void print() const;

	friend Vector operator+(const Vector& lhs, const Vector& rhs);
	friend Vector operator-(const Vector& lhs, const Vector& rhs);
	Vector& operator+=(const Vector& rhs);
	Vector& operator-=(const Vector& rhs);
	bool operator==(const Vector& rhs) const;

	float x = 0;
	float y = 0;
};

} // drunk_vacuum
