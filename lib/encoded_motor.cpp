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

#include "dv_lib/encoded_motor.hpp"

#include <hardware/pio.h>
#include <quadrature_encoder.pio.h>

#include <hardware/timer.h>

#include "dv_lib/error.hpp"

static auto pio_s = pio0;

namespace drunk_vacuum
{
EncodedMotor::EncodedMotor(l29b& driver, l29b::Channel channel, uint enc_first_gpio, float max_rpm, float reduction_ratio, uint ticks_per_motor_spin)
	: driver_(driver), driver_channel_(channel), enc_a_gpio_(enc_first_gpio), enc_b_gpio_(enc_first_gpio + 1),
		max_rpm_(max_rpm), reduction_ratio_(reduction_ratio), ticks_per_motor_spin_(ticks_per_motor_spin)
{
	state_machine_ = pio_claim_unused_sm(pio_s, false);
	if (state_machine_ < 0)
		ErrorService::fuck(Error::out_of_state_machines, "No state machine is free.");

	quadrature_encoder_program_init(pio_s, state_machine_, enc_a_gpio_, 0);
}

void EncodedMotor::load_pio()
{
	if (!pio_can_add_program_at_offset(pio_s, &quadrature_encoder_program, 0))
		ErrorService::fuck(Error::cannot_add_pio_program, "Cannot add quadrature encoder program at offset 0.");

	pio_add_program_at_offset(pio_s, &quadrature_encoder_program, 0);
}

EncodedMotor EncodedMotor::create_jga25_370_77rpm(l29b& driver, l29b::Channel channel, uint enc_first_gpio)
{
	return { driver, channel, enc_first_gpio, 77, 78, 11 };
}

void EncodedMotor::flip_read_direction()
{
	count_direction_ *= -1;
}

void EncodedMotor::tick(uint32_t delta_us)
{
	if (requested_rpm_ != no_rpm_val)
		rpm_pi_duty(delta_us);

	const int32_t new_cnt = count();
	delta_count_ = new_cnt - current_count_;
	current_count_ = new_cnt;
}

int32_t EncodedMotor::count() const
{
	return quadrature_encoder_get_count(pio_s, state_machine_) * count_direction_;
}

int32_t EncodedMotor::delta_count() const
{
	return delta_count_;
}

float EncodedMotor::revolutions() const
{
	return count_to_revolutions(count());
}

void EncodedMotor::spin_at_rpm(float rpm)
{
	requested_rpm_ = rpm;
	// integral_error_ = 0;
}

void EncodedMotor::spin_at_duty(float duty)
{
	driver_.spin(driver_channel_, duty);
	requested_rpm_ = no_rpm_val;
}

float EncodedMotor::delta_revolutions() const
{
	return count_to_revolutions(delta_count());
}

float EncodedMotor::get_rpm(uint32_t delta_us) const
{
	const float dt_min = static_cast<float>(delta_us) / 1000000.0f / 60.0f;
	const float rounds = delta_revolutions();
	return rounds / dt_min;
}

float EncodedMotor::count_to_revolutions(int32_t cnt) const
{
	const float r = 1.0f / reduction_ratio_;
	return ((static_cast<float>(cnt) / static_cast<float>(ticks_per_motor_spin_)) * r) / 4.0f;
}

void EncodedMotor::rpm_pi_duty(uint32_t delta_us)
{
	constexpr float kp = 0.6;
	constexpr float ki = 40;

	const float dt_sec = static_cast<float>(delta_us) / 1000000.0f;
	const float actual_rpm = get_rpm(delta_us);
	const float error = requested_rpm_ / max_rpm_ - actual_rpm / max_rpm_;
	const float integral = integral_error_ + error * dt_sec;

	const float output = kp * error + ki * integral;

	if ((integral < integral_error_ && output >= -1.0f) || (integral > integral_error_ && output <= 1.0f))
		integral_error_ = integral;

	driver_.spin(driver_channel_, std::clamp(output, -1.0f, 1.0f));

	// std::cout << "INTEGRAL: " << integral << std::endl;
	// std::cout << "DUTY: " << output << "\n" << std::endl;
}
}
