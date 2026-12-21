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

#include "gpio.hpp"
#include "interface.hpp"
#include "dv_lib/cinderson_vacuum.hpp"
#include "dv_lib/encoded_motor.hpp"
#include "dv_lib/hc_sr04.hpp"
#include "dv_lib/button.hpp"
#include "isr_manager.hpp"
#include "dv_lib/l29b.hpp"
#include "dv_lib/pwm_manager.hpp"
#include "dv_lib/error.hpp"
#include "dv_lib/servo.hpp"

using namespace drunk_vacuum;

int main()
{
	stdio_init_all();

	GlobalState::current = GlobalState::Action::resting;
	ErrorService::init();

	PwmManager pwm_manager;

	EncodedMotor::load_pio();
	l29b drive_driver(pwm_manager, l29b::l298n_freq_hz, gpio::LEFT_DRIVE_ENA, gpio::LEFT_DRIVE_IN1, gpio::LEFT_DRIVE_IN2,
		gpio::RIGHT_DRIVE_IN3, gpio::RIGHT_DRIVE_IN4, gpio::RIGHT_DRIVE_ENB
	);
	drive_driver.flip_dir_a();

	l29b l293d(pwm_manager, l29b::l293d_freq_hz, gpio::SIDE_BRUSH_ENA, gpio::SIDE_BRUSH_IN1, gpio::SIDE_BRUSH_IN2,
		gpio::TURBO_BRUSH_IN3, gpio::TURBO_BRUSH_IN4, gpio::TURBO_BRUSH_ENB
	);

	EncodedMotor motor_left = EncodedMotor::create_jga25_370_77rpm(drive_driver, l29b::Channel::CHANNEL_A, gpio::LEFT_DRIVE_ENCODER_A);
	EncodedMotor motor_right = EncodedMotor::create_jga25_370_77rpm(drive_driver, l29b::Channel::CHANNEL_B, gpio::RIGHT_DRIVE_ENCODER_A);
	motor_left.flip_read_direction();
	motor_right.flip_read_direction();

	HcSr04 ultrasonic(gpio::HCSR04_TRIG, gpio::HCSR04_ECHO);

	Servo horizontal_servo = Servo::create_sg90_270deg(pwm_manager, gpio::HORIZONTAL_SERVO, 135);
	Servo vertical_servo = Servo::create_sg90_270deg(pwm_manager, gpio::VERTICAL_SERVO, 135);

	CindersonVacuum vacuum(pwm_manager, gpio::VACUUM_PWM, gpio::VACUUM_ENABLE);

	Button top_button(gpio::TOP_BUTTON);
	Button bottom_button(gpio::BOTTOM_BUTTON);

	Pwm led = pwm_manager.allocate(gpio::LED, 5000, 0);

	IsrManager::init(&ultrasonic, &top_button, &bottom_button);

	Interface interface(top_button, bottom_button);

	constexpr uint32_t frequency_hz = 100;
	while (true)
	{
		if (Interface::Action action = interface.tick(); action != Interface::Action::none)
			std::cout << "Action " << static_cast<int>(action) << std::endl;

		motor_left.tick();
		motor_right.tick();
		sleep_ms(1000 / frequency_hz);
	}

	return 0;
}