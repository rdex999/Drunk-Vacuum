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

#include "drive.hpp"

#include "math.hpp"
#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
Drive::Drive(EncodedMotor& right, EncodedMotor& left)
	: right_(right), left_(left)
{
}

void Drive::tick(uint32_t delta_us)
{
	left_.tick(delta_us);
	right_.tick(delta_us);

	update_position();

	position_mm_.print();
	std::cout << " at " << Math::rad2deg(angle_) << "\n" << std::endl;
}

bool Drive::task_finished() const
{
	return task_ == Task::none;
}

void Drive::task_abort()
{
	task_ = Task::none;
}

void Drive::drive(float distance_mm, float speed_mm_sec)
{
	if (task_ != Task::none)
		ErrorService::fuck(Error::already_driving, "Cannot give a new drive task while driving. (stop drinking)");

	const float rpm = mm_sec_to_rpm(speed_mm_sec);
	end_mm_ = position_mm_.increase(distance_mm);
	task_ = Task::linear_drive;
	right_.spin_at_rpm(rpm);
	left_.spin_at_rpm(rpm);
}

float Drive::mm_sec_to_rpm(float speed_mm_sec)
{
	return speed_mm_sec / dimension::wheel_circumference_mm * 60;
}

void Drive::update_position()
{
	const float left_mm = left_.delta_revolutions() * dimension::wheel_circumference_mm;
	const float right_mm = right_.delta_revolutions() * dimension::wheel_circumference_mm;
	const float delta_mm = left_mm - right_mm; 		/* positive - turning right, negative - turning left */

	const float distance_mm = (left_mm + right_mm) / 2;
	const float alpha = delta_mm / dimension::wheels_distance_mm;
	position_mm_ += Vector::from_polar(distance_mm, angle_ + alpha / 2);
	angle_ += alpha;
}
} // drunk_vacuum