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

#include <cmath>
#include <iostream>
#include <hardware/pwm.h>

#include "dv_lib/pwm.hpp"

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
void Pwm::set_duty(float duty) const
{
	if (duty < 0 || duty > 1)
		ErrorService::fuck(Error::invalid_parameter, "Invalid duty {}.", duty);

	const float level = std::round(static_cast<float>(wrap_) * duty);
	pwm_set_gpio_level(gpio_, static_cast<uint16_t>(level));
}
}
