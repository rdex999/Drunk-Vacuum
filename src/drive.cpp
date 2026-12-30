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

#include <cmath>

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

	switch (task_)
	{
	case Task::none:
		break;

	case Task::linear_drive:
	{
		const float target_distance = target_direc_mm_.magnitude();
		const float traveled_distance = (start_mm_ - position_mm_).magnitude();
		if (traveled_distance > target_distance - safe_stopping_distance_mm)
			stop(delta_us);
		else
			fix_position(delta_us);
		break;
	}

	case Task::stop:
	{
		const float target_distance = target_direc_mm_.magnitude();
		const float traveled_distance = (start_mm_ - position_mm_).magnitude();
		if (std::abs(target_direc_mm_.angle() - angle_) < 0.5 && traveled_distance > target_distance - 1)
		{
			task_abort();
			left_.spin_at_duty(0);
			right_.spin_at_duty(0);
		}
		else
		{
			const float left_mm_sec = (left_.get_rpm(delta_us) * dimension::wheel_circumference_mm) / 60;
			const float right_mm_sec = (right_.get_rpm(delta_us) * dimension::wheel_circumference_mm) / 60;
			const float speed = (left_mm_sec + right_mm_sec) / 2;
			const float distance_mm = (end_mm_ - position_mm_).magnitude();
			acceleration_mm_sec2_ = -std::powf(speed, 2) / (2 * distance_mm);

			const float delta_sec = static_cast<float>(delta_us) / 1000000;
			const float delta_speed = acceleration_mm_sec2_ * delta_sec;

			if (std::abs(delta_speed) >= std::abs(left_target_mm_sec_))
				left_target_mm_sec_ = 0;
			else
				left_target_mm_sec_ += delta_speed;

			if (std::abs(delta_speed) >= std::abs(right_target_mm_sec_))
				right_target_mm_sec_ = 0;
			else
				right_target_mm_sec_ += delta_speed;

			// std::cout << "acceleration " << acceleration_mm_sec2_ << " mm/sec^2, speed " << speed << " mm/sec" << " target " << left_target_mm_sec_ << " mm/sec" << std::endl;
			fix_position(delta_us);
		}

		break;
	}
	}

	position_mm_.print();
	std::cout << " at " << Math::rad2deg(angle_) << std::endl;
}

bool Drive::task_finished() const
{
	return task_ == Task::none;
}

void Drive::task_abort()
{
	task_ = Task::none;
}

void Drive::linear_drive(float distance_mm, float speed_mm_sec)
{
	if (task_ != Task::none)
		ErrorService::fuck(Error::already_driving, "Cannot give a new drive task while driving. (stop drinking)");

	const float rpm = mm_sec_to_rpm(speed_mm_sec);
	end_mm_ = position_mm_ + Vector::from_polar(distance_mm, angle_);
	start_mm_ = position_mm_;
	target_direc_mm_ = end_mm_ - start_mm_;
	left_target_mm_sec_ = speed_mm_sec;
	right_target_mm_sec_ = speed_mm_sec;
	task_ = Task::linear_drive;
	right_.spin_at_rpm(rpm);
	left_.spin_at_rpm(rpm);
}

void Drive::stop(uint32_t delta_us)
{
	task_ = Task::stop;

	const float left_mm_sec = (left_.get_rpm(delta_us) * dimension::wheel_circumference_mm) / 60;
	const float right_mm_sec = (right_.get_rpm(delta_us) * dimension::wheel_circumference_mm) / 60;
	if (left_mm_sec < left_target_mm_sec_)
		left_target_mm_sec_ = left_mm_sec;
	if (right_mm_sec < right_target_mm_sec_)
		right_target_mm_sec_ = right_mm_sec;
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

void Drive::fix_position(uint32_t delta_us)
{
	constexpr float kp = 1000;
	constexpr float ki = 1000;

	const float target_angle = target_direc_mm_.angle();
	const float error = target_angle - angle_;
	const float dt_sec = static_cast<float>(delta_us) / 1000000;
	const float integral = integral_error_ + dt_sec * error;

	const float output = kp * error + ki * integral;
	// std::cout << "output " << output << std::endl;

	left_.spin_at_rpm(mm_sec_to_rpm(left_target_mm_sec_) + output);
	right_.spin_at_rpm(mm_sec_to_rpm(right_target_mm_sec_) - output);

	integral_error_ = integral;
}
} // drunk_vacuum