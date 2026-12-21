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

#include "dv_lib/hc_sr04.hpp"
#include "dv_lib/servo.hpp"

namespace drunk_vacuum
{
class Scanner
{
public:
	Scanner(HcSr04& ultrasonic, Servo& horizontal, Servo& vertical);

	/* Keep this order */
	enum class Vertical { down, straight, up };

	void start_2d_scan(float start_deg, float end_deg);
	void start_3d_scan(float start_deg, float end_deg);
	[[nodiscard]] bool scan_ready() const;
	[[nodiscard]] float read_mm(float horizontal_deg, Vertical vertical) const;

	void tick();

	static constexpr float scan_degrees = 10;
	static constexpr float vertical_up_degrees = 25;
	static constexpr float vertical_down_degrees = 45;

private:
	enum class Task { none, scan_2d, scan_3d };

	Task task_ = Task::none;
	Task last_task_ = Task::none;
	HcSr04& ultrasonic_;
	Servo& horizontal_;
	Servo& vertical_;

	static constexpr float vertical_mid = 135;
	static constexpr float horizontal_mid = 180;

	float horizontal_position_ = horizontal_mid;
	Vertical vertical_position_ = Vertical::straight;
	float end_deg_ = 0;
	bool vertical_up_direction_ = false;
	bool result_ready_ = false;
	std::array<std::array<float, 3>, 360 / static_cast<size_t>(scan_degrees) + 1> scan_result_ {};

	void position_horizontal(float degrees);
	void position_vertical(Vertical position);
	void write_mm(float horizontal_deg, Vertical vertical, float value);
	[[nodiscard]] bool is_vertical_end() const;
	[[nodiscard]] bool is_horizontal_end() const;
};
} // drunk_vacuum
