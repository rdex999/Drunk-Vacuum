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

#pragma once

#include <format>
#include <source_location>

namespace drunk_vacuum
{
enum class Error : uint8_t
{
	none = 0,
	cooked,
	invalid_parameter,
	pwm_unmatched_slice_freq,
	pwm_channel_allocated,
	out_of_state_machines,
	cannot_add_pio_program,
	scan_already_running,
	unsuitable_vector,
	already_driving,
};

class ErrorService
{
public:
	static void init();

	template <typename... Args>
	struct FormatLoc
	{
		std::format_string<Args...> fmt;
		std::source_location loc;

		template <typename T>
		requires std::convertible_to<const T&, std::string_view>
		consteval FormatLoc(const T& str, std::source_location location = std::source_location::current())
			: fmt(str), loc(location)
		{
		}
	};

	/**
	 * Call this when ur cooked and kinda cant do anything.
	 * This essentially JMP's to a hell loop.
	 * @tparam Args Type of the argument in fmt
	 * @param error The type of shit that happened.
	 * @param format The error message format string.
	 * @param args Arguments for the error message format.
	 */
	template <typename... Args>
	[[noreturn]]
	static void fuck(Error error, FormatLoc<std::type_identity_t<Args>...> format, Args&&... args);
private:
	[[noreturn]]
	static void fuck_impl(Error error, const char* file, uint line, const char* msg);
};

template<typename ... Args>
void ErrorService::fuck(Error error, FormatLoc<std::type_identity_t<Args>...> format, Args&&... args)
{
	char buffer[256];
	const auto result = std::format_to_n(buffer, sizeof(buffer) - 1, format.fmt, std::forward<Args>(args)...);
	*result.out = '\0';

	fuck_impl(error, format.loc.file_name(), format.loc.line(), buffer);
}
}
