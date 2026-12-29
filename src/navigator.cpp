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

#include "navigator.hpp"

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
void Navigator::init()
{
	static_assert(room_edge_length_mm % (10 * 100) == 0, "Room edge length (mm) must be convertable meters.");
	static_assert(room_edge_length_mm % Cell::edge_length_mm == 0, "Room edge length (mm) must dividable by cell edge length.");
	static_assert(room_area_mm2 % Cell::area_mm2 == 0, "Room area must divide by cell area.");
}

bool Navigator::Cell::is_wall()		const { return value_ & WALL; }
bool Navigator::Cell::is_cleaned()	const { return value_ & CLEANED; }
bool Navigator::Cell::is_dirty()	const { return !is_cleaned(); }
float Navigator::Cell::hill_mm()	const { return static_cast<float>((value_ & HILL_MM_MASK) >> HILL_MM_BIT); }
bool Navigator::Cell::is_hill()		const { return ((value_ & HILL_MM_MASK) >> HILL_MM_BIT) != 0; }

void Navigator::Cell::clean()
{
	value_ |= CLEANED;
}

void Navigator::Cell::set_wall()
{
	value_ |= WALL;
}

void Navigator::Cell::set_hill(float height_mm)
{
	if (height_mm <= 0 || height_mm > max_hill_height_mm)
		ErrorService::fuck(Error::invalid_parameter, "Hill too high (smoked too much). Max {}, given {}.", max_hill_height_mm, height_mm);

	value_ |= static_cast<uint8_t>(height_mm) << HILL_MM_BIT;
}
} // drunk_vacuum