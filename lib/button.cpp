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

#include "dv_lib/button.hpp"

#include <hardware/gpio.h>
#include <hardware/timer.h>
#include <iostream>

namespace drunk_vacuum
{
Button::Button(uint gpio)
	: gpio_(gpio)
{
	gpio_init(gpio_);
	gpio_set_dir(gpio_, GPIO_IN);
	gpio_pull_up(gpio_);
}

uint32_t Button::is_pressed_ms() const
{
	if (is_pressed_)
		return (time_us_32() - press_start_us_) / 1000;

	return 0;
}

uint32_t Button::read_press_ms()
{
	if (is_pressed_)
		return 0;

	const uint32_t duration_ms = press_duration_us_ / 1000;
	press_duration_us_ = 0;
	return duration_ms;
}

void Button::isr(uint32_t event_mask)
{
	if (event_mask & GPIO_IRQ_EDGE_RISE)
	{
		if (!is_pressed_)
			return;

		const uint32_t duration_us = time_us_32() - press_start_us_;
		if (duration_us >= min_press_duration_us)
			press_duration_us_ = duration_us;

		is_pressed_ = false;
	}
	else if (event_mask & GPIO_IRQ_EDGE_FALL)
	{
		if (is_pressed_)
			return;

		press_start_us_ = time_us_32();
		is_pressed_ = true;
	}
}
}
