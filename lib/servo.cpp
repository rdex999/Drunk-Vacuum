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

#include "dv_lib/servo.hpp"

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
Servo::Servo(PwmManager& pwm_manager, uint gpio, float position, float start_us, float end_us, float cycle_us, float max_rotation, float speed_deg_sec)
	: start_us_(start_us), end_us_(end_us), cycle_us_(cycle_us), max_rotation_(max_rotation), speed_deg_sec_(speed_deg_sec), position_(position),
		last_position_(position), pwm_(pwm_manager.allocate(gpio, 1.0f / (cycle_us / 1000000.0f), calc_duty(position)))
{
}

Servo Servo::create_sg90_270deg(PwmManager& pwm_manager, uint gpio, float position)
{
	return { pwm_manager, gpio, position, 500, 2500, 20 * 1000, 270, 350 };
}

void Servo::position(float degrees)
{
	if (degrees < 0 || degrees > max_rotation_)
		ErrorService::fuck(Error::invalid_parameter, "Invalid position {}.", degrees);

	last_position_ = position_;
	position_ = degrees;
	last_pos_us_ = time_us_32();
	pwm_.set_duty(calc_duty(degrees));
}

bool Servo::positioned() const
{
	const float delta_sec = static_cast<float>(time_us_32() - last_pos_us_) / 1000000.0f;
	const float delta_deg = std::abs(position_ - last_position_);
	const float required_time_sec = delta_deg / speed_deg_sec_;

	return delta_sec > required_time_sec;
}

float Servo::calc_duty(float degrees) const
{
	const float frac = degrees / max_rotation_;
	const float usec = (end_us_ - start_us_) * frac + start_us_;

	return usec / cycle_us_;
}
}
