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

	bool led_on = true;
	while (true)
	{
		// std::cout << "Hello world!\nLED: " << led_on << "\n" << std::endl;
		cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_on);
		// ena.set_duty(100 * static_cast<float>(led_on));

		led_on ^= 1;
		// sleep_ms(1000);

		std::cout << "LEFT ON:\t " << left.revolutions() << std::endl;
		std::cout << "RIGHT ON:\t " << right.revolutions() << "\n" << std::endl;
		// std::cout << left.count() << std::endl;
		sleep_ms(1000 / 10);
	}

	return 0;
}