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

#include <pico/stdlib.h>

#include "dv_lib/l29b.hpp"

namespace drunk_vacuum
{
l29b::l29b(PwmManager& pwm_manager, float freq_hz, uint ena_gpio, uint in1_gpio, uint in2_gpio, uint in3_gpio, uint in4_gpio, uint enb_gpio)
		: frequency_hz_(freq_hz), ena_(pwm_manager.allocate(ena_gpio, freq_hz, 0)),
			enb_(pwm_manager.allocate(enb_gpio, freq_hz, 0)),
			in1_gpio_(in1_gpio), in2_gpio_(in2_gpio), in3_gpio_(in3_gpio), in4_gpio_(in4_gpio)
{
	gpio_init(in1_gpio_);
	gpio_init(in2_gpio_);
	gpio_init(in3_gpio_);
	gpio_init(in4_gpio_);

	gpio_set_dir(in1_gpio_, GPIO_OUT);
	gpio_set_dir(in2_gpio_, GPIO_OUT);
	gpio_set_dir(in3_gpio_, GPIO_OUT);
	gpio_set_dir(in4_gpio_, GPIO_OUT);
}

void l29b::spin_a(float speed_frac) const
{
	spin(CHANNEL_A, speed_frac);
}

void l29b::spin_b(float speed_frac) const
{
	spin(CHANNEL_B, speed_frac);
}

void l29b::spin(Channel channel, float speed_frac) const
{
	if (speed_frac < min_duty && speed_frac > -min_duty)
		return stop(channel);

	if (channel == CHANNEL_A)
	{
		set_direction(CHANNEL_A, speed_frac > 0);
		ena_.set_duty(std::abs(speed_frac));
	}
	else
	{
		set_direction(CHANNEL_B, speed_frac > 0);
		enb_.set_duty(std::abs(speed_frac));
	}
}

void l29b::flip_dir_a()
{
	direction_a ^= true;
}

void l29b::flip_dir_b()
{
	direction_b ^= true;
}

void l29b::set_direction(Channel channel, bool forward) const
{
	if (channel == CHANNEL_A)
	{
		gpio_put(in1_gpio_, forward ^ direction_a);
		gpio_put(in2_gpio_, !forward ^ direction_a);
	}
	else
	{
		gpio_put(in3_gpio_, !forward ^ direction_b);
		gpio_put(in4_gpio_, forward ^ direction_b);
	}
}

void l29b::stop(Channel channel) const
{
	if (channel == CHANNEL_A)
	{
		gpio_put(in1_gpio_, false);
		gpio_put(in2_gpio_, false);
	}
	else
	{
		gpio_put(in3_gpio_, false);
		gpio_put(in4_gpio_, false);
	}
}
}
