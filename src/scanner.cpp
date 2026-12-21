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

#include "scanner.hpp"

#include <cmath>

#include "dv_lib/error.hpp"

namespace drunk_vacuum
{
Scanner::Scanner(HcSr04& ultrasonic, Servo& horizontal, Servo& vertical)
	: ultrasonic_(ultrasonic), horizontal_(horizontal), vertical_(vertical)
{
	position_horizontal(horizontal_position_);
	position_vertical(Vertical::straight);
}

void Scanner::start_2d_scan(float start_deg, float end_deg)
{
	if (start_deg >= end_deg)
		ErrorService::fuck(Error::invalid_parameter, "Start position ({}) must be less (by value) than the end position ({}).", start_deg, end_deg);

	if (task_ != Task::none)
		ErrorService::fuck(Error::scan_already_running, "Cannot start a scan while a scan is running.");

	last_task_ = Task::none;
	task_ = Task::scan_2d;
	end_deg_ = end_deg;
	position_horizontal(start_deg);
	position_vertical(Vertical::straight);
}

bool Scanner::scan_ready() const
{
	if (last_task_ == Task::scan_2d)
		return task_ == Task::none && horizontal_position_ >= end_deg_;

	return task_ == Task::none && horizontal_position_ >= end_deg_ && vertical_position_ == Vertical::down;
}

float Scanner::read_mm(float horizontal_deg, Vertical vertical) const
{
	const auto vrt = static_cast<size_t>(vertical);
	if (horizontal_deg < 0 || horizontal_deg > 360 || vrt > 2)
		ErrorService::fuck(Error::invalid_parameter, "Invalid read position: horizontal {}, vertical {}.", horizontal_deg, vrt);

	return scan_result_[static_cast<size_t>(std::round(horizontal_deg / scan_degrees))][vrt];
}

void Scanner::tick()
{
	if (task_ == Task::none)
		return;

	switch (ultrasonic_.get_state())
	{
	case HcSr04::WAITING:
		return;

	case HcSr04::TIMEOUT:
		write_mm(horizontal_position_, vertical_position_, INFINITY);
		break;

	case HcSr04::NOT_STARTED:
		if (time_us_32() - last_pos_us_ > 200 * 1000)
			ultrasonic_.start_measure();
		return;

	case HcSr04::READY:
		write_mm(horizontal_position_, vertical_position_, ultrasonic_.read_measure_mm());
		break;
	}

	if (task_ == Task::scan_2d)
	{
		if (horizontal_position_ >= end_deg_)
		{
			last_task_ = task_;
			task_ = Task::none;
			return;
		}

		position_horizontal(horizontal_position_ + scan_degrees);
	}
	else
	{
		/* TODO: Support 3d scan */
	}
}

void Scanner::position_horizontal(float degrees)
{
	horizontal_position_ = degrees;
	const float pos = degrees * (3.0f / 4.0f);
	horizontal_.position(pos);
	last_pos_us_ = time_us_32();

	std::cout << "position " << degrees << ", servo at " << pos << std::endl;
}

void Scanner::position_vertical(Vertical position)
{
	vertical_position_ = position;

	switch (position)
	{
	case Vertical::down:
		vertical_.position(100);
		break;
	case Vertical::up:
		vertical_.position(150);
		break;
	case Vertical::straight:
		vertical_.position(vertical_mid);
		break;
	}
}

void Scanner::write_mm(float horizontal_deg, Vertical vertical, float value)
{
	const auto vrt = static_cast<size_t>(vertical);
	if (horizontal_deg < 0 || horizontal_deg > 360 || vrt > 2)
		ErrorService::fuck(Error::invalid_parameter, "Invalid read position: horizontal {}, vertical {}.", horizontal_deg, vrt);

	scan_result_[static_cast<size_t>(std::round(horizontal_deg / scan_degrees))][vrt] = value;
}
} // drunk_vacuum