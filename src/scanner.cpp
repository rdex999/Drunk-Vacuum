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

	scan_result_.fill({});
	last_task_ = Task::none;
	task_ = Task::scan_2d;
	end_deg_ = end_deg;
	result_ready_ = false;
	position_horizontal(start_deg);
	position_vertical(Vertical::straight);
}

void Scanner::start_3d_scan(float start_deg, float end_deg)
{
	if (start_deg >= end_deg)
		ErrorService::fuck(Error::invalid_parameter, "Start position ({}) must be less (by value) than the end position ({}).", start_deg, end_deg);

	if (task_ != Task::none)
		ErrorService::fuck(Error::scan_already_running, "Cannot start a scan while a scan is running.");

	scan_result_.fill({});
	last_task_ = Task::none;
	task_ = Task::scan_3d;
	end_deg_ = end_deg;
	vertical_up_direction_ = false;
	result_ready_ = false;
	position_horizontal(start_deg);
	position_vertical(Vertical::up);
}

bool Scanner::scan_ready() const
{
	return result_ready_;
}

float Scanner::read_mm(float horizontal_deg, Vertical vertical) const
{
	const auto ver_idx = static_cast<size_t>(vertical);
	const auto hor_idx = static_cast<size_t>(std::round(horizontal_deg / scan_degrees));

	if (task_ != Task::none)
		ErrorService::fuck(Error::scan_already_running, "Cannot read scan result while scanning.");

	if (horizontal_deg < 0 || horizontal_deg > 360 || ver_idx > 2)
		ErrorService::fuck(Error::invalid_parameter, "Invalid read position: horizontal {}, vertical {}.", horizontal_deg, ver_idx);

	return scan_result_[hor_idx][ver_idx];
}

void Scanner::tick()
{
	if (task_ == Task::none)
		return;

	switch (ultrasonic_.get_state())
	{
	case HcSr04::WAITING:
	case HcSr04::TIMEOUT:
		return;

	case HcSr04::NOT_STARTED:
		if (horizontal_.positioned() && vertical_.positioned())
			ultrasonic_.start_measure();
		return;

	case HcSr04::READY:
		write_mm(horizontal_position_, vertical_position_, ultrasonic_.read_measure_mm());
		break;
	}

	if (task_ == Task::scan_2d)
	{
		if (is_horizontal_end())
		{
			last_task_ = task_;
			task_ = Task::none;
			result_ready_ = true;
			return;
		}

		position_horizontal(horizontal_position_ + scan_degrees);
	}
	else
	{
		if (is_horizontal_end() && is_vertical_end())
		{
			last_task_ = task_;
			task_ = Task::none;
			result_ready_ = true;
			return;
		}

		if (is_vertical_end())
		{
			vertical_up_direction_ ^= 1;
			position_horizontal(horizontal_position_ + scan_degrees);
		}
		else
		{
			if (vertical_up_direction_)
				position_vertical(static_cast<Vertical>(static_cast<size_t>(vertical_position_) + 1));
			else
				position_vertical(static_cast<Vertical>(static_cast<size_t>(vertical_position_) - 1));
		}
	}
}

void Scanner::position_horizontal(float degrees)
{
	horizontal_position_ = degrees;
	const float pos = degrees * (3.0f / 4.0f);
	horizontal_.position(pos);
}

void Scanner::position_vertical(Vertical position)
{
	vertical_position_ = position;

	switch (position)
	{
	case Vertical::down:
		vertical_.position(vertical_mid - vertical_down_degrees);
		break;
	case Vertical::up:
		vertical_.position(vertical_mid + vertical_up_degrees);
		break;
	case Vertical::straight:
		vertical_.position(vertical_mid);
		break;
	}
}

void Scanner::write_mm(float horizontal_deg, Vertical vertical, float value)
{
	const auto ver_idx = static_cast<size_t>(vertical);
	const auto hor_idx = static_cast<size_t>(std::round(horizontal_deg / scan_degrees));

	if (horizontal_deg < 0 || horizontal_deg > 360 || ver_idx > 2)
		ErrorService::fuck(Error::invalid_parameter, "Invalid read position: horizontal {}, vertical {}.", horizontal_deg, ver_idx);

	scan_result_[hor_idx][ver_idx] = value;
}

bool Scanner::is_vertical_end() const
{
	constexpr float down_scan = 80.0f/ 2.0f;

	if (horizontal_position_ >= 180 - down_scan && horizontal_position_ <= 180 + down_scan)
		return (vertical_position_ == Vertical::up && vertical_up_direction_) ||
			(vertical_position_ == Vertical::down && !vertical_up_direction_);

	return (vertical_position_ == Vertical::up && vertical_up_direction_) ||
		(vertical_position_ <= Vertical::straight && !vertical_up_direction_);
}

bool Scanner::is_horizontal_end() const
{
	return horizontal_position_ >= end_deg_ - 1;
}
} // drunk_vacuum