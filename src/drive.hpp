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

#include "dv_lib/encoded_motor.hpp"
#include "dimensions.hpp"
#include "specifications.hpp"
#include "vector.hpp"

namespace drunk_vacuum
{
class Drive
{
public:
	Drive(EncodedMotor& right, EncodedMotor& left);

	void tick(uint32_t delta_us);

	static constexpr float max_speed_mm_sec = dimension::wheel_circumference_mm * specs::drive_motors_max_rpm / 60;

	[[nodiscard]] bool task_finished() const;
	void task_abort();
	void drive(float distance_mm, float speed_mm_sec = max_speed_mm_sec);
	void inplace_turn(float orientation);
	void turn(const Vector& mid, const Vector& end);

private:
	enum class Task : uint8_t
	{
		none,
		linear_drive,
	};

	EncodedMotor& right_;
	EncodedMotor& left_;
	Task task_ = Task::none;
	Vector position_mm_ {};
	float angle_ = 0;
	Vector mid_mm_;
	Vector end_mm_;

	[[nodiscard]] static float mm_sec_to_rpm(float speed_mm_sec);
	void update_position();
};
} // drunk_vacuum