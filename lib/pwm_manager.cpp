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

#include <hardware/gpio.h>
#include <hardware/pwm.h>
#include <hardware/clocks.h>

#include "dv_lib/pwm_manager.hpp"

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
Pwm PwmManager::allocate(uint gpio, float freq_hz, float duty)
{
	if (duty > 1 || duty < 0)
		ErrorService::fuck(Error::invalid_parameter, "Invalid initial duty {}.", duty);

	if (freq_hz < 0)
		ErrorService::fuck(Error::invalid_parameter, "Invalid frequency {}.", freq_hz);

	const uint slice_num = pwm_gpio_to_slice_num(gpio);
	const uint channel = pwm_gpio_to_channel(gpio);
	const float divider = best_divider(freq_hz);
	const uint32_t wrap = calc_wrap(divider, freq_hz);

	if (slices_[slice_num].divider != divider && slices_[slice_num].divider != Slice::free_slice_divider)
		ErrorService::fuck(Error::pwm_unmatched_slice_freq, "Slice divider is {} but requested {}.", slices_[slice_num].divider, divider);

	if (!slices_[slice_num].channel_free[channel])
		ErrorService::fuck(Error::pwm_channel_allocated, "Channel {} on slice {} (gpio {}) is already allocated.", channel == 0 ? 'A' : 'B', slice_num, gpio);

	gpio_set_function(gpio, GPIO_FUNC_PWM);
	pwm_set_clkdiv(slice_num, divider);
	pwm_set_wrap(slice_num, wrap);

	const Pwm pwm = { gpio, wrap };
	pwm.set_duty(duty);

	if (slices_[slice_num].divider == Slice::free_slice_divider)
		pwm_set_enabled(slice_num, true);

	slices_[slice_num].divider = divider;
	slices_[slice_num].channel_free[channel] = false;

	return pwm;
}

float PwmManager::best_divider(float freq_hz)
{
	const auto sys_clock = static_cast<float>(clock_get_hz(clk_sys));
	return std::max(1.0f, sys_clock / (freq_hz * 65536.0f));
}

uint32_t PwmManager::calc_wrap(float divider, float freq_hz)
{
	const auto sys_clock = static_cast<float>(clock_get_hz(clk_sys));
	return static_cast<uint32_t>(sys_clock / (divider * freq_hz)) - 1;
}
}
