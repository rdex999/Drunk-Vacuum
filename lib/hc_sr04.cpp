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

#include "dv_lib/hc_sr04.hpp"

#include <iostream>
#include <cmath>

#include "hardware/gpio.h"
#include "pico/time.h"

namespace drunk_vacuum
{
HcSr04::HcSr04(uint trig_gpio, uint echo_gpio)
	: trig_gpio_(trig_gpio), echo_gpio_(echo_gpio)
{
	gpio_init(trig_gpio_);
	gpio_init(echo_gpio_);
	gpio_set_dir(trig_gpio_, GPIO_OUT);
	gpio_set_dir(echo_gpio_, GPIO_IN);

	gpio_put(trig_gpio_, false);
	gpio_pull_down(echo_gpio_);
}

void HcSr04::echo(uint32_t event_mask)
{
	if (!started_)
		return;

	if (event_mask & GPIO_IRQ_EDGE_RISE)
	{
		rise_us_ = time_us_32();
		rise_seen_ = true;
	}
	else if (event_mask & GPIO_IRQ_EDGE_FALL && rise_seen_ && !done_)
	{
		pulse_us_ = time_us_32() - rise_us_;
		done_ = true;
		started_ = false;
	}
}

bool HcSr04::start_measure()
{
	if (gpio_get(echo_gpio_))
		return false;

	started_ = true;
	rise_seen_ = false;
	done_ = false;

	gpio_put(trig_gpio_, true);
	sleep_us(10);
	gpio_put(trig_gpio_, false);

	return true;
}

float HcSr04::read_measure_mm()
{
	if (!done_)
		return -1;

	done_ = false;

	if (pulse_us_ > timeout_us)
		return INFINITY;

	const float distance = sound_mm_us * static_cast<float>(pulse_us_) / 2.0f;
	return distance;
}

HcSr04::state HcSr04::get_state() const
{
	if (done_)
		return READY;

	if (!started_)
		return NOT_STARTED;

	if (rise_seen_ && time_us_32() - rise_us_ > timeout_us)
		return TIMEOUT;

	return WAITING;
}
} // drunk_vacuum