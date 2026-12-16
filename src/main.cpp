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
#include <pico/stdlib.h>
#include <pico/cyw43_arch.h>

#include "dv_lib/encoded_motor.hpp"
#include "dv_lib/l298n.hpp"
#include "dv_lib/pwm_manager.hpp"

using namespace drunk_vacuum;

int main()
{
	stdio_init_all();
	if (const int error = cyw43_arch_init(); error != 0)
	{
		std::cerr << "cyw43_arch_init Has failed with error code " << error << std::endl;
		return error;
	}

	constexpr uint gpio_in1 = 9;
	constexpr uint gpio_in2 = 8;
	constexpr uint gpio_ena = 5;

	PwmManager pwm_manager;

	EncodedMotor::load_pio();
	l298n driver(pwm_manager, gpio_ena, gpio_in1, gpio_in2, 7, 6, 4);
	driver.flip_dir_a();

	EncodedMotor left = EncodedMotor::create_jga25_370_77rpm(driver, 0, 18);
	EncodedMotor right = EncodedMotor::create_jga25_370_77rpm(driver, 1, 20);
	left.flip_read_direction();
	right.flip_read_direction();

	bool spin = true;
	float rpm = 70;
	left.spin_at_rpm(0);
	// left.spin_at_duty(1);

	// bool led_on = true;
	uint64_t last = time_us_64();
	float revs = 0;
	uint64_t reach = 0;
	const float tick_ms = 1000.0f / 50.0f;
	while (true)
	{
		// if (time_us_64() - last >= 1 * 60 * 1000000)
		// {
		// 	if (revs == 0)
		// 		revs = left.revolutions();
		// 	std::cout << "REVOLUTIONS " << revs << std::endl;
		// }

		// std::cout << left.delta_revolutions() / (tick_ms / 1000.0f / 60.0f) << std::endl;


		// cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
		// led_on ^= 1;

		if (time_us_64() - last > 5 * 1000000)
		{
			last = time_us_64();
			left.spin_at_rpm(rpm * static_cast<float>(spin));
			spin ^= true;
			reach = 0;
		}

		if (left.get_rpm() >= rpm - 1)
		{
			if (reach == 0)
				reach = time_us_64();

			std::cout << "REACHED BY " << static_cast<float>(reach - last) / 1000000.0f << std::endl;
		}

		left.tick();
		right.tick();
		sleep_ms(static_cast<uint32_t>(tick_ms));
	}

	return 0;
}