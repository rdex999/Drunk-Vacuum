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

#include "dv_lib/error.hpp"

#include <iostream>
#include <pico/cyw43_arch.h>

namespace drunk_vacuum
{
void ErrorService::init()
{
	if (const int error = cyw43_arch_init(); error != 0)
	{
		/* Sleep tight */
		while (true)
		{
			std::cerr << "cyw43_arch_init Has failed with error code " << error << "." << std::endl;
			sleep_ms(1000);
		}
	}
}

void ErrorService::fuck_impl(Error error, const char* file, uint line, const char* msg)
{
	constexpr uint32_t error_break_ms = 2 * 1000;
	constexpr uint32_t on_ms = 60;
	constexpr uint32_t off_ms = 400;

	// const char* msg = static_cast<const char*>(msg_ptr);
	const int code = static_cast<int>(error);
	while (true)
	{
		std::cerr << "Got fucked. Code " << code << ". At: " << file << ":" << line << "\n";
		std::cerr << "Sayed: \"" << msg << "\"\n" << std::endl;

		bool on = true;
		for (int i = 0; i < code * 2; ++i)
		{
			cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, on);
			sleep_ms(on ? on_ms : off_ms);
			on ^= 1;
		}

		sleep_ms(error_break_ms);
	}
}
}
