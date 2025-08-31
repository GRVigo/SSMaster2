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

#pragma once

#include <cstdint>
#include <string>
#include <array>
#include <vector>

namespace cubeR {

	using uint = unsigned int;
	using u8  = std::uint_fast8_t;
	using u16 = std::uint_fast16_t;
	using u32 = std::uint_fast32_t;
	using u64 = std::uint_fast64_t;
	
	class alg {

	protected:
		// Constants to build steps
		static constexpr auto MASK_ONE_BIT = 1, MASK_TWO_BITS = 3, 
							  MASK_THREE_BITS = 7, MASK_FOUR_BITS = 15;

		static constexpr u8 STEP_ANGLE_0 = 0u, STEP_ANGLE_90CW = 1u,
							STEP_ANGLE_90CCW = 2u, STEP_ANGLE_180 = 3u;
		
		static constexpr u8 STEP_AXIS_Y = 1u, STEP_AXIS_Z = 2u, STEP_AXIS_X = 3u;

		static constexpr u8 STEP_SIDE_MAIN = 0u, STEP_SIDE_SEC = 1u;
		
		static constexpr u8 STEP_MOV_SIMPLE = 0u, STEP_MOV_DOUBLE = 1u,
							STEP_MOV_INNER = 2u, STEP_MOV_ROTATION = 3u;
		
		static constexpr u8 STEP_MOV = 0u, STEP_MARK = 1u;
		
		static constexpr u8 STEP_MARK_OPEN = 0u, STEP_MARK_CLOSE = 1u,
							STEP_MARK_CLOSE_2 = 2u,
							STEP_MARK_CLOSE_3 = 3u,
							STEP_MARK_CLOSE_4 = 4u,
							STEP_MARK_CLOSE_5 = 5u,
							STEP_MARK_CLOSE_6 = 6u,
							STEP_MARK_CLOSE_7 = 7u,
							STEP_MARK_CLOSE_8 = 8u,
							STEP_MARK_CLOSE_9 = 9u;
		
		static constexpr auto SHF_STEP_ANGLE = 0, SHF_STEP_AXIS = 2,
							  SHF_STEP_SIDE = 4, SHF_STEP_MOV = 5,
							  SHF_STEP_MARK = 7, SHF_MARK_REPETITIONS = 0;
		
		static constexpr u8 MASK_STEP_ANGLE = MASK_TWO_BITS << SHF_STEP_ANGLE,
							MASK_STEP_AXIS = MASK_TWO_BITS << SHF_STEP_AXIS,
							MASK_STEP_SIDE = MASK_ONE_BIT << SHF_STEP_SIDE,
							MASK_STEP_MOV = MASK_TWO_BITS << SHF_STEP_MOV,
							MASK_STEP_MARK = MASK_ONE_BIT << SHF_STEP_MARK,
							MASK_MARK_REPETITIONS = MASK_FOUR_BITS << SHF_MARK_REPETITIONS;
		
		static constexpr u8 MASK_STEP_AXIS_GROUP = MASK_STEP_AXIS | MASK_STEP_MARK, // <U, U', U2, D, D', D2, u, u', u2, d, d', d2, E, E', E2, y, y', y2> compounds an axis group
							MASK_STEP_FAMILY = MASK_STEP_AXIS | MASK_STEP_MOV | MASK_STEP_MARK, // <U, U', U2, D, D', D2> compounds a family
							MASK_STEP_TYPE = MASK_STEP_AXIS | MASK_STEP_SIDE | MASK_STEP_MOV | MASK_STEP_MARK; // <U, U', U2> compounds a type
		
	public:
		// All possible movements and algorithm marks
		enum class steps : u8 { 
			NONE = 0x00u, // No movement
			ERR  = 0xFFu, // Erroneous movement
			
			// Basic movements
			U  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			U2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Up = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			D  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			D2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Dp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			F  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			F2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Fp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			B  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			B2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Bp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			R  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			R2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Rp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			L  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			L2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),
			Lp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_SIMPLE << SHF_STEP_MOV),

			// Double movements
			u  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			u2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			up = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			d  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			d2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			dp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			f  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			f2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			fp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			b  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			b2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			bp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			r  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			r2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			rp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			l  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			l2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),
			lp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_SEC  << SHF_STEP_SIDE) | (STEP_MOV_DOUBLE << SHF_STEP_MOV),

			// Inner movements
			E =  (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			E2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			Ep = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),

			S  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			S2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			Sp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),

			M  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			M2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),
			Mp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_INNER << SHF_STEP_MOV),

			// Rotations
			y =  (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			y2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			yp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Y << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),

			z  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			z2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			zp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_Z << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			
			x  = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW  << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			x2 = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180   << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			xp = (STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CCW << SHF_STEP_ANGLE) | (STEP_AXIS_X << SHF_STEP_AXIS) | (STEP_SIDE_MAIN << SHF_STEP_SIDE) | (STEP_MOV_ROTATION << SHF_STEP_MOV),
			
			// Parentheses
			OPEN    = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_OPEN    << SHF_MARK_REPETITIONS), // Open parenthesis (zero repetitions = open)
			CLOSE   = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE   << SHF_MARK_REPETITIONS), // Close parenthesis with no repetitions
			CLOSE_2 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_2 << SHF_MARK_REPETITIONS), // Close parenthesis with two repetitions
			CLOSE_3 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_3 << SHF_MARK_REPETITIONS), // Close parenthesis with three repetitions
			CLOSE_4 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_4 << SHF_MARK_REPETITIONS), // Close parenthesis with four repetitions
			CLOSE_5 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_5 << SHF_MARK_REPETITIONS), // Close parenthesis with five repetitions
			CLOSE_6 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_6 << SHF_MARK_REPETITIONS), // Close parenthesis with six repetitions
			CLOSE_7 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_7 << SHF_MARK_REPETITIONS), // Close parenthesis with seven repetitions
			CLOSE_8 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_8 << SHF_MARK_REPETITIONS), // Close parenthesis with eight repetitions
			CLOSE_9 = (alg::STEP_MARK << SHF_STEP_MARK) | (STEP_MARK_CLOSE_9 << SHF_MARK_REPETITIONS), // Close parenthesis with nine repetitions
		};
	
		// Supported metrics
		// HTM: Half Turn Metric (or Face Turn Metric): Any face turn of any angle counts as 1 turn.
		// QTM: Quarter Turn Metric: Only quarter (90-degree) face turns count as 1 turn.
		// STM: Slice Turn Metric: Any turn of any layer, by any angle, counts as 1 turn.
		// ATM: Axial Turn Metric: Any movement within the same axis counts as 1 turn.
		// ETM: Execution Turn Metric: Any perceived movement counts as 1 turn.
    	enum class metrics { HTM, QTM, STM, ATM, ETM };

		alg() { seq.reserve(SEQ_INIT_CAPACITY); } // Empty algorithm constructor
		alg(const size_t s) { seq.reserve(s); append(s); } // Random algorithm constructor
		alg(const std::string& s) : alg() { append(s); shrinkCapacity(); } // Algorithm from string constructor
		alg(const char* s) : alg(std::string(s)) {}
		~alg() { } // Destructor

		steps& operator[](const size_t p) { return seq[p]; } // Return step at position (read/write), no position validity check
		steps at(const size_t p) const { return seq[p]; } // Return step at position (read only), no position validity check
		steps first() const { return seq.front(); } // Returns the algorithm first step
		steps last() const { return seq.back(); } // Returns the algorithm last step
		steps penultimate() const { return seq.size() > 1u ? *(seq.end() - 2) : steps::NONE; } // Returns the penultimate step
	
		// Operators
		bool operator==(const alg&) const; // Equal operator
		bool operator!=(const alg&) const; // Not equal operator
		bool operator>(const alg&) const; // Greater operator (for sorting)
		bool operator<(const alg&) const; // Smaller operator (for sorting)
		alg operator+(const alg& rha) { alg a = *this; a.append(rha); return a; } // Algorithm addition operator
		alg operator+(const steps rhs) { alg a = *this; a.append(rhs); return a; } // Step addition operator
		alg& operator+=(const alg& rha) { append(rha); return *this; } // Add algorithm operator
        alg& operator+=(const steps rhs) { append(rhs); return *this; } // Add step operator
		alg operator<<(size_t) const; // Rotate left operator - algs without marks only!
		alg operator>>(size_t) const; // Rotate right operator - algs without marks only!

		void clear() { seq.clear(); } // Clear algorithm
		bool empty() const { return seq.empty(); } // Algorithm is empty
		void erase(const size_t p) {if (p < size()) seq.erase(seq.begin() + p); } // Erase single step in given position
		void erase(const size_t p, size_t l) { l += p; if (l < size()) seq.erase(seq.begin() + p, seq.begin() + l); } // Erase steps in given range
		void eraseLast() { seq.pop_back(); } // Erase last step
		void eraseFirst() { seq.erase(seq.begin()); } // Erase first step
		void shrinkCapacity() { seq.shrink_to_fit(); } // Shrink sequence capacity
		bool checkParentheses() const;
		
		size_t size() const { return seq.size(); } // Get the algorithm size (number of steps in the list)
		size_t numMovs() const; // Get the total number of movements in the algorithm (parentheses are developed)
		size_t metric(const metrics) const; // Get the algorithm metric
		
		void append(const steps s) { seq.push_back(s); } // Append given step at the end of the algorithm
		void append(const alg& a) { for (size_t n = 0u; n < a.size(); n++) append(a.at(n)); } // Append given algorithm at the end of the algorithm
		void append(const std::string&); // Reads steps from cleaned up string and append them to the algorithm
		void append(const size_t); // Append random movements until get the given size (with shrink)
		void insert(const size_t, const steps); // Insert given step in given position
		void insertParentheses() { insert(0u, steps::OPEN);	seq.push_back(steps::CLOSE); } // Surround the full algorithm with parentheses
		bool insertParentheses(const size_t, const size_t, const uint = 1u); // Surround range with parentheses with repetitions (checks consistency for marks)
		void shrink(); // Shrinks entire algorithm
		bool shrinkLast(); // Shrinks algorithm last steps
		bool shrinkCheck(); // Checks if the last steps can be shrinked
		void sortSameAxis(); // Changes consecutive same axis steps to increasing order if needed [...D U'... by ...U' D...]
		
		alg getSubAlg(size_t, size_t) const; // Gets a sub-algorithm from an algorithm position with given length
		bool find(const alg&) const; // Searchs an algorithm inside the current algorithm
		void find(std::vector<size_t>&, const alg&) const; // Searchs an algorithm inside the current algorithm, returns his position(s) in a vector
		bool startWith(const alg&) const; // Check if current algorithm starts with given algorithm
		alg replace(const alg&, const alg&) const; // Substitute an algorithm inside (all appearances)
		alg replaceOutOfMarks(const alg&, const alg&) const; // Substitute an algorithm inside (only out of parentheses marks)
		
		std::string toString() const; // Convert an algorithm to a string

		alg getSimplified() const; // Gets algorithm with single movements and rotations
		alg getDeveloped(const bool = false) const; // Get algorithm with single or without parentheses (default)
		alg getReverse() const; // Get reverse algorithm
		alg getInverted() const; // Get inverted algorithm
		alg getRotated(const steps) const; // Get rotated algorithm
		alg getRotated(const steps, const size_t, const size_t) const; // Apply rotation to the specified range of steps
		alg getMirrored(const bool, const bool, const bool) const; // Get mirrored algorithm in each axis (y, z, x)
		alg getWithoutRotations() const; // Get algorithm without rotations
		alg getSameAxisSorted() const { alg a = *this; a.sortSameAxis(); return a; }
		alg getShrinked() const { alg a = *this; a.shrink(); return a; }
		
		void y()  { for (auto& s : seq) s = steps_y[static_cast<int>(s)]; } // Transform the algorithm applying a y rotation
		void yp() { for (auto& s : seq) s = steps_yp[static_cast<int>(s)]; } // Transform the algorithm applying a y' rotation
		void y2() { for (auto& s : seq) s = steps_y2[static_cast<int>(s)]; } // Transform the algorithm applying a y2 rotation
		void z()  { for (auto& s : seq) s = steps_z[static_cast<int>(s)]; } // Transform the algorithm applying a z rotation
		void zp() { for (auto& s : seq) s = steps_zp[static_cast<int>(s)]; } // Transform the algorithm applying a z' rotation
		void z2() { for (auto& s : seq) s = steps_z2[static_cast<int>(s)]; } // Transform the algorithm applying a z2 rotation
		void x()  { for (auto& s : seq) s = steps_x[static_cast<int>(s)]; } // Transform the algorithm applying a x rotation
		void xp() { for (auto& s : seq) s = steps_xp[static_cast<int>(s)]; } // Transform the algorithm applying a x' rotation
		void x2() { for (auto& s : seq) s = steps_x2[static_cast<int>(s)]; } // Transform the algorithm applying a x2 rotation

		void mirror_y() { for (auto& s : seq) s = stepsMirror_y[static_cast<int>(s)]; } // Changes every movement for the y mirror
		void mirror_z() { for (auto& s : seq) s = stepsMirror_z[static_cast<int>(s)]; } // Changes every movement for the z mirror
		void mirror_x() { for (auto& s : seq) s = stepsMirror_x[static_cast<int>(s)]; } // Changes every movement for the x mirror
		void mirror_yz() { mirror_y(); mirror_z(); }
		void mirror_yx() { mirror_y(); mirror_x(); }
		void mirror_zx() { mirror_z(); mirror_x(); }
		void mirror_yzx() { mirror_y(); mirror_z(); mirror_x(); } // Changes every movement for the symmetrical one

		alg getMirror_y() { alg a = *this; a.mirror_y(); return a; }
		alg getMirror_z() { alg a = *this; a.mirror_z(); return a; }
		alg getMirror_x() { alg a = *this; a.mirror_x(); return a; }
		alg getMirror_yz() { alg a = *this; a.mirror_yz(); return a; }
		alg getMirror_yx() { alg a = *this; a.mirror_yx(); return a; }
		alg getMirror_zx() { alg a = *this; a.mirror_zx(); return a; }
		alg getMirror_yzx() { alg a = *this; a.mirror_yzx(); return a; }
		
		// Steps related functions
		static bool isMov(const steps s) { return (static_cast<u8>(s) & MASK_STEP_MARK) == (STEP_MOV << SHF_STEP_MARK); }
		static bool isMark(const steps s) { return (static_cast<u8>(s) & MASK_STEP_MARK) == (STEP_MARK << SHF_STEP_MARK); }
		static bool isSimple(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_MOV)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_MOV_SIMPLE << SHF_STEP_MOV)); }
		static bool isDouble(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_MOV)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_MOV_DOUBLE << SHF_STEP_MOV)); }
		static bool isInner(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_MOV)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_MOV_INNER << SHF_STEP_MOV)); }
		static bool isRotation(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_MOV)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_MOV_ROTATION << SHF_STEP_MOV)); }
		static bool isAngle90CW(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_ANGLE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW << SHF_STEP_ANGLE)); }
		static bool isAngle90CCW(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_ANGLE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_90CW << SHF_STEP_ANGLE)); }
		static bool isAngle180(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_ANGLE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_180 << SHF_STEP_ANGLE)); }
		static bool isAngle0(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_ANGLE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_ANGLE_0 << SHF_STEP_ANGLE)); }
		static bool isAxisX(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_AXIS)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_AXIS_X << SHF_STEP_AXIS)); }
		static bool isAxisY(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_AXIS)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_AXIS_Y << SHF_STEP_AXIS)); }
		static bool isAxisZ(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_AXIS)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_AXIS_Z << SHF_STEP_AXIS)); }
		static bool isMainSide(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_SIDE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_SIDE_MAIN << SHF_STEP_SIDE)); }
		static bool isSecondarySide(const steps s) { return (static_cast<u8>(s) & (MASK_STEP_MARK | MASK_STEP_SIDE)) == ((STEP_MOV << SHF_STEP_MARK) | (STEP_SIDE_SEC << SHF_STEP_SIDE)); }
		static bool isOpen(const steps s) { return s == steps::OPEN; }
		static bool isClose(const steps s) { return s > steps::OPEN; }
		static bool isMultiClose(const steps s) { return s > steps::CLOSE; }
		static uint getRepetitions(const steps s) { return isMark(s) ? (static_cast<uint>(s) - static_cast<uint>(steps::OPEN)) : 0u; }
		static steps getClose(const uint r = 1u) { return static_cast<steps>(static_cast<uint>(steps::OPEN) + r); } 
		static steps getInverted(const steps s) { return stepsInverted[static_cast<u8>(s)]; }
		static bool sameType(const steps s1, const steps s2) { return (static_cast<u8>(s1) & MASK_STEP_TYPE) == (static_cast<u8>(s2) & MASK_STEP_TYPE); }
		static bool sameFamily(const steps s1, const steps s2) { return (static_cast<u8>(s1) & MASK_STEP_FAMILY) == (static_cast<u8>(s2) & MASK_STEP_FAMILY); }
		static bool sameAxis(const steps s1, const steps s2) { return (static_cast<u8>(s1) & MASK_STEP_AXIS_GROUP) == (static_cast<u8>(s2) & MASK_STEP_AXIS_GROUP); }
		
		static bool isxRotation(const steps s) { return isRotation(s) && isAxisX(s); }
		static bool isyRotation(const steps s) { return isRotation(s) && isAxisY(s); }
		static bool iszRotation(const steps s) { return isRotation(s) && isAxisZ(s); }

		static bool isUMov(const steps s) { return isSimple(s) && isAxisY(s) && isMainSide(s); }
		static bool isDMov(const steps s) { return isSimple(s) && isAxisY(s) && isSecondarySide(s); }
		static bool isFMov(const steps s) { return isSimple(s) && isAxisZ(s) && isMainSide(s); }
		static bool isBMov(const steps s) { return isSimple(s) && isAxisZ(s) && isSecondarySide(s); }
		static bool isRMov(const steps s) { return isSimple(s) && isAxisX(s) && isMainSide(s); }
		static bool isLMov(const steps s) { return isSimple(s) && isAxisX(s) && isSecondarySide(s); }

		// Check if two or three steps can be joined; if true, gives the joined step
		static bool joinSteps(const steps, const steps, steps&);
		static bool joinSteps(const steps, const steps, const steps, steps&);
		
		// Algorithm strings clean up functions
		static bool checkParentheses(const std::string&); // Check the parentheses in a string (final nest == 0 and nest always >= 0)
		static void cleanUpDoubleMovs(std::string&); // Clean up double movements (2' or '2 changed by 2)
		static void cleanUp_wNotation(std::string&); // Clean up _w notation for double movements (Uw changed by u and so on)
		static bool isNotAllowedChar(const char); // Check forbidden chars for an algorithm string
		static void removeNotAllowedChars(std::string&); // Remove not allowed chars in the given string
		static void cleanUp(std::string&); // Clean up strings before convert to algorithm (check parentheses, allowed chars, double movs, _w notation)
		
		static const char* getStepText(const steps s) { return stepTexts[static_cast<uint>(s)]; }
		static const char* getMetricText(const metrics m) { return metricTexts[static_cast<uint>(m)]; }
		
		static bool isSimple(const alg&); // Returns true if all steps are simple
		static bool hasRotations(const alg&); // Returns true if algorithm contains almost a rotation
		
		static size_t longestCommonSubAlg(const alg&, const alg&); // Longest common subalgorithm
		static size_t difference(const alg&, const alg&); // Number of movements difference in each position
		static size_t levenshteinDistance(const alg&, const alg&); // Levenshtein distance (0 -> algorithms are identical)
		// Returns false if the difference between the algorithms exceeds the limit value / true -> similar algorithms
		static bool levenshteinDistance(const alg&, const alg&, const size_t);

		// Static arrays with selected movements
		const static std::array<steps, 54u> movsAll;
		const static std::array<steps, 18u> movsSingle, movsDouble;
		const static std::array<steps, 9u> movsRots, movsInner;
		const static std::array<steps, 4u> movs_U, movs_D, movs_F, movs_B, movs_R, movs_L,
										   movs_u, movs_d, movs_f, movs_b, movs_r, movs_l,
										   movs_E, movs_S, movs_M, movs_y, movs_z, movs_x;

		const static alg emptyAlg; // Empty algorithm

	private:
		static constexpr size_t SEQ_INIT_CAPACITY = 16ul; // Initial sequence capacity for empty algorithms
		std::vector<steps> seq; // Algorithm movements and marks (sequence steps)

		const static std::array<steps, 256u> stepsInverted, 
											  steps_y, steps_yp, steps_y2, 
											  steps_z, steps_zp, steps_z2, 
											  steps_x, steps_xp, steps_x2,
											  stepsMirror_y, stepsMirror_z, stepsMirror_x;
		const static std::array<steps[3], 256u> stepsSubst; // Array to get a step in equivalent three single steps
		
		// Array with all step texts
		const static std::array<char[3], 256u> stepTexts;

		// Array with all metric texts
		const static std::array<char[4], 5u> metricTexts;
	};

}
