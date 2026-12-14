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

#include "pwm/pwm_manager.hpp"

using namespace drunk_vacuum;

static float servo_duty(float degrees)
{
	constexpr float max_rotation = 270.0;
	constexpr float usec_start = 500;
	constexpr float usec_end = 2500;
	constexpr float cycle_usec = 20 * 1000;

	const float frac = degrees / max_rotation;
	const float usec = (usec_end - usec_start) * frac + usec_start;

	return usec / cycle_usec;
}

static void position_servo(const Pwm& pwm, float degrees)
{
	pwm.set_duty(servo_duty(degrees));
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

	std::cout << "Using servo on pin " << pin << std::endl;
	std::cout << "Initial position 135." << std::endl;

	PwmManager pwm_manager;
	Pwm servo_pwm = pwm_manager.allocate(pin, 50, servo_duty(135));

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

		position_servo(servo_pwm, position);
		std::cout << "Positioned servo to " << position << " degrees." << std::endl;
	}
	return 0;
}