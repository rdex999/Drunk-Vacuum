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

#include "drive.hpp"
#include "dv_lib/cinderson_vacuum.hpp"
#include "dv_lib/encoded_motor.hpp"
#include "dv_lib/hc_sr04.hpp"
#include "dv_lib/button.hpp"
#include "dv_lib/l29b.hpp"
#include "dv_lib/pwm_manager.hpp"
#include "dv_lib/error.hpp"
#include "dv_lib/servo.hpp"

#include "gpio.hpp"
#include "interface.hpp"
#include "isr_manager.hpp"
#include "global_state.hpp"
#include "navigator.hpp"
#include "scanner.hpp"
#include "vector.hpp"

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
	motor_right.flip_read_direction();

	HcSr04 ultrasonic(gpio::HCSR04_TRIG, gpio::HCSR04_ECHO);

	Servo horizontal_servo = Servo::create_sg90_270deg(pwm_manager, gpio::HORIZONTAL_SERVO, 135);
	Servo vertical_servo = Servo::create_sg90_270deg(pwm_manager, gpio::VERTICAL_SERVO, 135);

	CindersonVacuum vacuum(pwm_manager, gpio::VACUUM_PWM, gpio::VACUUM_ENABLE);

	Button top_button(gpio::TOP_BUTTON);
	Button bottom_button(gpio::BOTTOM_BUTTON);

	IsrManager::init(&ultrasonic, &top_button, &bottom_button);

	Interface interface(pwm_manager, top_button, bottom_button);
	Scanner scanner(ultrasonic, horizontal_servo, vertical_servo);

	sleep_ms(5 * 1000);
	Drive drive(motor_right, motor_left);
	Navigator::init(&scanner, &drive);

	// motor_left.spin_at_rpm(30);
	drive.linear_drive(0.3 * 100 * 10, 200, false);
	// drive.turn_by_high({-100, 100}, -1 * PI, 200);
	bool turned = false;
	int loops = 4;

	constexpr uint32_t freq_hz = 100;
	uint32_t tick_start_us = time_us_32();
	uint32_t delta_us = 1000000 / freq_hz;
	while (true)
	{
		if (Interface::Action action = interface.tick(); action != Interface::Action::none)
		{
			switch (action)
			{
			case Interface::Action::start:
				GlobalState::current = GlobalState::Action::cleanup;
				std::cout << "start" << std::endl;
				break;

			case Interface::Action::pause:
				GlobalState::current = GlobalState::Action::paused;
				std::cout << "pause" << std::endl;
				break;

			case Interface::Action::stop:
				GlobalState::current = GlobalState::Action::resting;
				std::cout << "stop" << std::endl;
				/* reset navigation and all */
				break;

			case Interface::Action::home:
				GlobalState::current = GlobalState::Action::going_home;
				std::cout << "home" << std::endl;
				break;

			case Interface::Action::reset:
				GlobalState::current = GlobalState::Action::resting;
				std::cout << "reset" << std::endl;
				/* Not implemented */
				break;

			default:
				ErrorService::fuck(Error::invalid_parameter, "Invalid interface action {}", static_cast<int>(action));
				break;
			}
		}

		// std::cout << "rpm " << motor_left.get_rpm(delta_us) << std::endl;
		Navigator::tick(delta_us);

		if (drive.task_finished() && turned && loops > 0)
		{
			turned = false;
			--loops;
			drive.linear_drive(0.3 * 100 * 10, 200, loops == 0);
		}
		if (drive.task_finished() && !turned && loops > 0)
		{
			turned = true;
			--loops;
			drive.turn_by_high({70, 70}, 1 * PI, 200, loops == 0);
		}

		const uint32_t tick_time_us = time_us_32() - tick_start_us;
		sleep_us(std::clamp(1000000 / freq_hz - tick_time_us, 0UL, 1000000 / freq_hz));

		const uint32_t now_us = time_us_32();
		delta_us = now_us - tick_start_us;
		tick_start_us = now_us;
	}

	return 0;
}