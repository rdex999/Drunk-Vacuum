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

#include <cmath>

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
void Navigator::init(Scanner* scanner)
{
	static_assert(room_area_mm2 % Cell::area_mm2 == 0, "Room area must divide by cell area.");
	static_assert(room_edge_cells % 2 != 0, "Room edge cells must be odd.");

	map_access(0, 0);
	map_access(5 * 100 * 10, 5 * 100 * 10);
	map_access(-5 * 100 * 10, -5 * 100 * 10);
	map_access(7500, 7500);
	map_access(-7500, -7500);

	scanner_ = scanner;
}

void Navigator::tick(uint32_t)
{
	scanner_->tick();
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

Navigator::Cell& Navigator::root_map_index_access(uint x, uint y)
{
	if (x >= room_edge_cells || y >= room_edge_cells)
		ErrorService::fuck(Error::invalid_parameter, "Invalid position ({}, {})", x, y);

	const uint index = y * room_edge_cells + x;
	std::cout << "(" << x << ", " << y << ") - index " << index << std::endl;
	return map_[index];
}

Navigator::Cell& Navigator::root_map_access(float x_mm, float y_mm)
{
	const uint x = static_cast<uint>(std::round(x_mm / Cell::edge_length_mm));
	const uint y = static_cast<uint>(std::round(y_mm / Cell::edge_length_mm));
	return root_map_index_access(x, y);
}

Navigator::Cell& Navigator::map_index_access(int x, int y)
{
	if (std::abs(x) * 2 >= room_edge_cells || std::abs(y) * 2 >= room_edge_cells)
		ErrorService::fuck(Error::invalid_parameter, "Invalid map access position ({}, {})", x, y)	;

	constexpr uint offset = room_edge_cells - map_origin_cell - 1;
	return root_map_index_access(x + offset, y + offset);
}

Navigator::Cell& Navigator::map_access(float x_mm, float y_mm)
{
	std::cout << "(" << x_mm << ", " << y_mm << ") ";
	const int x = static_cast<int>(std::round(x_mm / Cell::edge_length_mm));
	const int y = static_cast<int>(std::round(y_mm / Cell::edge_length_mm));
	return map_index_access(x, y);
}
}; // drunk_vacuum