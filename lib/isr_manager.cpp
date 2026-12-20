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

#include "dv_lib/isr_manager.hpp"

#include "hardware/gpio.h"
#include <iostream>

namespace drunk_vacuum
{
void IsrManager::init(HcSr04* hc_sr04, Button* top_button, Button* bottom_button)
{
	hc_sr04_ = hc_sr04;
	top_button_ = top_button;
	bottom_button_ = bottom_button;

	constexpr uint32_t mask = GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL;
	gpio_set_irq_enabled_with_callback(hc_sr04_->echo_gpio, mask, true, isr);
	gpio_set_irq_enabled(top_button_->gpio, mask, true);
	gpio_set_irq_enabled(bottom_button_->gpio, mask, true);
}

void IsrManager::isr(uint gpio, uint32_t event_mask)
{
	if (gpio == hc_sr04_->echo_gpio)
		hc_sr04_->echo(event_mask);

	else if (gpio == top_button_->gpio)
		top_button_->isr(event_mask);

	else if (gpio == bottom_button_->gpio)
		bottom_button_->isr(event_mask);
}
}
