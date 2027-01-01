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
		if (shall_stop_)
		{
			if (traveled_distance > target_distance - safe_stopping_distance_mm)
			{
				stop(delta_us);
				break;
			}
		}
		else if (traveled_distance > target_distance - 5)
		{
			task_ = Task::none;
			break;
		}

		angle_pi_fix(delta_us, (end_mm_ - position_mm_).angle());
		break;
	}
	case Task::stop:
	{
		const float target_displacement = (end_mm_ - start_mm_).magnitude();
		const float traveled_displacement = (position_mm_ - start_mm_).magnitude();
		if (std::abs((target_direc_mm_.angle() - angle_).degrees()) < 1 && traveled_displacement > target_displacement - 1)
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
			const float displacement_mm = (end_mm_ - position_mm_).magnitude();
			const float acceleration_mm_sec2 = std::powf(speed, 2) / (2 * displacement_mm);

			const float delta_sec = static_cast<float>(delta_us) / 1000000;
			const float delta_speed = acceleration_mm_sec2 * delta_sec;

			if (std::abs(delta_speed) >= std::abs(left_target_mm_sec_) || std::abs(left_target_mm_sec_) < 20)
				left_target_mm_sec_ = 0;
			else
				left_target_mm_sec_ += left_target_mm_sec_ > 0 ? -delta_speed : delta_speed;

			if (std::abs(delta_speed) >= std::abs(right_target_mm_sec_) || std::abs(right_target_mm_sec_) < 20)
				right_target_mm_sec_ = 0;
			else
				right_target_mm_sec_ += right_target_mm_sec_ > 0 ? -delta_speed : delta_speed;

			// std::cout << "Acceleration " << acceleration_mm_sec2 << " mm/sec^2, speed " << speed << " mm/sec" << " target " << left_target_mm_sec_ << " mm/sec" << std::endl;
			angle_pi_fix(delta_us, (end_mm_ - position_mm_).angle());
		}

		break;
	}
	case Task::turn:
	{
		const float circumference_mm = 2 * PI * turn_radius_mm_;
		if (std::abs((end_angle_ - angle_).degrees()) < 2)
		{
			target_direc_mm_ = Vector::from_polar(1, end_angle_);
			if (shall_stop_)
			{
				right_.spin_at_duty(0);
				left_.spin_at_duty(0);
			}
			task_ = Task::none;
			break;
		}

		const Angle delta_angle = (task_distance_traveled_mm_ / circumference_mm) * (2 * PI);
		target_direc_mm_ = Vector::from_polar(1, angle_ + delta_angle);
		angle_pi_fix(delta_us, target_direc_mm_.angle());
		break;
	}
	}

	position_mm_.print();
	std::cout << " at " << angle_.degrees() << std::endl;
}

bool Drive::task_finished() const
{
	return task_ == Task::none;
}

void Drive::task_abort()
{
	task_ = Task::none;
}

void Drive::linear_drive(float distance_mm, float speed_mm_sec, bool stop)
{
	if (task_ != Task::none)
		ErrorService::fuck(Error::already_driving, "Cannot give a new drive task while driving. (stop drinking)");

	const float rpm = mm_sec_to_rpm(speed_mm_sec);
	end_mm_ = position_mm_ + Vector::from_polar(distance_mm, angle_);
	start_mm_ = position_mm_;
	target_direc_mm_ = end_mm_ - start_mm_;
	left_target_mm_sec_ = speed_mm_sec;
	right_target_mm_sec_ = speed_mm_sec;
	shall_stop_ = stop;
	task_ = Task::linear_drive;
	right_.spin_at_rpm(rpm);
	left_.spin_at_rpm(rpm);
}

void Drive::turn_by_high(const Vector& relative_end_mm, const Angle& turn_angle, float speed_mm_sec, bool stop)
{
	constexpr float hwd = dimension::wheels_distance_mm / 2;
	const float d = relative_end_mm.magnitude();
	const float r = d / std::sqrtf(2 * (1 - std::cosf(turn_angle.radians())));
	const float w = speed_mm_sec / (r + hwd);
	const float speed1 = speed_mm_sec;
	const float speed2 = w * (r - hwd);

	shall_stop_ = stop;
	turn(relative_end_mm, turn_angle, r, speed1, speed2);

	std::cout << "destination ";
	(relative_end_mm + position_mm_).print();
	std::cout << std::endl;
	std::cout << "end angle " << (turn_angle + angle_).degrees() << std::endl;
	std::cout << "distance " << d << std::endl;
	std::cout << "turn radius " << turn_radius_mm_ << std::endl;
	std::cout << "left speed " << left_target_mm_sec_ << std::endl;
	std::cout << "right speed " << right_target_mm_sec_ << std::endl;
	std::cout << "radial speed " << w << std::endl;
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

void Drive::angle_pi_fix(uint32_t delta_us, const Angle& target_angle)
{
	constexpr float kp = 350;
	constexpr float ki = 500;

	const float error = (target_angle - angle_).radians();
	const float dt_sec = static_cast<float>(delta_us) / 1000000;
	const float integral = integral_error_ + dt_sec * error;

	const float output = kp * error + ki * integral;
	// std::cout << "output " << output << std::endl;

	left_.spin_at_rpm(mm_sec_to_rpm(left_target_mm_sec_) + output);
	right_.spin_at_rpm(mm_sec_to_rpm(right_target_mm_sec_) - output);

	integral_error_ = integral;
}

void Drive::turn(const Vector& relative_end_mm, const Angle& turn_angle, float radius_mm, float speed1, float speed2)
{
	task_ = Task::turn;
	end_angle_ = angle_ + turn_angle;
	end_mm_ = position_mm_ + relative_end_mm;
	start_mm_ = position_mm_;
	task_distance_traveled_mm_ = 0;
	turn_radius_mm_ = radius_mm;

	const float delta = relative_end_mm.angle().as_360_degs() - angle_.as_360_degs();
	if (delta > 0 && delta <= 180)
	{
		left_target_mm_sec_ = speed1;
		right_target_mm_sec_ = speed2;
	}
	else
	{
		left_target_mm_sec_ = speed2;
		right_target_mm_sec_ = speed1;
	}

	right_.spin_at_rpm(mm_sec_to_rpm(right_target_mm_sec_));
	left_.spin_at_rpm(mm_sec_to_rpm(left_target_mm_sec_));
}
} // drunk_vacuum