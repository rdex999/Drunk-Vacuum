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

namespace drunk_vacuum
{
void Navigator::init()
{
	static_assert(room_edge_length_mm % (10 * 100) == 0, "Room edge length (mm) must be convertable meters.");
	static_assert(room_edge_length_mm % Cell::edge_length_mm == 0, "Room edge length (mm) must dividable by cell edge length.");
	static_assert(room_area_mm2 % Cell::area_mm2 == 0, "Room area must divide by cell area.");
}
} // drunk_vacuum