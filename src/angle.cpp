/*
 * Drunk Vacuum - The cheapest open source and 3d printed robot vacuum.
 * Copyright (C) 2027 David Weizman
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

#include "angle.hpp"

#include <cmath>

namespace drunk_vacuum
{
Angle::Angle(float rads)
	: rads_(normalize(rads))
{
}

float Angle::get() const
{
	return rads_;
}

void Angle::set(float rads)
{
	rads_ = normalize(rads);
}

float Angle::degrees() const
{
	return rads_ / PI * 180;
}

bool Angle::is_left_of(const Angle& angle) const
{
	return rads_ < angle.get();
}

bool Angle::is_right_of(const Angle& angle) const
{
	return rads_ > angle.get();
}

Angle& Angle::operator+=(const Angle& rhs)
{
	rads_ = normalize(rads_ + rhs.get());
	return *this;
}

Angle& Angle::operator-=(const Angle& rhs)
{
	rads_ = normalize(rads_ - rhs.get());
	return *this;
}

float Angle::normalize(float rads)
{
	rads = std::fmod(rads, 2 * PI);

	if (rads > PI)
		rads = 2 * PI - rads;

	else if (rads < -PI)
		rads += 2 * PI;

	return rads;
}

Angle operator+(const Angle& lhs, const Angle& rhs)
{
	Angle lhs1(lhs);
	return lhs1 += rhs;
}

Angle operator-(const Angle& lhs, const Angle& rhs)
{
	Angle lhs1(lhs);
	return lhs1 -= rhs;
}
} // drunk_vacuum