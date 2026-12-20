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

#include "gpio.hpp"
#include "dv_lib/cinderson_vacuum.hpp"
#include "dv_lib/encoded_motor.hpp"
#include "dv_lib/hc_sr04.hpp"
#include "dv_lib/button.hpp"
#include "dv_lib/isr_manager.hpp"
#include "dv_lib/l29b.hpp"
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

	PwmManager pwm_manager;

	EncodedMotor::load_pio();
	l29b drive_driver(pwm_manager, l29b::l298n_freq_hz, gpio::LEFT_DRIVE_ENA, gpio::LEFT_DRIVE_IN1, gpio::LEFT_DRIVE_IN2,
		gpio::RIGHT_DRIVE_IN3, gpio::RIGHT_DRIVE_IN4, gpio::RIGHT_DRIVE_ENB
	);
	drive_driver.flip_dir_a();

	l29b l293d(pwm_manager, l29b::l293d_freq_hz, gpio::SIDE_BRUSH_ENA, gpio::SIDE_BRUSH_IN1, gpio::SIDE_BRUSH_IN2,
		gpio::TURBO_BRUSH_IN3, gpio::TURBO_BRUSH_IN4, gpio::TURBO_BRUSH_ENB
	);

	EncodedMotor left = EncodedMotor::create_jga25_370_77rpm(drive_driver, 0, gpio::LEFT_DRIVE_ENCODER_A);
	EncodedMotor right = EncodedMotor::create_jga25_370_77rpm(drive_driver, 1, gpio::RIGHT_DRIVE_ENCODER_A);
	left.flip_read_direction();
	right.flip_read_direction();

	HcSr04 hc_sr04(gpio::HCSR04_TRIG, gpio::HCSR04_ECHO);

	CindersonVacuum vacuum(pwm_manager, gpio::VACUUM_PWM, gpio::VACUUM_ENABLE);


	// l293d.spin_a(1);
	// l293d.spin_b(1);

	// vacuum.power(0.2);
	// sleep_ms(4000);
	// vacuum.power(0);

	Button top_button(gpio::TOP_BUTTON);
	Button bottom_button(gpio::BOTTOM_BUTTON);

	Pwm led = pwm_manager.allocate(gpio::LED, 5000, 0);

	IsrManager::init(&hc_sr04, &top_button, &bottom_button);

	float duty = 0;
	float dir = 1;
	constexpr float tick_ms = 1000.0f / 100;
	while (true)
	{
		led.set_duty(duty);
		duty += 0.01f * dir;

		if (duty > 1 || duty < 0)
			dir *= -1;

		if (const uint32_t ms = top_button.read_press_ms(); ms != 0)
			std::cout << "Top button pressed for " << ms << "ms." << std::endl;

		if (const uint32_t ms = bottom_button.read_press_ms(); ms != 0)
			std::cout << "Bottom button pressed for " << ms << "ms." << std::endl;

		// left.tick();
		// right.tick();
		sleep_ms(static_cast<uint32_t>(tick_ms));
	}

	return 0;
}