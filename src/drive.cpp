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

#include "drive.hpp"

namespace drunk_vacuum
{
Drive::Drive(EncodedMotor& right, EncodedMotor& left)
	: right_(right), left_(left)
{
}

void Drive::tick(uint32_t delta_us)
{


	left_.tick(delta_us);
	right_.tick(delta_us);
}

bool Drive::task_finished() const
{
	return task_ == Task::none;
}

void Drive::task_abort()
{
	task_ = Task::none;
}

void Drive::drive(float distance_mm, float speed_mm_sec)
{
}
} // drunk_vacuum