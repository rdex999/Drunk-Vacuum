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

#include "angle.hpp"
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
	void linear_drive(float distance_mm, float speed_mm_sec = max_speed_mm_sec, bool stop = true);
	void turn_by_high(const Vector& relative_end_mm, const Angle& turn_angle, float speed_mm_sec, bool stop = true);

private:
	enum class Task : uint8_t
	{
		none,
		linear_drive,
		stop,
		turn,
	};

	static constexpr float safe_stopping_distance_mm = 50;
	static constexpr float max_deacceleration_mm_sec2 = 1300;

	EncodedMotor& right_;
	EncodedMotor& left_;
	Task task_ = Task::none;
	bool shall_stop_ = true;
	Vector position_mm_;
	Angle angle_ = 0;
	Vector start_mm_;
	Vector end_mm_;
	Vector target_direc_mm_;
	float integral_error_ = 0;
	float left_target_mm_sec_ = 0;
	float right_target_mm_sec_ = 0;
	float turn_radius_mm_ = 0;
	float task_distance_traveled_mm_ = 0;
	Angle end_angle_ = 0;

	void stop(uint32_t delta_us);
	[[nodiscard]] static float mm_sec_to_rpm(float speed_mm_sec);
	void update_position();
	void angle_pi_fix(uint32_t delta_us, const Angle& target_angle);

	void turn(const Vector& relative_end_mm, const Angle& turn_angle, float radius_mm, float speed1, float speed2);
};
} // drunk_vacuum