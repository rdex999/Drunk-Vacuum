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

#include "dv_lib/cinderson_vacuum.hpp"

#include "dv_lib/error.hpp"
#include "hardware/gpio.h"

namespace drunk_vacuum
{
CindersonVacuum::CindersonVacuum(PwmManager& pwm_manager, uint pwm_gpio_, uint enable_gpio)
	: pwm_(pwm_manager.allocate(pwm_gpio_, freq_hz, 0)), enable_gpio_(enable_gpio)
{
	gpio_init(enable_gpio_);
	gpio_set_dir(enable_gpio_, GPIO_OUT);
	gpio_put(enable_gpio_, false);
}

void CindersonVacuum::power(float frac) const
{
	if (frac < 0 || frac > 1)
		ErrorService::fuck(Error::invalid_parameter, "Invalid power fraction {}.", frac);

	if (frac < min_power_frac)
	{
		pwm_.set_duty(0);
		gpio_put(enable_gpio_, false);
	}
	else
	{
		pwm_.set_duty(frac);
		gpio_put(enable_gpio_, true);
	}
}
} // drunk_vacuum