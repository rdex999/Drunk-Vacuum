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
#include <iostream>

namespace drunk_vacuum
{
Angle::Angle(float rads)
	: rads_(normalize(rads))
{
}

float Angle::rad_to_deg(float rads)
{
	return rads / PI * 180;
}

float Angle::deg_to_rad(float degs)
{
	return degs / 180 * PI;
}

float Angle::radians() const
{
	return rads_;
}

void Angle::set_radians(float rads)
{
	rads_ = normalize(rads);
}

float Angle::as_2pi_rads() const
{
	if (rads_ < 0)
		return 2 * PI + rads_;

	return rads_;
}

float Angle::as_360_degs() const
{
	return rad_to_deg(as_2pi_rads());
}

float Angle::degrees() const
{
	return rad_to_deg(rads_);
}

float Angle::normalize(float rads)
{
	rads = std::fmod(rads, 2 * PI);

	if (rads > PI)
		rads -= 2 * PI;

	else if (rads < -PI)
		rads += 2 * PI;

	return rads;
}

Angle& Angle::operator+=(const Angle& rhs)
{
	rads_ = normalize(rads_ + rhs.radians());
	return *this;
}

Angle& Angle::operator-=(const Angle& rhs)
{
	rads_ = normalize(rads_ - rhs.radians());
	return *this;
}

Angle Angle::operator+(const Angle& rhs) const
{
	return rads_ + rhs.radians();
}

Angle Angle::operator-(const Angle& rhs) const
{
	return rads_ - rhs.radians();
}

Angle& Angle::operator+=(float rhs)
{
	rads_ = normalize(rads_ + rhs);
	return *this;
}

Angle& Angle::operator-=(float rhs)
{
	rads_ = normalize(rads_ - rhs);
	return *this;
}

Angle Angle::operator+(float rhs) const
{
	return rads_ + rhs;
}

Angle Angle::operator-(float rhs) const
{
	return rads_ - rhs;
}
} // drunk_vacuum