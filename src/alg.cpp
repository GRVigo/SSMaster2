/*  This file is part of "CubeR"

	Copyright (C) 2024 German Ramos Rodriguez

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.

	German Ramos Rodriguez
	Vigo, Spain
	<mailto:grvigo@hotmail.com>
*/

#include "alg.h"

#include <algorithm>
#include <random>

namespace cubeR {
	/*
	// Array to get the identity steps (used as template for other arrays)
	const std::array<alg::steps, 256ul> alg::stepsIdentity = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::S,		steps::Sp,		steps::S2,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::z,		steps::zp,		steps::z2,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	*/
	// Array to get inverted steps
	const std::array<alg::steps, 256u> alg::stepsInverted = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Up,		steps::U,		steps::U2,
		steps::ERR,		steps::Fp,		steps::F,		steps::F2,		steps::ERR,		steps::Rp,		steps::R,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Dp,		steps::D,		steps::D2,
		steps::ERR,		steps::Bp,		steps::B,		steps::B2,		steps::ERR,		steps::Lp,		steps::L,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::up,		steps::u,		steps::u2,
		steps::ERR,		steps::fp,		steps::f,		steps::f2,		steps::ERR,		steps::rp,		steps::r,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::dp,		steps::d,		steps::d2,
		steps::ERR,		steps::bp,		steps::b,		steps::b2,		steps::ERR,		steps::lp,		steps::l,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::Sp,		steps::S,		steps::S2,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::zp,		steps::z,		steps::z2,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after y rotation
	const std::array<alg::steps, 256u> alg::steps_y = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::L,		steps::Lp,		steps::L2,		steps::ERR,		steps::F,		steps::Fp,		steps::F2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::R,		steps::Rp,		steps::R2,		steps::ERR,		steps::B,		steps::Bp,		steps::B2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::l,		steps::lp,		steps::l2,		steps::ERR,		steps::f,		steps::fp,		steps::f2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::r,		steps::rp,		steps::r2,		steps::ERR,		steps::b,		steps::bp,		steps::b2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::M,		steps::Mp,		steps::M2,		steps::ERR,		steps::Sp,		steps::S,		steps::S2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::xp,		steps::x,		steps::x2,		steps::ERR,		steps::z,		steps::zp,		steps::z2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after y' rotation
	const std::array<alg::steps, 256u> alg::steps_yp = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::R,		steps::Rp,		steps::R2,		steps::ERR,		steps::B,		steps::Bp,		steps::B2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::L,		steps::Lp,		steps::L2,		steps::ERR,		steps::F,		steps::Fp,		steps::F2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::r,		steps::rp,		steps::r2,		steps::ERR,		steps::b,		steps::bp,		steps::b2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::l,		steps::lp,		steps::l2,		steps::ERR,		steps::f,		steps::fp,		steps::f2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::Mp,		steps::M,		steps::M2,		steps::ERR,		steps::S,		steps::Sp,		steps::S2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::x,		steps::xp,		steps::x2,		steps::ERR,		steps::zp,		steps::z,		steps::z2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after y2 rotation
	const std::array<alg::steps, 256u> alg::steps_y2 = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::Sp,		steps::S,		steps::S2,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::zp,		steps::z,		steps::z2,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after z rotation
	const std::array<alg::steps, 256u> alg::steps_z = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::S,		steps::Sp,		steps::S2,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::z,		steps::zp,		steps::z2,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after z' rotation
	const std::array<alg::steps, 256u> alg::steps_zp = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::S,		steps::Sp,		steps::S2,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::z,		steps::zp,		steps::z2,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after z2 rotation
	const std::array<alg::steps, 256u> alg::steps_z2 = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::S,		steps::Sp,		steps::S2,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::z,		steps::zp,		steps::z2,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};
	
	// Array to get steps after x rotation
	const std::array<alg::steps, 256u> alg::steps_x = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::B,		steps::Bp,		steps::B2,
		steps::ERR,		steps::U,		steps::Up,		steps::U2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::F,		steps::Fp,		steps::F2,
		steps::ERR,		steps::D,		steps::Dp,		steps::D2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::b,		steps::bp,		steps::b2,
		steps::ERR,		steps::u,		steps::up,		steps::u2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::f,		steps::fp,		steps::f2,
		steps::ERR,		steps::d,		steps::dp,		steps::d2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::S,		steps::Sp,		steps::S2,
		steps::ERR,		steps::Ep,		steps::E,		steps::E2,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::zp,		steps::z,		steps::z2,
		steps::ERR,		steps::y,		steps::yp,		steps::y2,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get steps after x' rotation
	const std::array<alg::steps, 256u> alg::steps_xp = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::F,		steps::Fp,		steps::F2,
		steps::ERR,		steps::D,		steps::Dp,		steps::D2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::B,		steps::Bp,		steps::B2,
		steps::ERR,		steps::U,		steps::Up,		steps::U2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::f,		steps::fp,		steps::f2,
		steps::ERR,		steps::d,		steps::dp,		steps::d2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::b,		steps::bp,		steps::b2,
		steps::ERR,		steps::u,		steps::up,		steps::u2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Sp,		steps::S,		steps::S2,
		steps::ERR,		steps::E,		steps::Ep,		steps::E2,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::z,		steps::zp,		steps::z2,
		steps::ERR,		steps::yp,		steps::y,		steps::y2,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get steps after x2 rotation
	const std::array<alg::steps, 256u> alg::steps_x2 = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::D,		steps::Dp,		steps::D2,
		steps::ERR,		steps::B,		steps::Bp,		steps::B2,		steps::ERR,		steps::R,		steps::Rp,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::U,		steps::Up,		steps::U2,
		steps::ERR,		steps::F,		steps::Fp,		steps::F2,		steps::ERR,		steps::L,		steps::Lp,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::d,		steps::dp,		steps::d2,
		steps::ERR,		steps::b,		steps::bp,		steps::b2,		steps::ERR,		steps::r,		steps::rp,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::u,		steps::up,		steps::u2,
		steps::ERR,		steps::f,		steps::fp,		steps::f2,		steps::ERR,		steps::l,		steps::lp,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::Sp,		steps::S,		steps::S2,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::zp,		steps::z,		steps::z2,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get the mirror steps in UD (y) direction
	const std::array<alg::steps, 256u> alg::stepsMirror_y = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Dp,		steps::D,		steps::D2,
		steps::ERR,		steps::Fp,		steps::F,		steps::F2,		steps::ERR,		steps::Rp,		steps::R,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Up,		steps::U,		steps::U2,
		steps::ERR,		steps::Bp,		steps::B,		steps::B2,		steps::ERR,		steps::Lp,		steps::L,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::dp,		steps::d,		steps::d2,
		steps::ERR,		steps::fp,		steps::f,		steps::f2,		steps::ERR,		steps::rp,		steps::r,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::up,		steps::u,		steps::u2,
		steps::ERR,		steps::bp,		steps::b,		steps::b2,		steps::ERR,		steps::lp,		steps::l,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::E,		steps::Ep,		steps::E2,
		steps::ERR,		steps::Sp,		steps::S,		steps::S2,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::y,		steps::yp,		steps::y2,
		steps::ERR,		steps::zp,		steps::z,		steps::z2,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get the mirror steps in FB (z) direction
	const std::array<alg::steps, 256u> alg::stepsMirror_z = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Up,		steps::U,		steps::U2,
		steps::ERR,		steps::Bp,		steps::B,		steps::B2,		steps::ERR,		steps::Rp,		steps::R,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Dp,		steps::D,		steps::D2,
		steps::ERR,		steps::Fp,		steps::F,		steps::F2,		steps::ERR,		steps::Lp,		steps::L,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::up,		steps::u,		steps::u2,
		steps::ERR,		steps::bp,		steps::b,		steps::b2,		steps::ERR,		steps::rp,		steps::r,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::dp,		steps::d,		steps::d2,
		steps::ERR,		steps::fp,		steps::f,		steps::f2,		steps::ERR,		steps::lp,		steps::l,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::S,		steps::Sp,		steps::S2,		steps::ERR,		steps::Mp,		steps::M,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::z,		steps::zp,		steps::z2,		steps::ERR,		steps::xp,		steps::x,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get the mirror steps in RL (x) direction
	const std::array<alg::steps, 256u> alg::stepsMirror_x = {
		steps::NONE,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Up,		steps::U,		steps::U2,
		steps::ERR,		steps::Fp,		steps::F,		steps::F2,		steps::ERR,		steps::Lp,		steps::L,		steps::L2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Dp,		steps::D,		steps::D2,
		steps::ERR,		steps::Bp,		steps::B,		steps::B2,		steps::ERR,		steps::Rp,		steps::R,		steps::R2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::up,		steps::u,		steps::u2,
		steps::ERR,		steps::fp,		steps::f,		steps::f2,		steps::ERR,		steps::lp,		steps::l,		steps::l2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::dp,		steps::d,		steps::d2,
		steps::ERR,		steps::bp,		steps::b,		steps::b2,		steps::ERR,		steps::rp,		steps::r,		steps::r2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::Ep,		steps::E,		steps::E2,
		steps::ERR,		steps::Sp,		steps::S,		steps::S2,		steps::ERR,		steps::M,		steps::Mp,		steps::M2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::yp,		steps::y,		steps::y2,
		steps::ERR,		steps::zp,		steps::z,		steps::z2,		steps::ERR,		steps::x,		steps::xp,		steps::x2,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::OPEN,	steps::CLOSE,	steps::CLOSE_2,	steps::CLOSE_3,	steps::CLOSE_4,	steps::CLOSE_5,	steps::CLOSE_6,	steps::CLOSE_7,
		steps::CLOSE_8,	steps::CLOSE_9,	steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,
		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR,		steps::ERR
	};

	// Array to get a step in equivalent three single steps
	const std::array<alg::steps[3], 256u> alg::stepsSubst =	{ {
		{ steps::NONE, steps::NONE, steps::NONE }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::U,    steps::NONE, steps::NONE }, { steps::Up,   steps::NONE, steps::NONE }, { steps::U2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::F,    steps::NONE, steps::NONE }, { steps::Fp,   steps::NONE, steps::NONE }, { steps::F2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::R,    steps::NONE, steps::NONE }, { steps::Rp,   steps::NONE, steps::NONE }, { steps::R2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::D,    steps::NONE, steps::NONE }, { steps::Dp,   steps::NONE, steps::NONE }, { steps::D2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::B,    steps::NONE, steps::NONE }, { steps::Bp,   steps::NONE, steps::NONE }, { steps::B2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::L,    steps::NONE, steps::NONE }, { steps::Lp,   steps::NONE, steps::NONE }, { steps::L2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::D,    steps::y,    steps::NONE }, { steps::Dp,   steps::yp,   steps::NONE }, { steps::D2,   steps::y2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::B,    steps::z,    steps::NONE }, { steps::Bp,   steps::zp,   steps::NONE }, { steps::B2,   steps::z2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::L,    steps::x,    steps::NONE }, { steps::Lp,   steps::xp,   steps::NONE }, { steps::L2,   steps::x2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::U,    steps::yp,   steps::NONE }, { steps::Up,   steps::y,    steps::NONE }, { steps::U2,   steps::y2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::F,    steps::zp,   steps::NONE }, { steps::Fp,   steps::z,    steps::NONE }, { steps::F2,   steps::z2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::R,    steps::xp,   steps::NONE }, { steps::Rp,   steps::x,    steps::NONE }, { steps::R2,   steps::x2,   steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::U,    steps::Dp,   steps::yp   }, { steps::Up,   steps::D,    steps::y    }, { steps::U2,   steps::D2,   steps::y2   },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::Fp,   steps::B,    steps::z    }, { steps::F,    steps::Bp,   steps::zp   }, { steps::F2,   steps::B2,   steps::z2   },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::R,    steps::Lp,   steps::xp   }, { steps::Rp,   steps::L,    steps::x    }, { steps::R2,   steps::L2,   steps::x2   },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::y,    steps::NONE, steps::NONE }, { steps::yp,   steps::NONE, steps::NONE }, { steps::y2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::z,    steps::NONE, steps::NONE }, { steps::zp,   steps::NONE, steps::NONE }, { steps::z2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::x,    steps::NONE, steps::NONE }, { steps::xp,   steps::NONE, steps::NONE }, { steps::x2,   steps::NONE, steps::NONE },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::OPEN, steps::NONE, steps::NONE }, { steps::CLOSE, steps::NONE, steps::NONE }, { steps::CLOSE_2, steps::NONE, steps::NONE }, { steps::CLOSE_3, steps::NONE, steps::NONE },
		{ steps::CLOSE_4, steps::NONE, steps::NONE }, { steps::CLOSE_5, steps::NONE, steps::NONE }, { steps::CLOSE_6, steps::NONE, steps::NONE }, { steps::CLOSE_7, steps::NONE, steps::NONE },
		{ steps::CLOSE_8, steps::NONE, steps::NONE }, { steps::CLOSE_9, steps::NONE, steps::NONE }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  },
		{ steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }, { steps::ERR,  steps::ERR,  steps::ERR  }
	} };
	
	// Array with all steps texts
	const std::array<char[3], 256u> alg::stepTexts = {
		"NO",		"ER",		"ER",		"ER",		"ER",		"U",		"U'",		"U2",
		"ER",		"F",		"F'",		"F2",		"ER",		"R",		"R'",		"R2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"D",		"D'",		"D2",
		"ER",		"B",		"B'",		"B2",		"ER",		"L",		"L'",		"L2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"u",		"u'",		"u2",
		"ER",		"f",		"f'",		"f2",		"ER",		"r",		"r'",		"r2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"d",		"d'",		"d2",
		"ER",		"b",		"b'",		"b2",		"ER",		"l",		"l'",		"l2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"E",		"E'",		"E2",
		"ER",		"S",		"S'",		"S2",		"ER",		"M",		"M'",		"M2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"y",		"y'",		"y2",
		"ER",		"z",		"z'",		"z2",		"ER",		"x",		"x'",		"x2",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"(",		")",		")2",		")3",		")4",		")5",		")6",		")7",
		")8",		")9",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",
		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER",		"ER"
	};

	const std::array<char[4], 5u> alg::metricTexts = {
		"HTM", "QTM", "STM", "ATM", "ETM"
	};

	const alg alg::emptyAlg = alg(""); // Empty algorithm definition

	// Array with all movements
	const std::array<alg::steps, 54u> alg::movsAll = { steps::U, steps::Up, steps::U2, steps::D, steps::Dp, steps::D2, 
													   steps::F, steps::Fp, steps::F2, steps::B, steps::Bp, steps::B2,
													   steps::R, steps::Rp, steps::R2, steps::L, steps::Lp, steps::L2, 
													   steps::u, steps::up, steps::u2, steps::d, steps::dp, steps::d2,
													   steps::f, steps::fp, steps::f2, steps::b, steps::bp, steps::b2, 
													   steps::r, steps::rp, steps::r2, steps::l, steps::lp, steps::l2,
													   steps::E, steps::Ep, steps::E2, steps::S, steps::Sp, steps::S2, 
													   steps::M, steps::Mp, steps::M2, steps::x, steps::xp, steps::x2,
													   steps::y, steps::yp, steps::y2, steps::z, steps::zp, steps::z2 };
	// Array with all single movements
	const std::array<alg::steps, 18u> alg::movsSingle = { steps::U, steps::Up, steps::U2, steps::D, steps::Dp, steps::D2,
														  steps::F, steps::Fp, steps::F2, steps::B, steps::Bp, steps::B2,
                                                          steps::R, steps::Rp, steps::R2, steps::L, steps::Lp, steps::L2 };
	// Array with all double movements
	const std::array<alg::steps, 18u> alg::movsDouble = { steps::u, steps::up, steps::u2, steps::d, steps::dp, steps::d2,
														  steps::f, steps::fp, steps::f2, steps::b, steps::bp, steps::b2,
                                                          steps::r, steps::rp, steps::r2, steps::l, steps::lp, steps::l2 };
	// Array with all cube rotations
	const std::array<alg::steps, 9u> alg::movsRots = { steps::y, steps::yp, steps::y2, steps::z, steps::zp, steps::z2, steps::x, steps::xp, steps::x2 };
	// Array with all inner core movements
	const std::array<alg::steps, 9u> alg::movsInner = { steps::E, steps::Ep, steps::E2, steps::S, steps::Sp, steps::S2, steps::M, steps::Mp, steps::M2 };
    // Arrays with movements and rotations (NONE included)
    const std::array<alg::steps, 4u> alg::movs_U = { steps::NONE, steps::U, steps::Up, steps::U2 },
									 alg::movs_D = { steps::NONE, steps::D, steps::Dp, steps::D2 },
									 alg::movs_F = { steps::NONE, steps::F, steps::Fp, steps::F2 },
									 alg::movs_B = { steps::NONE, steps::B, steps::Bp, steps::B2 },
									 alg::movs_R = { steps::NONE, steps::R, steps::Rp, steps::R2 },
									 alg::movs_L = { steps::NONE, steps::L, steps::Lp, steps::L2 },
									 alg::movs_u = { steps::NONE, steps::u, steps::up, steps::u2 },
									 alg::movs_d = { steps::NONE, steps::d, steps::dp, steps::d2 },
									 alg::movs_f = { steps::NONE, steps::f, steps::fp, steps::f2 },
									 alg::movs_b = { steps::NONE, steps::b, steps::bp, steps::b2 },
									 alg::movs_r = { steps::NONE, steps::r, steps::rp, steps::r2 },
									 alg::movs_l = { steps::NONE, steps::l, steps::lp, steps::l2 },
									 alg::movs_E = { steps::NONE, steps::E, steps::Ep, steps::E2 },
									 alg::movs_S = { steps::NONE, steps::S, steps::Sp, steps::S2 },
									 alg::movs_M = { steps::NONE, steps::M, steps::Mp, steps::M2 },
									 alg::movs_y = { steps::NONE, steps::y, steps::yp, steps::y2 },
									 alg::movs_z = { steps::NONE, steps::z, steps::zp, steps::z2 },
									 alg::movs_x = { steps::NONE, steps::x, steps::xp, steps::x2 };

	// Check if two steps can be joined; if true, gives the joined step
	bool alg::joinSteps(const steps a, const steps b, steps& j) {
		const u8 type = static_cast<u8>(a) & MASK_STEP_TYPE;
		if (type == (static_cast<u8>(b) & MASK_STEP_TYPE)) {
			const u8 ang_a = (static_cast<u8>(a) & MASK_STEP_ANGLE) >> SHF_STEP_ANGLE, 
					 ang_b = (static_cast<u8>(b) & MASK_STEP_ANGLE) >> SHF_STEP_ANGLE;
			
			if (ang_a == STEP_ANGLE_0) j = b;
			else if (ang_b == STEP_ANGLE_0) j = a;
			else if (ang_a == STEP_ANGLE_180) 
				j = (ang_b == STEP_ANGLE_180 ? steps::NONE : static_cast<steps>(type | ((~ang_b & MASK_STEP_ANGLE) << SHF_STEP_ANGLE)));
			else if (ang_b == STEP_ANGLE_180) 
				j = static_cast<steps>(type | ((~ang_a & MASK_STEP_ANGLE) << SHF_STEP_ANGLE)); // Here ang_a != STEP_ANGLE_180
			else if (ang_a == ang_b) 
				j = static_cast<steps>(type | (STEP_ANGLE_180 << SHF_STEP_ANGLE));
			else j = steps::NONE;
			return true;
		}
		// j = step_NONE;
		return false;
	}

	// Check if three steps can be joined; if true, gives the joined step
	bool alg::joinSteps(const steps a, const steps b, const steps c, steps& j) {
		if ((static_cast<u8>(a) & MASK_STEP_AXIS_GROUP) == (static_cast<u8>(b) & MASK_STEP_AXIS_GROUP)) {
			return joinSteps(a, c, j);
		}
		return false;
	}

	// Shrinks entire algorithm
	void alg::shrink() {
		for (size_t i = 0u; i < size(); i++) 
			if (seq[i] == steps::NONE) erase(i--); // Remove empty steps

		steps joinedStep;
		size_t i1 = 0u, i2 = 1u, i3 = 2u;
		while (i2 < size()) { // Shrink adjacent steps
			if (joinSteps(seq[i1], seq[i2], joinedStep)) {
				if (joinedStep == steps::NONE) {
					erase(i2);
					erase(i1);
				}
				else {
					seq[i1] = joinedStep; // Add joined step
					erase(i2);
				}
				if (i1 > 1u) { i1 -= 2u, i2 -= 2u, i3 -= 2u; }
				else { i1 = 0u, i2 = 1u, i3 = 2u; }
			}
			else if (i3 < size() && joinSteps(seq[i1], seq[i2], seq[i3], joinedStep)) {
				if (joinedStep == steps::NONE) {
					erase(i3);
					erase(i1);
				}
				else {
					seq[i1] = joinedStep; // Add joined step
					erase(i3);
				}
				if (i1 > 1u) { i1 -= 2u, i2 -= 2u, i3 -= 2u; }
				else { i1 = 0u, i2 = 1u, i3 = 2u; }
			}
			else { // Steps have not been joined, try the next trio
				i1++;
				i2++;
				i3++;
			}
		}
	}

	// Shrink last step only - returns true if shrink has been performed
	bool alg::shrinkLast() {
		if (size() > 1u) {
			steps joinedStep;
			const size_t i1 = size() - 1u, i2 = i1 - 1u;
			if (joinSteps(seq[i1], seq[i2], joinedStep)) { // Adjacent steps
				if (joinedStep == steps::NONE) {
					eraseLast();
					eraseLast();
				}
				else {
					seq[i2] = joinedStep;
					eraseLast();
				}
				return true;
			}
			else if (size() > 2u) { // Non adjacent steps
				const size_t i3 = i2 - 1u;
				if (joinSteps(seq[i1], seq[i2], seq[i3], joinedStep)) {
					if (joinedStep == steps::NONE) {
						erase(i3);
						eraseLast();
					}
					else {
						seq[i3] = joinedStep;
						eraseLast();
					}
					return true;
				}
			}
		}
		return false;
	}

	// Checks if the last steps can be shrinked
	bool alg::shrinkCheck() {
		const size_t sz = size();
		if (sz > 1u) { // Check last two steps
			const alg::steps& s1 = seq[sz - 1u], & s2 = seq[sz - 2u];
			if ((static_cast<u8>(s1) & MASK_STEP_TYPE) == (static_cast<u8>(s2) & MASK_STEP_TYPE)) return true;
			if (sz > 2u) { // Check last three steps
				if ((static_cast<u8>(s1) & MASK_STEP_AXIS_GROUP) == (static_cast<u8>(s2) & MASK_STEP_AXIS_GROUP)) {
					const alg::steps& s3 = seq[sz - 3u];
					if ((static_cast<u8>(s1) & MASK_STEP_TYPE) == (static_cast<u8>(s3) & MASK_STEP_TYPE)) return true;
				}
			}
		}
		return false;
	}

	// Equal operator
	bool alg::operator==(const alg& rhalg) const {
		if (size() != rhalg.size()) return false;
		for (size_t i = 0u; i < size(); i++) if (at(i) != rhalg.at(i)) return false;
		return true;
	}

	// Not equal operator
	bool alg::operator!=(const alg& rhalg) const {
		if (size() != rhalg.size()) return true;
		for (size_t i = 0u; i < size(); i++) if (at(i) != rhalg.at(i)) return true;
		return false;
	}
	
	// Greater operator (for sorting)
	bool alg::operator>(const alg& rhalg) const {
		const size_t minsize = rhalg.size() < size() ? rhalg.size() : size();
		for (size_t i = 0u; i < minsize; i++) {
			if (at(i) > rhalg.at(i)) return true;
			if (at(i) < rhalg.at(i)) return false;
		}
		if (size() > rhalg.size()) return true;
		return false;
	}
	
	// Smaller operator (for sorting)
	bool alg::operator<(const alg& rhalg) const {
		const size_t minsize = rhalg.size() < size() ? rhalg.size() : size();
		for (size_t i = 0u; i < minsize; i++) {
			if (at(i) < rhalg.at(i)) return true;
			if (at(i) > rhalg.at(i)) return false;
		}
		if (size() < rhalg.size()) return true;
		return false;
	}
	
	// Rotate left operator - algs without marks only!
	alg alg::operator<<(size_t rl) const {
		const size_t s = size();
		rl %= s;
		return getSubAlg(rl, s - rl) + getSubAlg(0u, rl);
	}

	// Rotate right operator - algs without marks only!
	alg alg::operator>>(size_t rr) const {
		const size_t s = size();
		rr %= s;
		return getSubAlg(s - rr, rr) + getSubAlg(0u, s - rr);
	}

	// Check the parentheses in a chars array (final nesting == 0 and nesting always >= 0)
	bool alg::checkParentheses(const std::string& s) {
		int nest = 0;
		for (const char c : s) {
			if (c == '(') nest++;
			else if (c == ')') {
				if (--nest < 0) return false;
			}
		}
		return nest == 0;
	}

	// Clean up double movements ("2'"" or "'2" changed by "2")
	void alg::cleanUpDoubleMovs(std::string& s) {
		for (size_t i = 1u; i < s.size(); i++) {
			if ((s[i] == '\'' && s[i - 1u] == '2') || (s[i] == '2' && s[i - 1u] == '\'')) {
				s[i - 1u] = '2';
				s[i] = ' ';
			}
		}
	}

	// Clean up _w notation for double movements (Uw changed by u and so on)
	void alg::cleanUp_wNotation(std::string& s) {
		for (size_t i = 1u; i < s.size(); i++) {
			if (s[i] == 'w') {
				const char c = s[i - 1u];
				if (c == 'U' || c == 'D' || c == 'F' || c == 'B' || c == 'R' || c == 'L') {
					s[i - 1u] += (char)32;
					s[i] = ' ';
				}
			}
		}
	}
	
	// Not allowed chars in algorithm string
	bool alg::isNotAllowedChar(const char c) {
		static const char allowed_chars[] = "\'2UDFBRLxyzESMudfbrl()3456789"; // 29 chars
		static constexpr auto num_allowed_chars = 29;
		for (int i = 0; i < num_allowed_chars; i++) if (c == allowed_chars[i]) return false;
		return true;
	}
	
	// Remove not allowed chars in the given chars array
	// 'w' is not allowed char, call 'cleanUp_wNotation' before
	void alg::removeNotAllowedChars(std::string& s) {
    	s.erase(std::remove_if(s.begin(), s.end(), [](const char c) { return isNotAllowedChar(c); }), s.end());
	}

	// Clean up the array of chars before convert to algorithm (allowed chars, parentheses, double movs, _w notation)
	void alg::cleanUp(std::string& s) {
		if (checkParentheses(s)) {
			cleanUpDoubleMovs(s);
			cleanUp_wNotation(s);
			removeNotAllowedChars(s);
		}
		else s.clear();
	}
	
	// Reads steps from cleaned up string and append them to the algorithm
	void alg::append(const std::string& s) {
		const char* t = s.c_str();
		int nchar = 0;
		while(t[nchar]) {
			switch(t[nchar]) {
				case 'U': 
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::U2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Up);
							nchar += 2;
							break;
						}
					}
					append(steps::U);
					nchar++;
					break;

				case 'D':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::D2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Dp);
							nchar += 2;
							break;
						}
					}
					append(steps::D);
					nchar++;
					break;

				case 'F':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::F2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Fp);
							nchar += 2;
							break;
						}
					}
					append(steps::F);
					nchar++;
					break;

				case 'B':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::B2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Bp);
							nchar += 2;
							break;
						}
					}
					append(steps::B);
					nchar++;
					break;

				case 'R':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::R2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Rp);
							nchar += 2;
							break;
						}
					}
					append(steps::R);
					nchar++;
					break;

				case 'L':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::L2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Lp);
							nchar += 2;
							break;
						}
					}
					append(steps::L);
					nchar++;
					break;
					
				case 'y':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::y2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::yp);
							nchar += 2;
							break;
						}
					}
					append(steps::y);
					nchar++;
					break;

				case 'z':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::z2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::zp);
							nchar += 2;
							break;
						}
					}
					append(steps::z);
					nchar++;
					break;
					
				case 'x': 
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::x2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::xp);
							nchar += 2;
							break;
						}
					}
					append(steps::x);
					nchar++;
					break;
					
				case 'M':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::M2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Mp);
							nchar += 2;
							break;
						}
					}
					append(steps::M);
					nchar++;
					break;

				case 'S':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::S2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Sp);
							nchar += 2;
							break;
						}
					}
					append(steps::S);
					nchar++;
					break;
					
				case 'E': 
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::E2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::Ep);
							nchar += 2;
							break;
						}
					}
					append(steps::E);
					nchar++;
					break;

				case 'u': 
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::u2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::up);
							nchar += 2;
							break;
						}
					}
					append(steps::u);
					nchar++;
					break;

				case 'd':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::d2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::dp);
							nchar += 2;
							break;
						}
					}
					append(steps::d);
					nchar++;
					break;

				case 'f':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::f2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::fp);
							nchar += 2;
							break;
						}
					}
					append(steps::f);
					nchar++;
					break;

				case 'b':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::b2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::bp);
							nchar += 2;
							break;
						}
					}
					append(steps::b);
					nchar++;
					break;

				case 'r':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::r2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::rp);
							nchar += 2;
							break;
						}
					}
					append(steps::r);
					nchar++;
					break;

				case 'l':
					if (t[nchar + 1]) {
						if (t[nchar + 1] == '2') {
							append(steps::l2);
							nchar += 2;
							break;
						}
						else if (t[nchar + 1] == '\'') {
							append(steps::lp);
							nchar += 2;
							break;
						}
					}
					append(steps::l);
					nchar++;
					break;
					
				case '(':
					append(steps::OPEN);
					nchar++;
					break;

				case ')':
					if (t[nchar + 1]) {
						switch (t[nchar + 1]) {
							case '2':
								append(steps::CLOSE_2);
								nchar += 2;
								break;
							case '3':
								append(steps::CLOSE_3);
								nchar += 2;
								break;
							case '4':
								append(steps::CLOSE_4);
								nchar += 2;
								break;
							case '5':
								append(steps::CLOSE_5);
								nchar += 2;
								break;
							case '6':
								append(steps::CLOSE_6);
								nchar += 2;
								break;
							case '7':
								append(steps::CLOSE_7);
								nchar += 2;
								break;
							case '8':
								append(steps::CLOSE_8);
								nchar += 2;
								break;
							case '9':
								append(steps::CLOSE_9);
								nchar += 2;
								break;
							default:
								append(steps::CLOSE);
								nchar++;
								break;
						}
						break;
					}
					append(steps::CLOSE);
					nchar++;
					break;
					
				default: 
					nchar++;
					break;
			}
		}
	}
	
	// Append random movements until get the given size (with shrink)
	void alg::append(const size_t s) {
		static std::random_device random_hardware; // Random numbers from hardware
		static std::mt19937 eng(random_hardware()); // Seed the random generator
		std::uniform_int_distribution<> distr(0, static_cast<int>(movsSingle.size() - 1u)); // Define the range for allowed movements
		while (size() < s) { append(movsSingle[distr(eng)]); shrinkLast(); }
		sortSameAxis();
	}

	// Convert an algorithm to a string
	std::string alg::toString() const {
		std::string s;
		for (size_t n = 0u; n < size(); n++) {
			const steps s1 = at(n), s2 = n < size() - 1u ? at(n + 1u) : steps::NONE;
			s += stepTexts[static_cast<uint>(s1)]; 
			if (isOpen(s1) || isClose(s2) || n == size() - 1u) continue;
			s += " ";
		}
		return s;
	}

	// Changes consecutive same axis steps to increasing order if needed [...D U'... by ...U' D..., ...l2 r... by ...r l2..., etc.] 
	void alg::sortSameAxis() {
		size_t lastpos = size() - 1u;
		if (lastpos) {
			for (size_t i = 0u; i < lastpos; i++) {
				const steps s1 = at(i), s2 = at(i + 1u);
				if (sameAxis(s1, s2) && (s1 > s2)) {
					seq[i] = s2;
					seq[i + 1u] = s1;
					if (i) i--;
				}
			}
		}
	}

	// Gets a sub-algorithm from an algorithm position with given length
	alg alg::getSubAlg(size_t pos, size_t len) const {
		alg s;
		while (pos < size() && len--) s.append(seq[pos++]);
		return s;
	}

	// Get the number of efective movements in the algorithm (parentheses are developed)
	size_t alg::numMovs() const	{
		size_t count = 0u;
		for (size_t i = 0u; i < size(); i++) {
			if (isMov(seq[i])) count++;
			else if (seq[i] == steps::OPEN) {
				alg a; // Subalgorithm between parentheses
				int nest = 1;
				while (nest) {
					if (++i == size()) return 0u; // No count as parentheses are not ok
					if (seq[i] == steps::OPEN) nest++;
					else if (isMark(seq[i])) nest--;
					if (nest) a.append(seq[i]);
					else count += getRepetitions(seq[i]) * a.numMovs(); // Recursive
				}
			}
		}
		return count;
	}

	// Get the algorithm metric
	size_t alg::metric(const metrics m) const {
		size_t met = 0u, inc;
		for (size_t i = 0u; i < size(); i++) {
			const alg::steps s1 = at(i), s2 = (i + 1u) < size() ? at(i + 1u) : alg::steps::NONE;
			if (isMultiClose(s1)) return this->getDeveloped().metric(m);
			switch (m) {
			case metrics::HTM: 
				if (isSimple(s1) || isDouble(s1)) inc = 1u;
				else if(isInner(s1)) inc = 2u;
				else inc = 0u;
				break;
			case metrics::QTM: 
				if (isSimple(s1) || isDouble(s1)) inc = 1u;
				else if(isInner(s1)) inc = 2u;
				else inc = 0u;
				if (isDouble(s1)) inc <<= 1;
				break;
			case metrics::STM: 
				if (isSimple(s1) || isDouble(s1) || isInner(s1)) inc = 1u;
				else inc = 0u;
				break;
			case metrics::ATM:
				if (isSimple(s1) || isDouble(s1) || isInner(s1)) {
					inc = 1u;
					if (sameAxis(s1, s2)) i++;
				}
				else inc = 0u;
				break;
			case metrics::ETM:
				if (isMov(s1)) {
					inc = 1u;
					if (isRotation(s1) && isRotation(s2)) i++; // Two consecutive rotations as a single movement
					else if (sameFamily(s1, s2)) i++;
				}
				else inc = 0u;
				break;
			default: inc = 0u; break;
			}
			met += inc;
		}
		return met;
	}

	// Checks the presence of an algorithm inside the current algorithm
	bool alg::find(const alg& a) const {	
		if (a.size() > size()) return false;
		for (size_t i = 0u; i <= size() - a.size(); i++) {
			bool found = true;
			for (size_t j = 0u; j < a.size(); j++) if (at(i + j) != a.at(j)) {
				found = false; 
				break;
			}
			if (found) return true;
		}
		return false;
	}
	
	// Searchs an algorithm inside the current algorithm, returns his position(s)
	void alg::find(std::vector<size_t>& p, const alg& a) const {
		p.clear();
		if (a.size() > size()) return;
		for (size_t i = 0u; i <= size() - a.size(); i++) {
			bool found = true;
			for (size_t j = 0u; j < a.size(); j++) if (at(i + j) != a.at(j)) {
				found = false;
				break;
			}
			if (found) {
				p.push_back(i);
				i += a.size() - 1u;
			}
		}
	}

	// Check if current algorithm starts with given algorithm
	bool alg::startWith(const alg& a) const {
		if (size() < a.size()) return false;
		for (size_t n = 0u; n < a.size(); n++) if (at(n) != a.at(n)) return false;
		return true;
	}

	// Get algorithm with single or without parentheses (default)
	alg alg::getDeveloped(const bool keep) const {
		alg a;
		steps s;
		size_t i = 0u;
		while (i < size()) {
			s = at(i);
			if (isMov(s)) {
				a.append(s);
				i++;
			}
			else {
				if (isOpen(s)) {
					int nest = 1;
					alg aux;
					while (++i < size() && nest) {
						s = at(i);
						if (isOpen(s)) nest++;
						else if (isMark(s)) nest--;

						if (nest) {
							aux.append(s);
						}
						else {
							const uint rep = getRepetitions(s);
							for (uint n = 0u; n < rep; n++) {
								if (keep) a.append(steps::OPEN);
								a.append(aux.getDeveloped(keep));
								if (keep) a.append(steps::CLOSE);
							}
						}
					}
				}
			}
		}
		return a;
	}

	// Gets algorithm with single movements and rotations
	alg alg::getSimplified() const {
		alg a;
		int s;
		for (size_t i = 0u; i < size(); i++) {
			if (isMov(at(i))) {
				s = static_cast<int>(at(i));
				a.append(stepsSubst[s][0]);
				if (stepsSubst[s][1] != steps::NONE) {
					a.append(stepsSubst[s][1]);
					if (stepsSubst[s][2] != steps::NONE) a.append(stepsSubst[s][2]);
				}
			}
			else {
				a.append(at(i));
			}
		}
		return a;
	}
	
	// Changes the steps to reverse order
	alg alg::getReverse() const {
		alg a = *this;
		bool marks = false;
		for (size_t n = 0u; n < size(); n++) {
			a[n] = at(size() - n - 1u);
			if (isMark(a[n])) marks = true;
		}
		if (marks) { // Swap marks
			const alg aux = a;
			for (size_t n = 0u; n < size(); n++) {
				if (isClose(aux.at(n))) {
					int nest = 1;
					size_t p = n;
					while (++p < size()) {
						if (isOpen(aux.at(p))) {
							nest--;
							if (nest == 0) break;
						}
						else if (isClose(aux.at(p))) nest++;
					}
					a[p] = a[n];
					a[n] = steps::OPEN;
				}
			}
		}
		return a;
	}
	
	// Gets the inverted algorithm
	alg alg::getInverted() const {
		alg a = *this;
		bool marks = false;
		for (size_t n = 0u; n < size(); n++) {
			a[n] = getInverted(at(size() - n - 1u));
			if (isMark(a[n])) marks = true;
		}
		if (marks) { // Swap marks
			const alg aux = a;
			for (size_t n = 0u; n < size(); n++) {
				if (isClose(aux.at(n))) {
					int nest = 1;
					size_t p = n;
					while (++p < size()) {
						if (isOpen(aux.at(p))) {
							nest--;
							if (nest == 0) break;
						}
						else if (isClose(aux.at(p))) nest++;
					}
					a[p] = a[n];
					a[n] = steps::OPEN;
				}
			}
		}
		return a;
	}
	
	// Get rotated algorithm
	alg alg::getRotated(const steps r) const {
		for (const steps s : seq) 
			if (isMultiClose(s))
				return this->getDeveloped(true).getRotated(r);	
		alg a = *this;
		switch (r) {
			case steps::y:  a.y();  break;
			case steps::yp: a.yp(); break;
			case steps::y2: a.y2(); break;
			case steps::z:  a.z();  break;
			case steps::zp: a.zp(); break;
			case steps::z2: a.z2(); break;
			case steps::x:  a.x();  break;
			case steps::xp: a.xp(); break;
			case steps::x2: a.x2(); break;
			case steps::NONE: break;
			default: a.clear(); break;
		}
		return a;
	}

	// Apply rotation to the specified range of steps
	alg alg::getRotated(const steps r, const size_t p, const size_t l) const {			
		const alg aux = getSubAlg(p, l).getRotated(r);
		if (aux.empty() || !aux.checkParentheses()) return emptyAlg;
		return getSubAlg(0u, p) + r + aux + getInverted(r) + getSubAlg(p + l, size() - (p + l));
	}

	// Get mirrored algorithm in each axis (y, z, x)
	alg alg::getMirrored(const bool yy, const bool zz, const bool xx) const {
		for (const steps s : seq) 
			if (isMultiClose(s))
				return this->getDeveloped(true).getMirrored(yy, zz, xx);	
		alg a = *this;
		if (yy && zz && xx) a.mirror_yzx();
		else if (yy && zz) a.mirror_yz();
		else if (yy && xx) a.mirror_yx();
		else if (zz && xx) a.mirror_zx();
		else if (yy) a.mirror_y();
		else if (zz) a.mirror_z();
		else if (xx) a.mirror_x();
		return a;
	}
	
	// Remove rotations from the algorithm (maintaining the functionality)
	alg alg::getWithoutRotations() const {
		for (const auto s : seq) 
			if (isMultiClose(s))
				return this->getDeveloped(true).getWithoutRotations();
		alg a = *this;
		size_t n = size();
		if (n == 0u) return *this;
		do {
			n--;
			switch (a[n]) {
				case steps::y:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_yp[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::yp:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_y[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::y2:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_y2[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::z:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_zp[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::zp:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_z[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::z2:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_z2[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::x:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_xp[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::xp:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_x[static_cast<int>(a[i])];
					a.erase(n);
					break;
				case steps::x2:
					for (size_t i = n + 1u; i < a.size(); i++)
						a[i] = steps_x2[static_cast<int>(a[i])];
					a.erase(n);
					break;
				default: break;
			}
		} while (n);
		return a;
	}

	// Check parentheses inside algorithm
	bool alg::checkParentheses() const {
		int nest = 0;
		for (const steps s : seq) {
			if (isOpen(s)) nest++;
			else if (isClose(s)) {
				if (--nest < 0) return false;
			}
		}
		return nest == 0;
	}

	// Substitute an algorithm inside (all appearances)
	alg alg::replace(const alg& target, const alg& subst) const {
		std::vector<size_t> pos;
		find(pos, target);
		if (pos.empty()) return *this; // No substitution possible
		alg a;
		size_t p = 0u;
		for (size_t i = 0u; i < size(); i++) {
			if (p < pos.size() && i == pos[p]) {
				a.append(subst);
				i += target.size() - 1u;
				p++;
			}
			else a.append(at(i));
		}
		return a;
	}

	// Substitute an algorithm inside (only out of parentheses marks)
	alg alg::replaceOutOfMarks(const alg& target, const alg& subst) const {
		std::vector<size_t> pos;
		find(pos, target);
		if (pos.empty()) return *this; // No substitution possible
		alg a;
		int nest = 0;
		size_t p = 0u;
		for (size_t i = 0u; i < size(); i++) {
			const steps s = at(i);
			if (isOpen(s)) {
				a.append(s);
				nest++;
				continue;
			}
			if (isClose(s)) { 
				a.append(s);
				nest--;
				continue; 
			}
			if (nest) {
				a.append(s);
				if (p < pos.size() && i == pos[p]) p++;
				continue;
			}
			if (p < pos.size() && i == pos[p]) {
				a.append(subst);
				i += target.size() - 1u;
				p++;
			}
			else a.append(s);
		}
		return a;
	}

	// Insert given step in given position
	void alg::insert(const size_t p, const steps s) {
		if (p < size()) seq.insert(seq.begin() + p, s);
		else append(s);
	}
	
	// Surround the given range with parentheses with the given repetitions (checks consistency for marks)
	bool alg::insertParentheses(const size_t p, const size_t l, const uint r) {
		const alg sub = getSubAlg(p, l);
		const steps s = getClose(r);
		if (!sub.empty() && sub.checkParentheses() && isClose(s)) {
			insert(p + l, s);
			insert(p, steps::OPEN);
			return true;
		}
		return false;
	}

	// Longest common subalgorithm in two given algorithms
	size_t alg::longestCommonSubAlg(const alg& a1, const alg& a2) {
		const size_t m = a1.size(), n = a2.size();
		std::vector<std::vector<size_t>> dp(m + 1u, std::vector<size_t>(n + 1u, 0u));
		size_t maxLength = 0u;
		for (size_t i = 1u; i <= m; ++i) {
			for (size_t j = 1u; j <= n; ++j) {
				if (a1.at(i - 1u) == a2.at(j - 1u)) {
					dp[i][j] = dp[i - 1u][j - 1u] + 1u;
					maxLength = std::max(maxLength, dp[i][j]);
				}
			}
		}
		return maxLength;
	}
	
	// Number of movements difference in each position
	size_t alg::difference(const alg& a1, const alg& a2) {
		size_t dim, diff;
		if (a1.size() > a2.size()) {
			dim = a2.size();
			diff = a1.size() - dim;
		}
		else {
			dim = a1.size();
			diff = a2.size() - dim;
		}
		for (size_t n = 0u; n < dim; n++) if (a1.at(n) != a2.at(n)) diff++;
		return diff;
	}
	
	// Returns true if all steps are simple
	bool alg::isSimple(const alg& a) {
		for (size_t n = 0u; n < a.size(); n++) if (!isSimple(a.at(n))) return false; 
		return true;
	}
	
	// Returns true if algorithm contains almost a rotation
	bool alg::hasRotations(const alg& a) {
		for (size_t n = 0u; n < a.size(); n++) if (isRotation(a.at(n))) return true; 
		return false;
	}
	

	// Levenshtein distance (0 -> algorithms are identical)
	size_t alg::levenshteinDistance(const alg &a1, const alg &a2) {
		const size_t s1 = a1.size(), s2 = a2.size();
		std::vector<std::vector<size_t>> matrix(s1 + 1u, std::vector<size_t>(s2 + 1u, 0u));
		for (size_t i = 1u; i <= s1; i++) matrix[i][0u] = i;
		for (size_t j = 1u; j <= s2; j++) matrix[0u][j] = j;
		for (size_t i = 1u; i <= s1; i++) {
			for (size_t j = 1u; j <= s2; j++) {
				if (a1.at(i - 1u) == a2.at(j - 1u)) matrix[i][j] = matrix[i - 1u][j - 1u];
				else matrix[i][j] = std::min({matrix[i - 1u][j - 1u], matrix[i - 1u][j], matrix[i][j - 1u]}) + 1u;
			}
		}
		return matrix[s1][s2];
	}
	
	// Returns false if the difference between the algorithms exceeds the limit value / true -> similar algorithms
	bool alg::levenshteinDistance(const alg& a1, const alg& a2, const size_t limit) {
		const size_t s1 = a1.size() + 1u, s2 = a2.size() + 1u;
		std::vector<std::vector<size_t>> matrix(s1, std::vector<size_t>(s2));
		for(size_t x = 0u; x < s1; ++x) matrix[x][0u] = x;
		for(size_t y = 0u; y < s2; ++y) matrix[0u][y] = y;
		size_t min_val = 0u;
		for(size_t x = 1u; x < s1; ++x) {
			min_val = s1;
			for(size_t y = 1u; y < s2; ++y) {
				const size_t cost = (a1.at(x - 1u) == a2.at(y - 1u)) ? 0u : 1u;
				matrix[x][y] = std::min({matrix[x - 1u][y] + 1u, matrix[x][y - 1u] + 1u, matrix[x - 1u][y - 1u] + cost});
				min_val = std::min(min_val, matrix[x][y]);
			}
			if(min_val > limit) return false;
		}
		return matrix[s1 - 1u][s2 - 1u] <= limit;
	}
	
}
