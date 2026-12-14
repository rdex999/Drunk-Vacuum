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

#include "pwm/pwm_manager.hpp"

namespace drunk_vacuum
{
class Servo
{
public:
	Servo(PwmManager& pwm_manager, uint gpio, float position, float start_us, float end_us, float cycle_us, float max_rotation);

	static Servo create_sg90_270deg(PwmManager& pwm_manager, uint gpio, float position);

	void position(float degrees) const;

private:
	float start_us_;
	float end_us_;
	float cycle_us_;
	float max_rotation_;
	Pwm pwm_;	/* keep last by order */

	[[nodiscard]] float calc_duty(float degrees) const;
};

}
