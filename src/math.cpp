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

#include "math.hpp"

#include <cmath>

namespace drunk_vacuum
{
std::pair<double, double> Math::solve_quadratic(double a, double b, double c)
{
	const double d = std::pow(b, 2) - 4 * a * c;
	const double sq = std::sqrt(d);

	const double x1 = (-b + sq) / (2 * a);
	const double x2 = (-b - sq) / (2 * a);
	return { x1, x2 };
}
} // drunk_vacuum