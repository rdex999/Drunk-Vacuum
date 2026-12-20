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

#include "dv_lib/types.hpp"


namespace drunk_vacuum::gpio
{
constexpr uint HORIZONTAL_SERVO = 3;
constexpr uint VERTICAL_SERVO = 2;
constexpr uint LEFT_DRIVE_ENA = 5;
constexpr uint LEFT_DRIVE_IN1 = 9;
constexpr uint LEFT_DRIVE_IN2 = 8;
constexpr uint LEFT_DRIVE_ENCODER_A = 18;
constexpr uint LEFT_DRIVE_ENCODER_B = LEFT_DRIVE_ENCODER_A + 1;
constexpr uint RIGHT_DRIVE_IN3 = 7;
constexpr uint RIGHT_DRIVE_IN4 = 6;
constexpr uint RIGHT_DRIVE_ENB = 4;
constexpr uint RIGHT_DRIVE_ENCODER_A = 20;
constexpr uint RIGHT_DRIVE_ENCODER_B = RIGHT_DRIVE_ENCODER_A + 1;
constexpr uint HCSR04_TRIG = 16;
constexpr uint HCSR04_ECHO = 17;
constexpr uint SIDE_BRUSH_ENA = 0;
constexpr uint SIDE_BRUSH_IN1 = 11;
constexpr uint SIDE_BRUSH_IN2 = 13;
constexpr uint TURBO_BRUSH_ENB = 1;
constexpr uint TURBO_BRUSH_IN3 = 15;
constexpr uint TURBO_BRUSH_IN4 = 14;
constexpr uint VACUUM_ENABLE = 22;
constexpr uint VACUUM_PWM = 10;
constexpr uint LED = 12;
constexpr uint TOP_BUTTON = 27;
constexpr uint BOTTOM_BUTTON = 26;
}
