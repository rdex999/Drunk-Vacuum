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

#include <iostream>

#include <cmath>
#include <hardware/clocks.h>
#include <pico/stdlib.h>
#include <hardware/pwm.h>

static uint32_t pwm_setup_freq(uint slice, float freq_hz)
{
	const auto sys_clock = static_cast<float>(clock_get_hz(clk_sys));

	const float divider = std::max(1.0f, sys_clock / (freq_hz * 65536.0f));

	const uint32_t wrap = static_cast<uint32_t>(sys_clock / (divider * freq_hz)) - 1;

	pwm_set_clkdiv(slice, divider);
	pwm_set_wrap(slice, wrap);

	return wrap;
}

static void pwm_set_duty(uint gpio, uint32_t wrap, float duty)
{
	const float level = std::round(static_cast<float>(wrap) * duty);
	pwm_set_gpio_level(gpio, static_cast<uint16_t>(level));
}

static void position_servo(uint gpio, uint32_t wrap, float degrees)
{
	constexpr float max_rotation = 270.0;
	constexpr float usec_start = 500;
	constexpr float usec_end = 2500;
	constexpr float cycle_usec = 20 * 1000;

	const float frac = degrees / max_rotation;
	const float usec = (usec_end - usec_start) * frac + usec_start;
	const float duty = usec / cycle_usec;

	pwm_set_duty(gpio, wrap, duty);
}

int main()
{
	stdio_init_all();

	uint pin;
	while (true)
	{
		std::string pin_str;
		std::cout << "Enter servo PIN: ";
		std::getline(std::cin, pin_str);
		try
		{
			pin = std::stoi(pin_str);
			break;
		} catch (...)
		{
			std::cout << "Enter a valid integer bitch" << std::endl;
		}
	}

	gpio_set_function(pin, GPIO_FUNC_PWM);
	const uint slice = pwm_gpio_to_slice_num(pin);
	const uint32_t wrap = pwm_setup_freq(slice, 50);

	std::cout << "Using servo on pin " << pin << ". Slice " << slice << ", wrap " << wrap << std::endl;
	std::cout << "Initial position 135." << std::endl;
	position_servo(pin, wrap, 135);
	pwm_set_enabled(slice, true);

	while (true)
	{
		float position;
		std::string position_str;
		std::cout << "Enter position (0-270 degrees): ";
		std::getline(std::cin, position_str);
		try
		{
			position = std::stof(position_str);
		}
		catch (...)
		{
			std::cout << "Enter a valid number bitch" << std::endl;
			continue;
		}

		if (position < 0 || position > 270)
		{
			std::cout << "Wtf? yo enter something in a real range" << std::endl;
			continue;
		}

		position_servo(pin, wrap, position);
		std::cout << "Positioned servo to " << position << " degrees." << std::endl;
	}
	return 0;
}