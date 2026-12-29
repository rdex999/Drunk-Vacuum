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

#include <array>
#include <cstdint>

#include "scanner.hpp"
#include "dv_lib/types.hpp"

namespace drunk_vacuum
{
class Navigator
{
public:
	static void init(Scanner* scanner);

private:
	class Cell
	{
	public:
		Cell() : value_(0) {}

		[[nodiscard]] bool is_wall() const;
		[[nodiscard]] bool is_cleaned() const;
		[[nodiscard]] bool is_dirty() const;
		[[nodiscard]] float hill_mm() const;
		[[nodiscard]] bool is_hill() const;

		void clean();
		void set_wall();
		void set_hill(float height_mm);

		static constexpr uint edge_length_mm = 5 * 10;
		static constexpr uint area_mm2 = edge_length_mm * edge_length_mm;

	private:
		static constexpr uint8_t WALL			= 1 << 0;
		static constexpr uint8_t CLEANED		= 1 << 1;
		static constexpr uint8_t HILL_MM_BIT	= 2;
		static constexpr uint8_t HILL_MM_MASK	= 0b11111 << HILL_MM_BIT;

		static constexpr float max_hill_height_mm = (HILL_MM_MASK >> HILL_MM_BIT);

		uint8_t value_ = 0;
	};

	static constexpr float body_length_mm = 230;
	static constexpr float body_width_mm = 210;
	static constexpr float body_height_mm = 64;
	static constexpr float body_floor_clearance_mm = 5;
	static constexpr float dust_inlet_length_mm = 162;
	static constexpr float dust_inlet_body_right_offset_mm = 25;
	static constexpr float wheel_diam_mm = 68;
	static constexpr float wheel_width_mm = 27;
	static constexpr float wheels_distance_mm = body_width_mm + 5 * 2;
	static constexpr float wheels_outer_distance_mm = wheels_distance_mm + wheel_width_mm;
	static constexpr float robot_width_mm = wheels_outer_distance_mm;
	static constexpr float robot_length_mm = body_length_mm + 58 + 35;
	static constexpr float robot_height_mm = 100;

	static constexpr size_t room_edge_cells = 301;
	static constexpr size_t room_edge_length_mm = room_edge_cells * Cell::edge_length_mm;
	static constexpr size_t room_area_mm2 = room_edge_length_mm * room_edge_length_mm;
	[[deprecated]] static constexpr size_t room_area_m2_apprx = room_area_mm2 / 1000000;

	static constexpr uint map_origin_cell = room_edge_cells / 2;

	static constexpr size_t map_cells = room_area_mm2 / Cell::area_mm2;
	static constexpr size_t map_size = sizeof(Cell) * map_cells;

	inline static Scanner* scanner_ = nullptr;
	inline static std::array<Cell, map_cells> map_ {};

	/** Access the map by indices where the origin is at the top left. */
	static Cell& root_map_index_access(uint x, uint y);

	/** Access the map by position where the origin is at the top left. */
	static Cell& root_map_access(float x_mm, float y_mm);

	/** Access the map by indices where the origin is at the middle. */
	static Cell& map_index_access(int x, int y);

	/** Access the map by position where the origin is at the middle. */
	static Cell& map_access(float x_mm, float y_mm);
};
} // drunk_vacuum
