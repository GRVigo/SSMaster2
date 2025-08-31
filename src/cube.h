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

#include "alg.h"

namespace cubeR {

	class cube {

		protected:
		
		static constexpr u16 MASK16_1BIT = 0x1u, MASK16_2BITS = 0x3u;
		static constexpr u32 MASK32_2BITS = 0x3ul, MASK32_3BITS = 0x7ul;
		static constexpr u64 MASK64_4BITS = 0xFull;

		// Corners order is selected to simplify the related corner-slot check
		static constexpr u32 CORNER_WGR = 0ul, CORNER_WBO = 1ul, CORNER_YGO = 2ul, CORNER_YBR = 3ul,
							 CORNER_YBO = 4ul, CORNER_YGR = 5ul, CORNER_WBR = 6ul, CORNER_WGO = 7ul;
		static constexpr int SHF_WGR = (CORNER_WGR << 2), SHF_WGO = (CORNER_WGO << 2),
							 SHF_WBR = (CORNER_WBR << 2), SHF_WBO = (CORNER_WBO << 2),
							 SHF_YGR = (CORNER_YGR << 2), SHF_YGO = (CORNER_YGO << 2),
							 SHF_YBR = (CORNER_YBR << 2), SHF_YBO = (CORNER_YBO << 2),
							 SHF_WGR_WGO = (SHF_WGR > SHF_WGO) ? (SHF_WGR - SHF_WGO) : (SHF_WGO - SHF_WGR),
							 SHF_WGR_WBR = (SHF_WGR > SHF_WBR) ? (SHF_WGR - SHF_WBR) : (SHF_WBR - SHF_WGR),
							 SHF_WGR_WBO = (SHF_WGR > SHF_WBO) ? (SHF_WGR - SHF_WBO) : (SHF_WBO - SHF_WGR),
							 SHF_WGR_YGR = (SHF_WGR > SHF_YGR) ? (SHF_WGR - SHF_YGR) : (SHF_YGR - SHF_WGR),
							 SHF_WGR_YGO = (SHF_WGR > SHF_YGO) ? (SHF_WGR - SHF_YGO) : (SHF_YGO - SHF_WGR),
							 SHF_WGR_YBR = (SHF_WGR > SHF_YBR) ? (SHF_WGR - SHF_YBR) : (SHF_YBR - SHF_WGR),
							 SHF_WGR_YBO = (SHF_WGR > SHF_YBO) ? (SHF_WGR - SHF_YBO) : (SHF_YBO - SHF_WGR),
							 SHF_WGO_WGR = (SHF_WGO > SHF_WGR) ? (SHF_WGO - SHF_WGR) : (SHF_WGR - SHF_WGO),
							 SHF_WGO_WBR = (SHF_WGO > SHF_WBR) ? (SHF_WGO - SHF_WBR) : (SHF_WBR - SHF_WGO),
							 SHF_WGO_WBO = (SHF_WGO > SHF_WBO) ? (SHF_WGO - SHF_WBO) : (SHF_WBO - SHF_WGO),
							 SHF_WGO_YGR = (SHF_WGO > SHF_YGR) ? (SHF_WGO - SHF_YGR) : (SHF_YGR - SHF_WGO),
							 SHF_WGO_YGO = (SHF_WGO > SHF_YGO) ? (SHF_WGO - SHF_YGO) : (SHF_YGO - SHF_WGO),
							 SHF_WGO_YBR = (SHF_WGO > SHF_YBR) ? (SHF_WGO - SHF_YBR) : (SHF_YBR - SHF_WGO),
							 SHF_WGO_YBO = (SHF_WGO > SHF_YBO) ? (SHF_WGO - SHF_YBO) : (SHF_YBO - SHF_WGO),
							 SHF_WBR_WGR = (SHF_WBR > SHF_WGR) ? (SHF_WBR - SHF_WGR) : (SHF_WGR - SHF_WBR),
							 SHF_WBR_WGO = (SHF_WBR > SHF_WGO) ? (SHF_WBR - SHF_WGO) : (SHF_WGO - SHF_WBR),
							 SHF_WBR_WBO = (SHF_WBR > SHF_WBO) ? (SHF_WBR - SHF_WBO) : (SHF_WBO - SHF_WBR),
							 SHF_WBR_YGR = (SHF_WBR > SHF_YGR) ? (SHF_WBR - SHF_YGR) : (SHF_YGR - SHF_WBR),
							 SHF_WBR_YGO = (SHF_WBR > SHF_YGO) ? (SHF_WBR - SHF_YGO) : (SHF_YGO - SHF_WBR),
							 SHF_WBR_YBR = (SHF_WBR > SHF_YBR) ? (SHF_WBR - SHF_YBR) : (SHF_YBR - SHF_WBR),
							 SHF_WBR_YBO = (SHF_WBR > SHF_YBO) ? (SHF_WBR - SHF_YBO) : (SHF_YBO - SHF_WBR),
							 SHF_WBO_WGR = (SHF_WBO > SHF_WGR) ? (SHF_WBO - SHF_WGR) : (SHF_WGR - SHF_WBO),
							 SHF_WBO_WGO = (SHF_WBO > SHF_WGO) ? (SHF_WBO - SHF_WGO) : (SHF_WGO - SHF_WBO),
							 SHF_WBO_WBR = (SHF_WBO > SHF_WBR) ? (SHF_WBO - SHF_WBR) : (SHF_WBR - SHF_WBO),
							 SHF_WBO_YGR = (SHF_WBO > SHF_YGR) ? (SHF_WBO - SHF_YGR) : (SHF_YGR - SHF_WBO),
							 SHF_WBO_YGO = (SHF_WBO > SHF_YGO) ? (SHF_WBO - SHF_YGO) : (SHF_YGO - SHF_WBO),
							 SHF_WBO_YBR = (SHF_WBO > SHF_YBR) ? (SHF_WBO - SHF_YBR) : (SHF_YBR - SHF_WBO),
							 SHF_WBO_YBO = (SHF_WBO > SHF_YBO) ? (SHF_WBO - SHF_YBO) : (SHF_YBO - SHF_WBO),
							 SHF_YGR_WGR = (SHF_YGR > SHF_WGR) ? (SHF_YGR - SHF_WGR) : (SHF_WGR - SHF_YGR),
							 SHF_YGR_WGO = (SHF_YGR > SHF_WGO) ? (SHF_YGR - SHF_WGO) : (SHF_WGO - SHF_YGR),
							 SHF_YGR_WBR = (SHF_YGR > SHF_WBR) ? (SHF_YGR - SHF_WBR) : (SHF_WBR - SHF_YGR),
							 SHF_YGR_WBO = (SHF_YGR > SHF_WBO) ? (SHF_YGR - SHF_WBO) : (SHF_WBO - SHF_YGR),
							 SHF_YGR_YGO = (SHF_YGR > SHF_YGO) ? (SHF_YGR - SHF_YGO) : (SHF_YGO - SHF_YGR),
							 SHF_YGR_YBR = (SHF_YGR > SHF_YBR) ? (SHF_YGR - SHF_YBR) : (SHF_YBR - SHF_YGR),
							 SHF_YGR_YBO = (SHF_YGR > SHF_YBO) ? (SHF_YGR - SHF_YBO) : (SHF_YBO - SHF_YGR),
							 SHF_YGO_WGR = (SHF_YGO > SHF_WGR) ? (SHF_YGO - SHF_WGR) : (SHF_WGR - SHF_YGO),
							 SHF_YGO_WGO = (SHF_YGO > SHF_WGO) ? (SHF_YGO - SHF_WGO) : (SHF_WGO - SHF_YGO),
							 SHF_YGO_WBR = (SHF_YGO > SHF_WBR) ? (SHF_YGO - SHF_WBR) : (SHF_WBR - SHF_YGO),
							 SHF_YGO_WBO = (SHF_YGO > SHF_WBO) ? (SHF_YGO - SHF_WBO) : (SHF_WBO - SHF_YGO),
							 SHF_YGO_YGR = (SHF_YGO > SHF_YGR) ? (SHF_YGO - SHF_YGR) : (SHF_YGR - SHF_YGO),
							 SHF_YGO_YBR = (SHF_YGO > SHF_YBR) ? (SHF_YGO - SHF_YBR) : (SHF_YBR - SHF_YGO),
							 SHF_YGO_YBO = (SHF_YGO > SHF_YBO) ? (SHF_YGO - SHF_YBO) : (SHF_YBO - SHF_YGO),
							 SHF_YBR_WGR = (SHF_YBR > SHF_WGR) ? (SHF_YBR - SHF_WGR) : (SHF_WGR - SHF_YBR),
							 SHF_YBR_WGO = (SHF_YBR > SHF_WGO) ? (SHF_YBR - SHF_WGO) : (SHF_WGO - SHF_YBR),
							 SHF_YBR_WBR = (SHF_YBR > SHF_WBR) ? (SHF_YBR - SHF_WBR) : (SHF_WBR - SHF_YBR),
							 SHF_YBR_WBO = (SHF_YBR > SHF_WBO) ? (SHF_YBR - SHF_WBO) : (SHF_WBO - SHF_YBR),
							 SHF_YBR_YGR = (SHF_YBR > SHF_YGR) ? (SHF_YBR - SHF_YGR) : (SHF_YGR - SHF_YBR),
							 SHF_YBR_YGO = (SHF_YBR > SHF_YGO) ? (SHF_YBR - SHF_YGO) : (SHF_YGO - SHF_YBR),
							 SHF_YBR_YBO = (SHF_YBR > SHF_YBO) ? (SHF_YBR - SHF_YBO) : (SHF_YBO - SHF_YBR),
							 SHF_YBO_WGR = (SHF_YBO > SHF_WGR) ? (SHF_YBO - SHF_WGR) : (SHF_WGR - SHF_YBO),
							 SHF_YBO_WGO = (SHF_YBO > SHF_WGO) ? (SHF_YBO - SHF_WGO) : (SHF_WGO - SHF_YBO),
							 SHF_YBO_WBR = (SHF_YBO > SHF_WBR) ? (SHF_YBO - SHF_WBR) : (SHF_WBR - SHF_YBO),
							 SHF_YBO_WBO = (SHF_YBO > SHF_WBO) ? (SHF_YBO - SHF_WBO) : (SHF_WBO - SHF_YBO),
							 SHF_YBO_YGR = (SHF_YBO > SHF_YGR) ? (SHF_YBO - SHF_YGR) : (SHF_YGR - SHF_YBO),
							 SHF_YBO_YGO = (SHF_YBO > SHF_YGO) ? (SHF_YBO - SHF_YGO) : (SHF_YGO - SHF_YBO),
							 SHF_YBO_YBR = (SHF_YBO > SHF_YBR) ? (SHF_YBO - SHF_YBR) : (SHF_YBR - SHF_YBO);

		static constexpr u32 SOLVED_CORNERS = ((CORNER_WGR << SHF_WGR) | (CORNER_WGO << SHF_WGO) |
											   (CORNER_WBR << SHF_WBR) | (CORNER_WBO << SHF_WBO) |
		                                       (CORNER_YGR << SHF_YGR) | (CORNER_YGO << SHF_YGO) |
											   (CORNER_YBR << SHF_YBR) | (CORNER_YBO << SHF_YBO));

		static constexpr u32 MASK_WGR = (MASK32_3BITS << SHF_WGR), MASK_WGO = (MASK32_3BITS << SHF_WGO),
							 MASK_WBR = (MASK32_3BITS << SHF_WBR), MASK_WBO = (MASK32_3BITS << SHF_WBO),
							 MASK_YGR = (MASK32_3BITS << SHF_YGR), MASK_YGO = (MASK32_3BITS << SHF_YGO),
							 MASK_YBR = (MASK32_3BITS << SHF_YBR), MASK_YBO = (MASK32_3BITS << SHF_YBO),
							 MASK_CORNERS_W = (MASK_WGR | MASK_WGO | MASK_WBR | MASK_WBO),
							 MASK_CORNERS_Y = (MASK_YGR | MASK_YGO | MASK_YBR | MASK_YBO),
							 MASK_CORNERS_G = (MASK_WGR | MASK_WGO | MASK_YGR | MASK_YGO),
							 MASK_CORNERS_B = (MASK_WBR | MASK_WBO | MASK_YBR | MASK_YBO),
							 MASK_CORNERS_R = (MASK_WGR | MASK_WBR | MASK_YGR | MASK_YBR),
							 MASK_CORNERS_O = (MASK_WGO | MASK_WBO | MASK_YGO | MASK_YBO);
		
		static constexpr u16 CORNER_DIR_WY = 0u, CORNER_DIR_GB = 1u, CORNER_DIR_RO = 2u, CORNER_DIR_ERROR = 3u,
							 CORNER_STRONG = 0u, CORNER_MEDIUM = 1u, CORNER_WEAK = 2u;
		static constexpr int SHF_DIR_WGR = (SHF_WGR >> 1), SHF_DIR_WGO = (SHF_WGO >> 1), 
							 SHF_DIR_WBR = (SHF_WBR >> 1), SHF_DIR_WBO = (SHF_WBO >> 1),
							 SHF_DIR_YGR = (SHF_YGR >> 1), SHF_DIR_YGO = (SHF_YGO >> 1),
							 SHF_DIR_YBR = (SHF_YBR >> 1), SHF_DIR_YBO = (SHF_YBO >> 1);
		static constexpr u16 SOLVED_CORNERS_DIR = ((CORNER_DIR_WY << SHF_DIR_WGR) | (CORNER_DIR_WY << SHF_DIR_WGO) |
												   (CORNER_DIR_WY << SHF_DIR_WBR) | (CORNER_DIR_WY << SHF_DIR_WBO) |
												   (CORNER_DIR_WY << SHF_DIR_YGR) | (CORNER_DIR_WY << SHF_DIR_YGO) |
		                                       	   (CORNER_DIR_WY << SHF_DIR_YBR) | (CORNER_DIR_WY << SHF_DIR_YBO));

		static constexpr u16 MASK_DIR_WGR = (MASK16_2BITS << SHF_DIR_WGR), MASK_DIR_WGO = (MASK16_2BITS << SHF_DIR_WGO),
							 MASK_DIR_WBR = (MASK16_2BITS << SHF_DIR_WBR), MASK_DIR_WBO = (MASK16_2BITS << SHF_DIR_WBO),
							 MASK_DIR_YGR = (MASK16_2BITS << SHF_DIR_YGR), MASK_DIR_YGO = (MASK16_2BITS << SHF_DIR_YGO),
							 MASK_DIR_YBR = (MASK16_2BITS << SHF_DIR_YBR), MASK_DIR_YBO = (MASK16_2BITS << SHF_DIR_YBO),
							 MASK_CORNERS_DIR_W = (MASK_DIR_WGR | MASK_DIR_WGO | MASK_DIR_WBR | MASK_DIR_WBO),
							 MASK_CORNERS_DIR_Y = (MASK_DIR_YGR | MASK_DIR_YGO | MASK_DIR_YBR | MASK_DIR_YBO),
							 MASK_CORNERS_DIR_G = (MASK_DIR_WGR | MASK_DIR_WGO | MASK_DIR_YGR | MASK_DIR_YGO),
							 MASK_CORNERS_DIR_B = (MASK_DIR_WBR | MASK_DIR_WBO | MASK_DIR_YBR | MASK_DIR_YBO),
							 MASK_CORNERS_DIR_R = (MASK_DIR_WGR | MASK_DIR_WBR | MASK_DIR_YGR | MASK_DIR_YBR),
							 MASK_CORNERS_DIR_O = (MASK_DIR_WGO | MASK_DIR_WBO | MASK_DIR_YGO | MASK_DIR_YBO);

		// Constants for edges
		static constexpr u64 EDGE_WG = 0ull, EDGE_WB = 1ull, EDGE_WR = 2ull, EDGE_WO = 3ull,
							 EDGE_YG = 4ull, EDGE_YB = 5ull, EDGE_YR = 6ull, EDGE_YO = 7ull,
							 EDGE_GR = 8ull, EDGE_GO = 9ull, EDGE_BR = 10ull, EDGE_BO = 11ull;

		static constexpr auto SHF_WG = 0, SHF_WB = 4, SHF_WR = 8, SHF_WO = 12,
							  SHF_YG = 16, SHF_YB = 20, SHF_YR = 24, SHF_YO = 28,
							  SHF_GR = 32, SHF_GO = 36, SHF_BR = 40, SHF_BO = 44,
							  SHF_WG_WB_LFT = 4, SHF_WG_WR_LFT = 8, SHF_WG_WO_LFT = 12, SHF_WG_YG_LFT = 16,
							  SHF_WG_YB_LFT = 20, SHF_WG_YR_LFT = 24, SHF_WG_YO_LFT = 28, SHF_WG_GR_LFT = 32,
							  SHF_WG_GO_LFT = 36, SHF_WG_BR_LFT = 40, SHF_WG_BO_LFT = 44,
							  SHF_WB_WG_RGT = 4, SHF_WB_WR_LFT = 4, SHF_WB_WO_LFT = 8, SHF_WB_YG_LFT = 12,
							  SHF_WB_YB_LFT = 16, SHF_WB_YR_LFT = 20, SHF_WB_YO_LFT = 24, SHF_WB_GR_LFT = 28,
							  SHF_WB_GO_LFT = 32, SHF_WB_BR_LFT = 36, SHF_WB_BO_LFT = 40,
							  SHF_WR_WG_RGT = 8, SHF_WR_WB_RGT = 4, SHF_WR_WO_LFT = 4, SHF_WR_YG_LFT = 8,
							  SHF_WR_YB_LFT = 12, SHF_WR_YR_LFT = 16, SHF_WR_YO_LFT = 20, SHF_WR_GR_LFT = 24,
							  SHF_WR_GO_LFT = 28, SHF_WR_BR_LFT = 32, SHF_WR_BO_LFT = 36,
							  SHF_WO_WG_RGT = 12, SHF_WO_WB_RGT = 8, SHF_WO_WR_RGT = 4, SHF_WO_YG_LFT = 4,
							  SHF_WO_YB_LFT = 8, SHF_WO_YR_LFT = 12, SHF_WO_YO_LFT = 16,SHF_WO_GR_LFT = 20,
							  SHF_WO_GO_LFT = 24, SHF_WO_BR_LFT = 28, SHF_WO_BO_LFT = 32,
							  SHF_YG_WG_RGT = 16, SHF_YG_WB_RGT = 12, SHF_YG_WR_RGT = 8, SHF_YG_WO_RGT = 4,
							  SHF_YG_YB_LFT = 4, SHF_YG_YR_LFT = 8, SHF_YG_YO_LFT = 12, SHF_YG_GR_LFT = 16,
							  SHF_YG_GO_LFT = 20, SHF_YG_BR_LFT = 24, SHF_YG_BO_LFT = 28,
							  SHF_YB_WG_RGT = 20, SHF_YB_WB_RGT = 16, SHF_YB_WR_RGT = 12, SHF_YB_WO_RGT = 8,
							  SHF_YB_YG_RGT = 4, SHF_YB_YR_LFT = 4, SHF_YB_YO_LFT = 8, SHF_YB_GR_LFT = 12,
							  SHF_YB_GO_LFT = 16, SHF_YB_BR_LFT = 20, SHF_YB_BO_LFT = 24,
							  SHF_YR_WG_RGT = 24, SHF_YR_WB_RGT = 20, SHF_YR_WR_RGT = 16, SHF_YR_WO_RGT = 12,
							  SHF_YR_YG_RGT = 8, SHF_YR_YB_RGT = 4, SHF_YR_YO_LFT = 4, SHF_YR_GR_LFT = 8,
							  SHF_YR_GO_LFT = 12, SHF_YR_BR_LFT = 16, SHF_YR_BO_LFT = 20,
							  SHF_YO_WG_RGT = 28, SHF_YO_WB_RGT = 24, SHF_YO_WR_RGT = 20, SHF_YO_WO_RGT = 16,
							  SHF_YO_YG_RGT = 12, SHF_YO_YB_RGT = 8, SHF_YO_YR_RGT = 4, SHF_YO_GR_LFT = 4,
							  SHF_YO_GO_LFT = 8, SHF_YO_BR_LFT = 12, SHF_YO_BO_LFT = 16,
							  SHF_GR_WG_RGT = 32, SHF_GR_WB_RGT = 28, SHF_GR_WR_RGT = 24, SHF_GR_WO_RGT = 20,
							  SHF_GR_YG_RGT = 16, SHF_GR_YB_RGT = 12, SHF_GR_YR_RGT = 8, SHF_GR_YO_RGT = 4,
							  SHF_GR_GO_LFT = 4, SHF_GR_BR_LFT = 8, SHF_GR_BO_LFT = 12,
							  SHF_GO_WG_RGT = 36, SHF_GO_WB_RGT = 32, SHF_GO_WR_RGT = 28, SHF_GO_WO_RGT = 24,
							  SHF_GO_YG_RGT = 20, SHF_GO_YB_RGT = 16, SHF_GO_YR_RGT = 12, SHF_GO_YO_RGT = 8,
							  SHF_GO_GR_RGT = 4, SHF_GO_BR_LFT = 4, SHF_GO_BO_LFT = 8,
							  SHF_BR_WG_RGT = 40, SHF_BR_WB_RGT = 36, SHF_BR_WR_RGT = 32, SHF_BR_WO_RGT = 28,
							  SHF_BR_YG_RGT = 24, SHF_BR_YB_RGT = 20, SHF_BR_YR_RGT = 16, SHF_BR_YO_RGT = 12,
							  SHF_BR_GR_RGT = 8, SHF_BR_GO_RGT = 4, SHF_BR_BO_LFT = 4,
							  SHF_BO_WG_RGT = 44, SHF_BO_WB_RGT = 40, SHF_BO_WR_RGT = 36, SHF_BO_WO_RGT = 32,
							  SHF_BO_YG_RGT = 28, SHF_BO_YB_RGT = 24, SHF_BO_YR_RGT = 20, SHF_BO_YO_RGT = 16,
							  SHF_BO_GR_RGT = 12, SHF_BO_GO_RGT = 8, SHF_BO_BR_RGT = 4;

		static constexpr u64 SOLVED_EDGES = ((EDGE_WG << SHF_WG) | (EDGE_WB << SHF_WB) | 
											 (EDGE_WR << SHF_WR) | (EDGE_WO << SHF_WO) |
											 (EDGE_YG << SHF_YG) | (EDGE_YB << SHF_YB) | 
											 (EDGE_YR << SHF_YR) | (EDGE_YO << SHF_YO) |
											 (EDGE_GR << SHF_GR) | (EDGE_GO << SHF_GO) | 
											 (EDGE_BR << SHF_BR) | (EDGE_BO << SHF_BO));

		static constexpr u64 MASK_WG = (MASK64_4BITS << SHF_WG), MASK_WB = (MASK64_4BITS << SHF_WB),
							 MASK_WR = (MASK64_4BITS << SHF_WR), MASK_WO = (MASK64_4BITS << SHF_WO),
							 MASK_YG = (MASK64_4BITS << SHF_YG), MASK_YB = (MASK64_4BITS << SHF_YB),
							 MASK_YR = (MASK64_4BITS << SHF_YR), MASK_YO = (MASK64_4BITS << SHF_YO),
							 MASK_GR = (MASK64_4BITS << SHF_GR), MASK_GO = (MASK64_4BITS << SHF_GO),
							 MASK_BR = (MASK64_4BITS << SHF_BR), MASK_BO = (MASK64_4BITS << SHF_BO),
							 MASK_EDGES_W = (MASK_WG | MASK_WB | MASK_WR | MASK_WO),
							 MASK_EDGES_Y = (MASK_YG | MASK_YB | MASK_YR | MASK_YO),
							 MASK_EDGES_G = (MASK_WG | MASK_YG | MASK_GR | MASK_GO),
							 MASK_EDGES_B = (MASK_WB | MASK_YB | MASK_BR | MASK_BO),
							 MASK_EDGES_R = (MASK_WR | MASK_YR | MASK_GR | MASK_BR),
							 MASK_EDGES_O = (MASK_WO | MASK_YO | MASK_GO | MASK_BO),
							 MASK_EDGES_E = (MASK_GR | MASK_GO | MASK_BR | MASK_BO);

		static constexpr u16 EDGE_DIR_POS = 0u, EDGE_DIR_NEG = 1u;

		static constexpr auto SHF_DIR_WG = 0, SHF_DIR_WB = 1, SHF_DIR_WR = 2, SHF_DIR_WO = 3, SHF_DIR_YG = 4, SHF_DIR_YB = 5,
							  SHF_DIR_YR = 6, SHF_DIR_YO = 7, SHF_DIR_GR = 8, SHF_DIR_GO = 9, SHF_DIR_BR = 10, SHF_DIR_BO = 11;

		static constexpr u16 SOLVED_EDGES_DIR = ((EDGE_DIR_POS << SHF_DIR_WG) | (EDGE_DIR_POS << SHF_DIR_WB) |
												 (EDGE_DIR_POS << SHF_DIR_WR) | (EDGE_DIR_POS << SHF_DIR_WO) |
												 (EDGE_DIR_POS << SHF_DIR_YG) | (EDGE_DIR_POS << SHF_DIR_YB) |
												 (EDGE_DIR_POS << SHF_DIR_YR) | (EDGE_DIR_POS << SHF_DIR_YO) |
												 (EDGE_DIR_POS << SHF_DIR_GR) | (EDGE_DIR_POS << SHF_DIR_GO) |
												 (EDGE_DIR_POS << SHF_DIR_BR) | (EDGE_DIR_POS << SHF_DIR_BO));

		static constexpr u16 MASK_DIR_WG = (MASK16_1BIT << SHF_DIR_WG), MASK_DIR_WB = (MASK16_1BIT << SHF_DIR_WB),
							 MASK_DIR_WR = (MASK16_1BIT << SHF_DIR_WR), MASK_DIR_WO = (MASK16_1BIT << SHF_DIR_WO),
							 MASK_DIR_YG = (MASK16_1BIT << SHF_DIR_YG), MASK_DIR_YB = (MASK16_1BIT << SHF_DIR_YB),
							 MASK_DIR_YR = (MASK16_1BIT << SHF_DIR_YR), MASK_DIR_YO = (MASK16_1BIT << SHF_DIR_YO),
							 MASK_DIR_GR = (MASK16_1BIT << SHF_DIR_GR), MASK_DIR_GO = (MASK16_1BIT << SHF_DIR_GO),
							 MASK_DIR_BR = (MASK16_1BIT << SHF_DIR_BR), MASK_DIR_BO = (MASK16_1BIT << SHF_DIR_BO),
							 MASK_EDGES_DIR_W = (MASK_DIR_WG | MASK_DIR_WB | MASK_DIR_WR | MASK_DIR_WO),
							 MASK_EDGES_DIR_Y = (MASK_DIR_YG | MASK_DIR_YB | MASK_DIR_YR | MASK_DIR_YO),
							 MASK_EDGES_DIR_G = (MASK_DIR_WG | MASK_DIR_YG | MASK_DIR_GR | MASK_DIR_GO),
							 MASK_EDGES_DIR_B = (MASK_DIR_WB | MASK_DIR_YB | MASK_DIR_BR | MASK_DIR_BO),
							 MASK_EDGES_DIR_R = (MASK_DIR_WR | MASK_DIR_YR | MASK_DIR_GR | MASK_DIR_BR),
							 MASK_EDGES_DIR_O = (MASK_DIR_WO | MASK_DIR_YO | MASK_DIR_GO | MASK_DIR_BO),
							 MASK_EDGES_DIR_E = (MASK_DIR_GR | MASK_DIR_GO | MASK_DIR_BR | MASK_DIR_BO);

		public:

		// Cube orientation: first letter = up color, second leter = front color, last letter = right color
		enum class spins : u8 { // Cube orientations
			WGR, WBO, YGO, YBR, RGY, RBW, OGW, OBY,
			WRB, WOG, YRG, YOB, GRW, GOY, BRY, BOW,
			GWO, GYR, BWR, BYO, RWG, RYB, OWB, OYG
		};

		enum class centers : u8 { // Center pieces
			W = 0u, Y = 1U, G = 2u, B = 3u, R = 4u, O = 5u
		};

		enum class center_slots : u8 { // Center slots
			W = 0u, Y = 1U, G = 2u, B = 3u, R = 4u, O = 5u
		};

		enum class center_racks : u8 { // Center racks
			U = 0u, D = 1U, F = 2u, B = 3u, R = 4u, L = 5u
		};

		enum class corners : u8 { // Corner pieces
			WGR = static_cast<u8>(CORNER_WGR), WGO = static_cast<u8>(CORNER_WGO),
			WBR = static_cast<u8>(CORNER_WBR), WBO = static_cast<u8>(CORNER_WBO),
			YGR = static_cast<u8>(CORNER_YGR), YGO = static_cast<u8>(CORNER_YGO),
			YBR = static_cast<u8>(CORNER_YBR), YBO = static_cast<u8>(CORNER_YBO),
		};

		enum class corner_slots : u8 { // Corner slots
			WGR = static_cast<u8>(CORNER_WGR), WGO = static_cast<u8>(CORNER_WGO),
			WBR = static_cast<u8>(CORNER_WBR), WBO = static_cast<u8>(CORNER_WBO),
			YGR = static_cast<u8>(CORNER_YGR), YGO = static_cast<u8>(CORNER_YGO),
			YBR = static_cast<u8>(CORNER_YBR), YBO = static_cast<u8>(CORNER_YBO),
		};

		enum class corner_racks : u8 { // Corner racks
			UFR = static_cast<u8>(CORNER_WGR), UFL = static_cast<u8>(CORNER_WGO),
			UBR = static_cast<u8>(CORNER_WBR), UBL = static_cast<u8>(CORNER_WBO),
			DFR = static_cast<u8>(CORNER_YGR), DFL = static_cast<u8>(CORNER_YGO),
			DBR = static_cast<u8>(CORNER_YBR), DBL = static_cast<u8>(CORNER_YBO),
		};

		enum class corner_orientations : u8 { // Corner orientations
			STRONG = static_cast<u8>(CORNER_STRONG), 
			MEDIUM = static_cast<u8>(CORNER_MEDIUM), 
			WEAK = static_cast<u8>(CORNER_WEAK)
		};

		enum class edges : u8 { // Edge pieces
			WG = static_cast<u8>(EDGE_WG), WB = static_cast<u8>(EDGE_WB),
			WR = static_cast<u8>(EDGE_WR), WO = static_cast<u8>(EDGE_WO),
			YG = static_cast<u8>(EDGE_YG), YB = static_cast<u8>(EDGE_YB),
			YR = static_cast<u8>(EDGE_YR), YO = static_cast<u8>(EDGE_YO),
			GR = static_cast<u8>(EDGE_GR), GO = static_cast<u8>(EDGE_GO),
			BR = static_cast<u8>(EDGE_BR), BO = static_cast<u8>(EDGE_BO)
		};

		enum class edge_slots : u8 { // Edge slots
			WG = static_cast<u8>(EDGE_WG), WB = static_cast<u8>(EDGE_WB),
			WR = static_cast<u8>(EDGE_WR), WO = static_cast<u8>(EDGE_WO),
			YG = static_cast<u8>(EDGE_YG), YB = static_cast<u8>(EDGE_YB),
			YR = static_cast<u8>(EDGE_YR), YO = static_cast<u8>(EDGE_YO),
			GR = static_cast<u8>(EDGE_GR), GO = static_cast<u8>(EDGE_GO),
			BR = static_cast<u8>(EDGE_BR), BO = static_cast<u8>(EDGE_BO)
		};

		enum class edge_racks : u8 { // Edge racks
			UF = static_cast<u8>(EDGE_WG), UB = static_cast<u8>(EDGE_WB),
			UR = static_cast<u8>(EDGE_WR), UL = static_cast<u8>(EDGE_WO),
			DF = static_cast<u8>(EDGE_YG), DB = static_cast<u8>(EDGE_YB),
			DR = static_cast<u8>(EDGE_YR), DL = static_cast<u8>(EDGE_YO),
			FR = static_cast<u8>(EDGE_GR), FL = static_cast<u8>(EDGE_GO),
			BR = static_cast<u8>(EDGE_BR), BL = static_cast<u8>(EDGE_BO)
		};

		enum class edge_orientations : u8 { // Edge orientations
			POS = static_cast<u8>(EDGE_DIR_POS), NEG = static_cast<u8>(EDGE_DIR_NEG)
		};

		enum class groups : u8 { // Groups of cube pieces
			NONE, CORNERS, EDGES, ALL,
			UF, UB, UR, UL, DF, DB, DR, DL, FR, FL, BR, BL, // Single edges
			UFR, UFL, UBR, UBL, DFR, DFL, DBR, DBL, // Single corners
			CROSS_U, CROSS_D, CROSS_F, CROSS_B, CROSS_R, CROSS_L, // All edges in a layer
			CORNERS_U, CORNERS_D, CORNERS_F, CORNERS_B, CORNERS_R, CORNERS_L, // All corners in a layer
			LAYER_U, LAYER_D, LAYER_F, LAYER_B, LAYER_R, LAYER_L, LAYER_E, LAYER_S, LAYER_M, // All corners & edges in a layer
			F2L_u, F2L_d, F2L_f, F2L_b, F2L_r, F2L_l, // First two layers
			PAIR_uFR, PAIR_uFL, PAIR_uBR, PAIR_uBL, PAIR_dFR, PAIR_dFL, PAIR_dBR, PAIR_dBL,
			PAIR_UfR, PAIR_UfL, PAIR_UbR, PAIR_UbL, PAIR_DfR, PAIR_DfL, PAIR_DbR, PAIR_DbL,
			PAIR_UFr, PAIR_UFl, PAIR_UBr, PAIR_UBl, PAIR_DFr, PAIR_DFl, PAIR_DBr, PAIR_DBl,
			LINE_UM, LINE_US, LINE_DM, LINE_DS, LINE_FE, LINE_FM, LINE_BE, LINE_BM, LINE_RE, LINE_RS, LINE_LE, LINE_LS,
			LINE_UF, LINE_UB, LINE_UR, LINE_UL, LINE_DF, LINE_DB, LINE_DR, LINE_DL, LINE_FR, LINE_FL, LINE_BR, LINE_BL,
			ARROW_Df, ARROW_Db, ARROW_Dr, ARROW_Dl, // Three edges in the layer D
			BLOCK122_dFr, BLOCK122_dFl, BLOCK122_dBr, BLOCK122_dBl, BLOCK122_dfR, BLOCK122_dfL, BLOCK122_dbR, BLOCK122_dbL,
			BLOCK123_dF, BLOCK123_dB, BLOCK123_dR, BLOCK123_dL, BLOCK123_Df, BLOCK123_Db, BLOCK123_Dr, BLOCK123_Dl,
			BLOCK222_ufr, BLOCK222_ufl, BLOCK222_ubr, BLOCK222_ubl, BLOCK222_dfr, BLOCK222_dfl, BLOCK222_dbr, BLOCK222_dbl,
			BLOCK223_uf, BLOCK223_ub, BLOCK223_df, BLOCK223_db,
			BLOCK223_ur, BLOCK223_ul, BLOCK223_dr, BLOCK223_dl,
			BLOCK223_fr, BLOCK223_fl, BLOCK223_br, BLOCK223_bl,
			ROUX_L6E, // Roux last six edges
			BELT_E_FR, BELT_E_FL, BELT_E_BR, BELT_E_BL, // Three edges equatorial Mehta belts (excluded edge in the name)
		};

		static constexpr auto N_GROUPS = 144;
		
		using typeMasks = struct masks_status { // Cube status masks for groups of pieces
			u64 ep;
			u32 cp;
			u16 ed, cd;
			masks_status() { clear(); }
			masks_status(u32 _cp, u64 _ep, u16 _cd, u16 _ed) {  cp = _cp; ep = _ep; cd = _cd; ed = _ed; }
			void clear() { cp = 0ul; ep = 0ull; cd = 0u; ed = 0u; }
			bool operator==(const masks_status& rh) const { return (rh.cp == cp) && (rh.cd == cd) && (rh.ep == ep) && (rh.ed == ed); }
			void join(const masks_status& m) { cp |= m.cp; cd |= m.cd; ep |= m.ep; ed |= m.ed; } 
		};
		
		using typeMasksGroups = std::array<typeMasks[24], N_GROUPS>;

		const static typeMasksGroups masksGroups; // Masks for groups of pieces

		// Arrays to follow spins when a cube has a rotation and a spins array
		const static std::array<spins, 24u> spins_y, spins_y2, spins_yp,
											spins_z, spins_z2, spins_zp,
											spins_x, spins_x2, spins_xp,
											spinsAll;

		const static std::array<centers, 6u> centersAll;
		const static std::array<center_slots, 6u> centerSlotsAll;
		const static std::array<center_racks, 6u> centerRacksAll;
		const static std::array<edges, 12u> edgesAll;
		const static std::array<edge_slots, 12u> edgeSlotsAll;
		const static std::array<edge_racks, 12u> edgeRacksAll;
		const static std::array<corners, 8u> cornersAll;
		const static std::array<corner_slots, 8u> cornerSlotsAll;
		const static std::array<corner_racks, 8u> cornerRacksAll;

		const static std::array<char[4], 24u> textSpins; // Array with all spin texts
		const static std::array<char[2], 6u> textCenters; // Array with all center / center slots texts
		const static std::array<char[2], 6u> textCenterRacks; // Array with all center racks texts
		const static std::array<char[3], 12u> textEdges; // Array with all edge / edge slots texts
		const static std::array<char[3], 12u> textEdgeRacks; // Array with all edge racks texts
		const static std::array<char[4], 8u> textCorners; // Array with all corner / corner slots texts
		const static std::array<char[4], 8u> textCornerRacks; // Array with all corner racks texts

		const static center_slots centerSlotsRacks[24][6]; // Center slots from spins and racks
		const static edge_slots edgeSlotsRacks[24][12]; // Edge slots from spins and racks
		const static corner_slots cornerSlotsRacks[24][8]; // Corners slots from spins and racks

		const static center_racks centerRacksSlots[24][6]; // Center racks from spins and slots
		const static edge_racks edgeRacksSlots[24][12]; // Edge racks from spins and slots
		const static corner_racks cornerRacksSlots[24][8]; // Corners rackss from spins and slots

		cube() { reset(); } // Constructor without arguments - solved cube
		cube(const alg& a) : cube() { apply(a); } // Cube with algorithm constructor (developed algorithm)
		void reset(); // Cube to solve condition with default spin (WGR)
		void setSpin(const spins s) { sp = s; } // Force a spin

		static const char* getSpinText(const spins s) { return textSpins[static_cast<uint>(s)]; }
		static const char* getCenterText(const centers c) { return textCenters[static_cast<uint>(c)]; }
		static const char* getCenterSlotText(const center_slots s) { return textCenters[static_cast<uint>(s)]; }
		static const char* getCenterRackText(const center_racks r) { return textCenterRacks[static_cast<uint>(r)]; }
		static const char* getCornerText(const corners c) { return textCorners[static_cast<uint>(c)]; }
		static const char* getCornerSlotText(const corner_slots s) { return textCorners[static_cast<uint>(s)]; }
		static const char* getCornerRackText(const corner_racks r) { return textCornerRacks[static_cast<uint>(r)]; }
		static const char* getEdgeText(const edges e) { return textEdges[static_cast<uint>(e)]; }
		static const char* getEdgeSlotText(const edge_slots s) { return textEdges[static_cast<uint>(s)]; }
		static const char* getEdgeRackText(const edge_racks r) { return textEdgeRacks[static_cast<uint>(r)]; }

		// Equal operator, corners & edges must match, spin is not important
		bool operator==(const cube& rhc) const { return (ep == rhc.ep) && (cp == rhc.cp) && (ed == rhc.ed) && (cd == rhc.cd); }

		// Not equal operator, corners OR edges must not match, spin is not important
		bool operator!=(const cube& rhc) const { return (ep != rhc.ep) || (cp != rhc.cp) || (ed != rhc.ed) || (cd != rhc.cd); }

		// Check if two cubes are identical (edges, corners & spin)
		static bool identical(const cube& c1, const cube& c2) { return (c1.sp == c2.sp) && (c1 == c2); }

		// Cube movements
		void U(); void Up(); void U2(); void D(); void Dp(); void D2();
		void F(); void Fp(); void F2(); void B(); void Bp(); void B2();
		void R(); void Rp(); void R2(); void L(); void Lp(); void L2();
		void u(); void up(); void u2(); void d(); void dp(); void d2();
		void f(); void fp(); void f2(); void b(); void bp(); void b2();
		void r(); void rp(); void r2(); void l(); void lp(); void l2();
		void E(); void Ep(); void E2();	void S(); void Sp(); void S2();
		void M(); void Mp(); void M2();

		// Cube rotations
		static spins y(const spins s)  { return spins_y[static_cast<uint>(s)]; }
		static spins yp(const spins s) { return spins_yp[static_cast<uint>(s)]; }
		static spins y2(const spins s) { return spins_y2[static_cast<uint>(s)]; }
		static spins z(const spins s)  { return spins_z[static_cast<uint>(s)]; }
		static spins zp(const spins s) { return spins_zp[static_cast<uint>(s)]; }
		static spins z2(const spins s) { return spins_z2[static_cast<uint>(s)]; }
		static spins x(const spins s)  { return spins_x[static_cast<uint>(s)]; }
		static spins xp(const spins s) { return spins_xp[static_cast<uint>(s)]; }
		static spins x2(const spins s) { return spins_x2[static_cast<uint>(s)]; }

		void y()  { sp = y(sp);  }
		void yp() { sp = yp(sp); }
		void y2() { sp = y2(sp); }
		void z()  { sp = z(sp);  }
		void zp() { sp = zp(sp); }
		void z2() { sp = z2(sp); }
		void x()  { sp = x(sp);  }
		void xp() { sp = xp(sp); }
		void x2() { sp = x2(sp); }

		void apply(const alg::steps);
		void apply(const alg& a) { for (size_t i = 0u; i < a.size(); i++) apply(a.at(i)); }

		// Get cube status
		spins getSpin() const { return sp; }
        u64 getEP() const { return ep; }
        u16 getED() const { return ed; }
        u32 getCP() const { return cp; }
        u16 getCD() const { return cd; }
		u16 getEO() const; // Get edges orientations from cube status
		u16 getCO() const; // Get corners orientations from cube status

		// Get pieces from slots and racks
		centers getCenter(const center_slots s) const { return static_cast<centers>(s); }
		edges getEdge(const edge_slots s) const { return static_cast<edges>((ep >> (static_cast<uint>(s) << 2)) & MASK64_4BITS); }
		corners getCorner(const corner_slots s) const { return static_cast<corners>((cp >> (static_cast<uint>(s) << 2)) & MASK32_3BITS); }
		centers getCenter(const center_racks r) const { return getCenter(getSlot(r)); }
		edges getEdge(const edge_racks r) const { return getEdge(getSlot(r)); }
		corners getCorner(const corner_racks r) const { return getCorner(getSlot(r)); }

		// Get status from each slot
		u64 getEP(const edge_slots s) const { return (ep >> (static_cast<uint>(s) << 2)) & MASK64_4BITS; }
		u16 getED(const edge_slots s) const { return (ed >> static_cast<uint>(s)) & MASK16_1BIT; }
		u32 getCP(const corner_slots s) const { return (cp >> (static_cast<uint>(s) << 2)) & MASK32_3BITS; }
		u16 getCD(const corner_slots s) const { return (cd >> (static_cast<uint>(s) << 1)) & MASK16_2BITS; }

		// Slots in the cube for pieces
		center_slots getSlot(const centers) const;
		edge_slots getSlot(const edges) const;
		corner_slots getSlot(const corners) const;

		// Get slots from spin and rack
		static center_slots getSlot(const spins s, const center_racks r) { return centerSlotsRacks[static_cast<int>(s)][static_cast<int>(r)]; }
        static edge_slots getSlot(const spins s, const edge_racks r) { return edgeSlotsRacks[static_cast<int>(s)][static_cast<int>(r)]; }
		static corner_slots getSlot(const spins s, const corner_racks r) { return cornerSlotsRacks[static_cast<int>(s)][static_cast<int>(r)]; }
		center_slots getSlot(const center_racks r) const { return getSlot(sp, r); }
		edge_slots getSlot(const edge_racks r) const { return getSlot(sp, r); }
		corner_slots getSlot(const corner_racks r) const { return getSlot(sp, r); }

		// Get racks from spin and slot
		static center_racks getRack(const spins s, const center_slots t) { return centerRacksSlots[static_cast<int>(s)][static_cast<int>(t)]; }
        static edge_racks getRack(const spins s, const edge_slots t) { return edgeRacksSlots[static_cast<int>(s)][static_cast<int>(t)]; }
		static corner_racks getRack(const spins s, const corner_slots t) { return cornerRacksSlots[static_cast<int>(s)][static_cast<int>(t)]; }
		center_racks getRack(const center_slots t) const { return getRack(sp, t); }
		edge_racks getRack(const edge_slots t) const { return getRack(sp, t); }
		corner_racks getRack(const corner_slots t) const { return getRack(sp, t); }

		// Cube checks
		bool isSolvedCP() const { return cp == SOLVED_CORNERS; }
		bool isSolvedCP(const u32 mask) const { return (cp & mask) == (SOLVED_CORNERS & mask); }
		bool isSolvedCD() const { return cd == SOLVED_CORNERS_DIR; }
		bool isSolvedCD(const u16 mask) const { return (cd & mask) == (SOLVED_CORNERS_DIR & mask); }
		bool isSolvedCO() const { return getCO() == SOLVED_CORNERS_DIR; }
		bool isSolvedCO(const u16 mask) const { return (getCO() & mask) == (SOLVED_CORNERS_DIR & mask); }
		bool isSolvedEP() const { return ep == SOLVED_EDGES; }
		bool isSolvedEP(const u64 mask) const { return (ep & mask) == (SOLVED_EDGES & mask); }
		bool isSolvedED() const { return ed == SOLVED_EDGES_DIR; }
		bool isSolvedED(const u16 mask) const { return (ed & mask) == (SOLVED_EDGES_DIR & mask); }
		bool isSolvedEO() const { return getEO() == SOLVED_EDGES_DIR; }
		bool isSolvedEO(const u16 mask) const { return (getEO() & mask) == (SOLVED_EDGES_DIR & mask); }
		bool isSolved() const { return isSolvedCP() && isSolvedCD() && isSolvedEP() && isSolvedED(); }
		bool isSolved(const typeMasks& m) const { return isSolvedCP(m.cp) && isSolvedCD(m.cd) && isSolvedEP(m.ep) && isSolvedED(m.ed); }
		bool isSolved(const groups g) const { return isSolved(getGroupMasks(g)); }
		bool isPlaced(const typeMasks& m) const { return isSolvedCP(m.cp) && isSolvedEP(m.ep); }
		bool isPlaced(const groups g) const { return isPlaced(getGroupMasks(g)); }
		bool isOriented(const typeMasks& m) const { return isSolvedCO(m.cd) && isSolvedEO(m.ed); }
		bool isOriented(const groups g) const { return isOriented(getGroupMasks(g)); }
		bool isSolvedWithUMov(const groups = groups::LAYER_U) const; // Check if last layer group is solved or needs only a <U> movement to be solved
		uint numSolved(const std::vector<groups>&) const; // Gets the number of groups solved from the given groups vector

		// Check if given corner slot is in the up layer
		bool inLayerU(const corner_slots c) const {
			const corner_racks r = getRack(c);
			return r == corner_racks::UFR || r == corner_racks::UFL || r == corner_racks::UBR || r == corner_racks::UBL;
		}

		// Check if given edge slot is in the up layer
		bool inLayerU(const edge_slots e) const {
			const edge_racks r = getRack(e);
			return r == edge_racks::UF || r == edge_racks::UB || r == edge_racks::UR || r == edge_racks::UL;
		}

		// Check if a corner slot and a edge slot are adjacents
		static bool adjacent(const corner_slots, const edge_slots);

		const typeMasks& getGroupMasks(const groups g) const { return getGroupMasks(g, sp); }
		static const typeMasks& getGroupMasks(const groups g, const spins s) { return masksGroups[static_cast<uint>(g)][static_cast<uint>(s)]; }
		
		static const std::vector<corner_slots> getCornerSlotsFromMask(const typeMasks&);
		static const std::vector<edge_slots> getEdgeSlotsFromMask(const typeMasks&);

		static bool isSlotOriented(const u16 _eo, const edge_slots s) { return ((_eo >> static_cast<uint>(s)) & MASK16_1BIT) == EDGE_DIR_POS; }
		static bool isSlotStrong(const u16 _co, const corner_slots s) { return ((_co >> (static_cast<uint>(s) << 1)) & MASK16_2BITS) == CORNER_STRONG; }
		static bool isSlotMedium(const u16 _co, const corner_slots s) { return ((_co >> (static_cast<uint>(s) << 1)) & MASK16_2BITS) == CORNER_MEDIUM; }
		static bool isSlotWeak(const u16 _co, const corner_slots s) { return ((_co >> (static_cast<uint>(s) << 1)) & MASK16_2BITS) == CORNER_WEAK; }

		static bool sameSpin(const alg&); // Checks if an algorithm keeps the same spin before applyed
		static bool sameUpFace(const alg&); // Checks if an algorithm keeps the same face in the up position

		// Gets a chars array with each stickers colors (array must have capacity for 56 chars)
		void getStickerColors(char* const) const;

		private:

		u64 ep; // Edges positions
		u32 cp; // Corners positions
		u16 ed, cd; // Edges & corners directions
		spins sp; // Cube orientation

		// Pre-calculated arrays to speed up the edge directions

		using typeED = std::array<u16, 4096u>;

		const static typeED ED_W1, ED_W2, ED_W3, ED_Y1, ED_Y2, ED_Y3,
							ED_G1, ED_G2, ED_G3, ED_B1, ED_B2, ED_B3,
							ED_R1, ED_R2, ED_R3, ED_O1, ED_O2, ED_O3;

		static typeED genEDW1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_W1(d); } return D; };
		static typeED genEDW2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_W2(d); } return D; };
		static typeED genEDW3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_W3(d); } return D; };
		static typeED genEDY1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_Y1(d); } return D; };
		static typeED genEDY2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_Y2(d); } return D; };
		static typeED genEDY3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_Y3(d); } return D; };
		static typeED genEDG1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_G1(d); } return D; };
		static typeED genEDG2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_G2(d); } return D; };
		static typeED genEDG3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_G3(d); } return D; };
		static typeED genEDB1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_B1(d); } return D; };
		static typeED genEDB2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_B2(d); } return D; };
		static typeED genEDB3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_B3(d); } return D; };
		static typeED genEDR1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_R1(d); } return D; };
		static typeED genEDR2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_R2(d); } return D; };
		static typeED genEDR3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_R3(d); } return D; };
		static typeED genEDO1() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_O1(d); } return D; };
		static typeED genEDO2() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_O2(d); } return D; };
		static typeED genEDO3() { typeED D; u16 i = 0u; for (u16& d : D) { d = i++; ed_O3(d); } return D; };

		// Pre-calculated arrays to speed up the corner directions

		using typeCD = std::array<u16, 65536u>;

		const static typeCD CD_W1, CD_W2, CD_W3, CD_Y1, CD_Y2, CD_Y3,
							CD_G1, CD_G2, CD_G3, CD_B1, CD_B2, CD_B3,
							CD_R1, CD_R2, CD_R3, CD_O1, CD_O2, CD_O3;

		static typeCD genCDW1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_W1(d); } return D; };
		static typeCD genCDW2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_W2(d); } return D; };
		static typeCD genCDW3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_W3(d); } return D; };
		static typeCD genCDY1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_Y1(d); } return D; };
		static typeCD genCDY2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_Y2(d); } return D; };
		static typeCD genCDY3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_Y3(d); } return D; };
		static typeCD genCDG1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_G1(d); } return D; };
		static typeCD genCDG2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_G2(d); } return D; };
		static typeCD genCDG3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_G3(d); } return D; };
		static typeCD genCDB1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_B1(d); } return D; };
		static typeCD genCDB2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_B2(d); } return D; };
		static typeCD genCDB3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_B3(d); } return D; };
		static typeCD genCDR1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_R1(d); } return D; };
		static typeCD genCDR2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_R2(d); } return D; };
		static typeCD genCDR3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_R3(d); } return D; };
		static typeCD genCDO1() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_O1(d); } return D; };
		static typeCD genCDO2() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_O2(d); } return D; };
		static typeCD genCDO3() { typeCD D; u16 i = 0u; for (u16& d : D) { d = i++; cd_O3(d); } return D; };

		// Functions for corners positions
		void cp_W1() { cp = (cp & ~MASK_CORNERS_W) | ((cp & MASK_WGR) << SHF_WGR_WGO) | ((cp & MASK_WGO) >> SHF_WGO_WBO) | ((cp & MASK_WBO) << SHF_WBO_WBR) | ((cp & MASK_WBR) >> SHF_WBR_WGR); }
		void cp_W2() { cp = (cp & ~MASK_CORNERS_W) | ((cp & MASK_WGR) << SHF_WGR_WBO) | ((cp & MASK_WBO) >> SHF_WBO_WGR) | ((cp & MASK_WGO) >> SHF_WGO_WBR) | ((cp & MASK_WBR) << SHF_WBR_WGO); }
		void cp_W3() { cp = (cp & ~MASK_CORNERS_W) | ((cp & MASK_WGR) << SHF_WGR_WBR) | ((cp & MASK_WBR) >> SHF_WBR_WBO) | ((cp & MASK_WBO) << SHF_WBO_WGO) | ((cp & MASK_WGO) >> SHF_WGO_WGR); }
		void cp_Y1() { cp = (cp & ~MASK_CORNERS_Y) | ((cp & MASK_YGR) >> SHF_YGR_YBR) | ((cp & MASK_YBR) << SHF_YBR_YBO) | ((cp & MASK_YBO) >> SHF_YBO_YGO) | ((cp & MASK_YGO) << SHF_YGO_YGR); }
		void cp_Y2() { cp = (cp & ~MASK_CORNERS_Y) | ((cp & MASK_YGR) >> SHF_YGR_YBO) | ((cp & MASK_YBO) << SHF_YBO_YGR) | ((cp & MASK_YGO) << SHF_YGO_YBR) | ((cp & MASK_YBR) >> SHF_YBR_YGO); }
		void cp_Y3() { cp = (cp & ~MASK_CORNERS_Y) | ((cp & MASK_YGR) >> SHF_YGR_YGO) | ((cp & MASK_YGO) << SHF_YGO_YBO) | ((cp & MASK_YBO) >> SHF_YBO_YBR) | ((cp & MASK_YBR) << SHF_YBR_YGR); }
		void cp_G1() { cp = (cp & ~MASK_CORNERS_G) | ((cp & MASK_WGR) << SHF_WGR_YGR) | ((cp & MASK_YGR) >> SHF_YGR_YGO) | ((cp & MASK_YGO) << SHF_YGO_WGO) | ((cp & MASK_WGO) >> SHF_WGO_WGR); }
		void cp_G2() { cp = (cp & ~MASK_CORNERS_G) | ((cp & MASK_WGR) << SHF_WGR_YGO) | ((cp & MASK_YGO) >> SHF_YGO_WGR) | ((cp & MASK_WGO) >> SHF_WGO_YGR) | ((cp & MASK_YGR) << SHF_YGR_WGO); }
		void cp_G3() { cp = (cp & ~MASK_CORNERS_G) | ((cp & MASK_WGR) << SHF_WGR_WGO) | ((cp & MASK_WGO) >> SHF_WGO_YGO) | ((cp & MASK_YGO) << SHF_YGO_YGR) | ((cp & MASK_YGR) >> SHF_YGR_WGR); }
		void cp_B1() { cp = (cp & ~MASK_CORNERS_B) | ((cp & MASK_WBR) >> SHF_WBR_WBO) | ((cp & MASK_WBO) << SHF_WBO_YBO) | ((cp & MASK_YBO) >> SHF_YBO_YBR) | ((cp & MASK_YBR) << SHF_YBR_WBR); }
		void cp_B2() { cp = (cp & ~MASK_CORNERS_B) | ((cp & MASK_WBR) >> SHF_WBR_YBO) | ((cp & MASK_YBO) << SHF_YBO_WBR) | ((cp & MASK_WBO) << SHF_WBO_YBR) | ((cp & MASK_YBR) >> SHF_YBR_WBO); }
		void cp_B3() { cp = (cp & ~MASK_CORNERS_B) | ((cp & MASK_WBR) >> SHF_WBR_YBR) | ((cp & MASK_YBR) << SHF_YBR_YBO) | ((cp & MASK_YBO) >> SHF_YBO_WBO) | ((cp & MASK_WBO) << SHF_WBO_WBR); }
		void cp_R1() { cp = (cp & ~MASK_CORNERS_R) | ((cp & MASK_WGR) << SHF_WGR_WBR) | ((cp & MASK_WBR) >> SHF_WBR_YBR) | ((cp & MASK_YBR) << SHF_YBR_YGR) | ((cp & MASK_YGR) >> SHF_YGR_WGR); }
		void cp_R2() { cp = (cp & ~MASK_CORNERS_R) | ((cp & MASK_WGR) << SHF_WGR_YBR) | ((cp & MASK_YBR) >> SHF_YBR_WGR) | ((cp & MASK_WBR) >> SHF_WBR_YGR) | ((cp & MASK_YGR) << SHF_YGR_WBR); }
		void cp_R3() { cp = (cp & ~MASK_CORNERS_R) | ((cp & MASK_WGR) << SHF_WGR_YGR) | ((cp & MASK_YGR) >> SHF_YGR_YBR) | ((cp & MASK_YBR) << SHF_YBR_WBR) | ((cp & MASK_WBR) >> SHF_WBR_WGR); }
		void cp_O1() { cp = (cp & ~MASK_CORNERS_O) | ((cp & MASK_WGO) >> SHF_WGO_YGO) | ((cp & MASK_YGO) << SHF_YGO_YBO) | ((cp & MASK_YBO) >> SHF_YBO_WBO) | ((cp & MASK_WBO) << SHF_WBO_WGO); }
		void cp_O2() { cp = (cp & ~MASK_CORNERS_O) | ((cp & MASK_WGO) >> SHF_WGO_YBO) | ((cp & MASK_YBO) << SHF_YBO_WGO) | ((cp & MASK_WBO) << SHF_WBO_YGO) | ((cp & MASK_YGO) >> SHF_YGO_WBO); }
		void cp_O3() { cp = (cp & ~MASK_CORNERS_O) | ((cp & MASK_WGO) >> SHF_WGO_WBO) | ((cp & MASK_WBO) << SHF_WBO_YBO) | ((cp & MASK_YBO) >> SHF_YBO_YGO) | ((cp & MASK_YGO) << SHF_YGO_WGO); }

		// Functions for corners directions
		static void cd_W1(u16&); static void cd_W2(u16&); static void cd_W3(u16&);
		static void cd_Y1(u16&); static void cd_Y2(u16&); static void cd_Y3(u16&);
		static void cd_G1(u16&); static void cd_G2(u16&); static void cd_G3(u16&);
		static void cd_B1(u16&); static void cd_B2(u16&); static void cd_B3(u16&);
		static void cd_R1(u16&); static void cd_R2(u16&); static void cd_R3(u16&);
		static void cd_O1(u16&); static void cd_O2(u16&); static void cd_O3(u16&);

		// Functions for edges positions
		void ep_W1() { ep = (ep & ~MASK_EDGES_W) | ((ep & MASK_WG) << SHF_WG_WO_LFT) | ((ep & MASK_WO) >> SHF_WO_WB_RGT) | ((ep & MASK_WB) << SHF_WB_WR_LFT) | ((ep & MASK_WR) >> SHF_WR_WG_RGT); }
		void ep_W2() { ep = (ep & ~MASK_EDGES_W) | ((ep & MASK_WG) << SHF_WG_WB_LFT) | ((ep & MASK_WB) >> SHF_WB_WG_RGT) | ((ep & MASK_WR) << SHF_WR_WO_LFT) | ((ep & MASK_WO) >> SHF_WO_WR_RGT); }
		void ep_W3() { ep = (ep & ~MASK_EDGES_W) | ((ep & MASK_WG) << SHF_WG_WR_LFT) | ((ep & MASK_WR) >> SHF_WR_WB_RGT) | ((ep & MASK_WB) << SHF_WB_WO_LFT) | ((ep & MASK_WO) >> SHF_WO_WG_RGT); }
		void ep_Y1() { ep = (ep & ~MASK_EDGES_Y) | ((ep & MASK_YG) << SHF_YG_YR_LFT) | ((ep & MASK_YR) >> SHF_YR_YB_RGT) | ((ep & MASK_YB) << SHF_YB_YO_LFT) | ((ep & MASK_YO) >> SHF_YO_YG_RGT); }
		void ep_Y2() { ep = (ep & ~MASK_EDGES_Y) | ((ep & MASK_YG) << SHF_YG_YB_LFT) | ((ep & MASK_YB) >> SHF_YB_YG_RGT) | ((ep & MASK_YR) << SHF_YR_YO_LFT) | ((ep & MASK_YO) >> SHF_YO_YR_RGT); }
		void ep_Y3() { ep = (ep & ~MASK_EDGES_Y) | ((ep & MASK_YG) << SHF_YG_YO_LFT) | ((ep & MASK_YO) >> SHF_YO_YB_RGT) | ((ep & MASK_YB) << SHF_YB_YR_LFT) | ((ep & MASK_YR) >> SHF_YR_YG_RGT); }
		void ep_G1() { ep = (ep & ~MASK_EDGES_G) | ((ep & MASK_WG) << SHF_WG_GR_LFT) | ((ep & MASK_GR) >> SHF_GR_YG_RGT) | ((ep & MASK_YG) << SHF_YG_GO_LFT) | ((ep & MASK_GO) >> SHF_GO_WG_RGT); }
		void ep_G2() { ep = (ep & ~MASK_EDGES_G) | ((ep & MASK_WG) << SHF_WG_YG_LFT) | ((ep & MASK_YG) >> SHF_YG_WG_RGT) | ((ep & MASK_GR) << SHF_GR_GO_LFT) | ((ep & MASK_GO) >> SHF_GO_GR_RGT); }
		void ep_G3() { ep = (ep & ~MASK_EDGES_G) | ((ep & MASK_WG) << SHF_WG_GO_LFT) | ((ep & MASK_GO) >> SHF_GO_YG_RGT) | ((ep & MASK_YG) << SHF_YG_GR_LFT) | ((ep & MASK_GR) >> SHF_GR_WG_RGT); }
		void ep_B1() { ep = (ep & ~MASK_EDGES_B) | ((ep & MASK_WB) << SHF_WB_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_YB_RGT) | ((ep & MASK_YB) << SHF_YB_BR_LFT) | ((ep & MASK_BR) >> SHF_BR_WB_RGT); }
		void ep_B2() { ep = (ep & ~MASK_EDGES_B) | ((ep & MASK_WB) << SHF_WB_YB_LFT) | ((ep & MASK_YB) >> SHF_YB_WB_RGT) | ((ep & MASK_BR) << SHF_BR_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_BR_RGT); }
		void ep_B3() { ep = (ep & ~MASK_EDGES_B) | ((ep & MASK_WB) << SHF_WB_BR_LFT) | ((ep & MASK_BR) >> SHF_BR_YB_RGT) | ((ep & MASK_YB) << SHF_YB_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_WB_RGT); }
		void ep_R1() { ep = (ep & ~MASK_EDGES_R) | ((ep & MASK_WR) << SHF_WR_BR_LFT) | ((ep & MASK_BR) >> SHF_BR_YR_RGT) | ((ep & MASK_YR) << SHF_YR_GR_LFT) | ((ep & MASK_GR) >> SHF_GR_WR_RGT); }
		void ep_R2() { ep = (ep & ~MASK_EDGES_R) | ((ep & MASK_WR) << SHF_WR_YR_LFT) | ((ep & MASK_YR) >> SHF_YR_WR_RGT) | ((ep & MASK_GR) << SHF_GR_BR_LFT) | ((ep & MASK_BR) >> SHF_BR_GR_RGT); }
		void ep_R3() { ep = (ep & ~MASK_EDGES_R) | ((ep & MASK_WR) << SHF_WR_GR_LFT) | ((ep & MASK_GR) >> SHF_GR_YR_RGT) | ((ep & MASK_YR) << SHF_YR_BR_LFT) | ((ep & MASK_BR) >> SHF_BR_WR_RGT); }
		void ep_O1() { ep = (ep & ~MASK_EDGES_O) | ((ep & MASK_WO) << SHF_WO_GO_LFT) | ((ep & MASK_GO) >> SHF_GO_YO_RGT) | ((ep & MASK_YO) << SHF_YO_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_WO_RGT); }
		void ep_O2() { ep = (ep & ~MASK_EDGES_O) | ((ep & MASK_WO) << SHF_WO_YO_LFT) | ((ep & MASK_YO) >> SHF_YO_WO_RGT) | ((ep & MASK_GO) << SHF_GO_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_GO_RGT); }
		void ep_O3() { ep = (ep & ~MASK_EDGES_O) | ((ep & MASK_WO) << SHF_WO_BO_LFT) | ((ep & MASK_BO) >> SHF_BO_YO_RGT) | ((ep & MASK_YO) << SHF_YO_GO_LFT) | ((ep & MASK_GO) >> SHF_GO_WO_RGT); }

		// Functions for edges directions
		static void ed_W1(u16&); static void ed_W2(u16&); static void ed_W3(u16&);
		static void ed_Y1(u16&); static void ed_Y2(u16&); static void ed_Y3(u16&);
        static void ed_G1(u16&); static void ed_G2(u16&); static void ed_G3(u16&);
		static void ed_B1(u16&); static void ed_B2(u16&); static void ed_B3(u16&);
        static void ed_R1(u16&); static void ed_R2(u16&); static void ed_R3(u16&);
		static void ed_O1(u16&); static void ed_O2(u16&); static void ed_O3(u16&);

		// Single layer movements
		void _W1() { cp_W1(); ep_W1(); cd = CD_W1[cd]; ed = ED_W1[ed]; }
		void _W2() { cp_W2(); ep_W2(); cd = CD_W2[cd]; ed = ED_W2[ed]; }
		void _W3() { cp_W3(); ep_W3(); cd = CD_W3[cd]; ed = ED_W3[ed]; }
		void _Y1() { cp_Y1(); ep_Y1(); cd = CD_Y1[cd]; ed = ED_Y1[ed]; }
		void _Y2() { cp_Y2(); ep_Y2(); cd = CD_Y2[cd]; ed = ED_Y2[ed]; }
		void _Y3() { cp_Y3(); ep_Y3(); cd = CD_Y3[cd]; ed = ED_Y3[ed]; }
		void _G1() { cp_G1(); ep_G1(); cd = CD_G1[cd]; ed = ED_G1[ed]; }
		void _G2() { cp_G2(); ep_G2(); cd = CD_G2[cd]; ed = ED_G2[ed]; }
		void _G3() { cp_G3(); ep_G3(); cd = CD_G3[cd]; ed = ED_G3[ed]; }
		void _B1() { cp_B1(); ep_B1(); cd = CD_B1[cd]; ed = ED_B1[ed]; }
		void _B2() { cp_B2(); ep_B2(); cd = CD_B2[cd]; ed = ED_B2[ed]; }
		void _B3() { cp_B3(); ep_B3(); cd = CD_B3[cd]; ed = ED_B3[ed]; }
		void _R1() { cp_R1(); ep_R1(); cd = CD_R1[cd]; ed = ED_R1[ed]; }
		void _R2() { cp_R2(); ep_R2(); cd = CD_R2[cd]; ed = ED_R2[ed]; }
		void _R3() { cp_R3(); ep_R3(); cd = CD_R3[cd]; ed = ED_R3[ed]; }
		void _O1() { cp_O1(); ep_O1(); cd = CD_O1[cd]; ed = ED_O1[ed]; }
		void _O2() { cp_O2(); ep_O2(); cd = CD_O2[cd]; ed = ED_O2[ed]; }
		void _O3() { cp_O3(); ep_O3(); cd = CD_O3[cd]; ed = ED_O3[ed]; }

		// Auxiliary functions to get orientations from directions
		u16 getEdgesOrientationAux1() const; // Get edges orientations for spins WRB, WOG, YRG, YOB, GRW, GOY, BRY & BOW
		u16 getEdgesOrientationAux2() const; // Get edges orientations for spins GWO, GYR, BWR, BYO, RWG, RYB, OWB & OYG
		u16 getCornersOrientationAux1() const; // Get corners orientations for spins WRB, WOG, YRG & YOB
		u16 getCornersOrientationAux2() const; // Get corners orientations for spins GWO, GYR, BWR & BYO
		u16 getCornersOrientationAux3() const; // Get corners orientations for spins GRW, GOY, BRY & BOW
		u16 getCornersOrientationAux4() const; // Get corners orientations for spins RWG, RYB, OWB & OYG
		u16 getCornersOrientationAux5() const; // Get corners orientations for spins RGY, RBW, OGW & OBY

		// Mask generation functions
		static u32 genMaskCP(const std::vector<corner_slots>&);
		static u16 genMaskCD(const std::vector<corner_slots>&);
		static u64 genMaskEP(const std::vector<edge_slots>&);
		static u16 genMaskED(const std::vector<edge_slots>&);

		// Generate masks for groups of pieces
		static typeMasksGroups genMasksForGroups();
		static void addMasksGroup(typeMasksGroups&, const groups, const u8, const u16);

		// Get directions
		u16 getDirection(const corner_slots s) const { return (cd >> (static_cast<uint>(s) << 1)) & MASK16_2BITS; }
		u16 getDirection(const edge_slots s) const { return (ed >> static_cast<uint>(s)) & MASK16_1BIT; }

		// Returns true if a corner slot contains an unrelated corner
		bool isUnrelated(const corner_slots s) const { 
			return (static_cast<u8>(s) ^ static_cast<u8>(getCorner(s))) & 0x04u;
		}

	};

}