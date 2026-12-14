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

	l298n driver(pwm_manager, gpio_ena, gpio_in1, gpio_in2, 7, 6, 4);
	driver.flip_dir_a();

	driver.spin_a(1);
	driver.spin_b(1);

	bool led_on = true;
	while (true)
	{
		std::cout << "Hello world!\nLED: " << led_on << "\n" << std::endl;
		cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
		// ena.set_duty(100 * static_cast<float>(led_on));

		led_on ^= 1;
		sleep_ms(1000);
	}

	return 0;
}