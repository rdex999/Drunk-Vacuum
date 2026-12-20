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

#include "isr_manager.hpp"
#include "gpio.hpp"

#include <hardware/gpio.h>

namespace drunk_vacuum
{
void IsrManager::init(HcSr04* hc_sr04, Button* top_button, Button* bottom_button)
{
	hc_sr04_ = hc_sr04;
	top_button_ = top_button;
	bottom_button_ = bottom_button;

	constexpr uint32_t mask = GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL;
	gpio_set_irq_enabled_with_callback(gpio::HCSR04_ECHO, mask, true, isr);
	gpio_set_irq_enabled(gpio::TOP_BUTTON, mask, true);
	gpio_set_irq_enabled(gpio::BOTTOM_BUTTON, mask, true);
}

void IsrManager::isr(uint gpio, uint32_t event_mask)
{
	switch (gpio)
	{
	case gpio::HCSR04_ECHO:
		hc_sr04_->echo(event_mask);
		break;

	case gpio::TOP_BUTTON:
		top_button_->isr(event_mask);
		break;

	case gpio::BOTTOM_BUTTON:
		bottom_button_->isr(event_mask);
		break;

	default:
		break;
	}
}
}
