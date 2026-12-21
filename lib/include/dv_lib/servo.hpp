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

#include <pico/stdlib.h>

#include "pwm_manager.hpp"

namespace drunk_vacuum
{
class Servo
{
public:
	Servo(PwmManager& pwm_manager, uint gpio, float position, float start_us, float end_us, float cycle_us, float max_rotation, float speed_deg_sec);

	static Servo create_sg90_270deg(PwmManager& pwm_manager, uint gpio, float position);

	void position(float degrees);
	[[nodiscard]] bool positioned() const;

private:
	const float start_us_;
	const float end_us_;
	const float cycle_us_;
	const float max_rotation_;
	const float speed_deg_sec_;
	float position_;
	float last_position_;
	uint32_t last_pos_us_ = 0;
	Pwm pwm_;	/* keep last by order */

	[[nodiscard]] float calc_duty(float degrees) const;
};

}
