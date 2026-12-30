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

namespace drunk_vacuum::dimension
{
constexpr float body_length_mm = 230;
constexpr float body_width_mm = 210;
constexpr float body_height_mm = 64;
constexpr float body_floor_clearance_mm = 5;
constexpr float dust_inlet_length_mm = 162;
constexpr float dust_inlet_body_right_offset_mm = 25;
constexpr float wheel_diam_mm = 68;
constexpr float wheel_width_mm = 27;
constexpr float wheels_distance_mm = body_width_mm + 5 * 2;
constexpr float wheels_outer_distance_mm = wheels_distance_mm + wheel_width_mm;
constexpr float wheel_circumference_mm = std::numbers::pi_v<float> * wheel_diam_mm;
constexpr float robot_width_mm = wheels_outer_distance_mm;
constexpr float robot_length_mm = body_length_mm + 58 + 35;
constexpr float robot_height_mm = 100;
}
