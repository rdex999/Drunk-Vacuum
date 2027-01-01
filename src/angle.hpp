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

#pragma once

#include <numbers>

namespace drunk_vacuum
{
constexpr float PI = std::numbers::pi_v<float>;

class Angle
{
public:
	Angle(float rads);
	Angle() = default;

	[[nodiscard]] float get() const;
	void set(float rads);
	[[nodiscard]] float degrees() const;
	[[nodiscard]] bool is_left_of(const Angle& angle) const;
	[[nodiscard]] bool is_right_of(const Angle& angle) const;

	Angle& operator+=(const Angle& rhs);
	Angle& operator-=(const Angle& rhs);
	friend Angle operator+(const Angle& lhs, const Angle& rhs);
	friend Angle operator-(const Angle& lhs, const Angle& rhs);

private:
	float rads_ = 0;

	static float normalize(float rads);
};
} // drunk_vacuum
