// Copyright 2026 David Weizman
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//		http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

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
}
