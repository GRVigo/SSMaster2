/*  This file is part of "CubeR"

	Copyright (C) 2024 German Ramos Rodriguez

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as publish_ed by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distribut_ed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the impli_ed warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have receiv_ed a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.

	German Ramos Rodriguez
	Vigo, Spain
	<mailto:grvigo@hotmail.com>
*/

#include "cube.h"

namespace cubeR {

    // Pre-calculated arrays to speed up edge directions
    const cube::typeED cube::ED_W1 = cube::genEDW1();
    const cube::typeED cube::ED_W2 = cube::genEDW2();
    const cube::typeED cube::ED_W3 = cube::genEDW3();
    const cube::typeED cube::ED_Y1 = cube::genEDY1();
    const cube::typeED cube::ED_Y2 = cube::genEDY2();
    const cube::typeED cube::ED_Y3 = cube::genEDY3();
    const cube::typeED cube::ED_G1 = cube::genEDG1();
    const cube::typeED cube::ED_G2 = cube::genEDG2();
    const cube::typeED cube::ED_G3 = cube::genEDG3();
    const cube::typeED cube::ED_B1 = cube::genEDB1();
    const cube::typeED cube::ED_B2 = cube::genEDB2();
    const cube::typeED cube::ED_B3 = cube::genEDB3();
    const cube::typeED cube::ED_R1 = cube::genEDR1();
    const cube::typeED cube::ED_R2 = cube::genEDR2();
    const cube::typeED cube::ED_R3 = cube::genEDR3();
    const cube::typeED cube::ED_O1 = cube::genEDO1();
    const cube::typeED cube::ED_O2 = cube::genEDO2();
    const cube::typeED cube::ED_O3 = cube::genEDO3();

	// Pre-calculated arrays to speed up corner directions
    const cube::typeCD cube::CD_W1 = cube::genCDW1();
    const cube::typeCD cube::CD_W2 = cube::genCDW2();
    const cube::typeCD cube::CD_W3 = cube::genCDW3();
    const cube::typeCD cube::CD_Y1 = cube::genCDY1();
    const cube::typeCD cube::CD_Y2 = cube::genCDY2();
    const cube::typeCD cube::CD_Y3 = cube::genCDY3();
    const cube::typeCD cube::CD_G1 = cube::genCDG1();
    const cube::typeCD cube::CD_G2 = cube::genCDG2();
    const cube::typeCD cube::CD_G3 = cube::genCDG3();
    const cube::typeCD cube::CD_B1 = cube::genCDB1();
    const cube::typeCD cube::CD_B2 = cube::genCDB2();
    const cube::typeCD cube::CD_B3 = cube::genCDB3();
    const cube::typeCD cube::CD_R1 = cube::genCDR1();
    const cube::typeCD cube::CD_R2 = cube::genCDR2();
    const cube::typeCD cube::CD_R3 = cube::genCDR3();
    const cube::typeCD cube::CD_O1 = cube::genCDO1();
    const cube::typeCD cube::CD_O2 = cube::genCDO2();
    const cube::typeCD cube::CD_O3 = cube::genCDO3();
	
	// Masks for groups of pieces
	const std::array<cube::typeMasks[24], cube::N_GROUPS> cube::masksGroups = cube::genMasksForGroups();

	// Array with all spins (sorted)
	const std::array<cube::spins, 24u> cube::spinsAll = {
		spins::WGR, spins::WBO, spins::YGO, spins::YBR,
		spins::RGY, spins::RBW, spins::OGW, spins::OBY,
		spins::WRB, spins::WOG, spins::YRG, spins::YOB,
		spins::GRW, spins::GOY, spins::BRY, spins::BOW,
		spins::GWO, spins::GYR, spins::BWR, spins::BYO,
		spins::RWG, spins::RYB, spins::OWB, spins::OYG
	};

	// Array with all spin texts
	const std::array<char[4], 24u> cube::textSpins = {
		"WGR", "WBO", "YGO", "YBR", "RGY", "RBW", "OGW", "OBY",
		"WRB", "WOG", "YRG", "YOB", "GRW", "GOY", "BRY", "BOW",
		"GWO", "GYR", "BWR", "BYO", "RWG", "RYB", "OWB", "OYG"
	};

	// Array with all centers (sorted)
	const std::array<cube::centers, 6u> cube::centersAll = {
		centers::W, centers::Y, centers::G, centers::B, centers::R, centers::O
	};

	// Array with all center slots (sorted)
	const std::array<cube::center_slots, 6u> cube::centerSlotsAll = {
		center_slots::W, center_slots::Y, center_slots::G, center_slots::B, center_slots::R, center_slots::O
	};

	// Array with all centers / center slots texts
	const std::array<char[2], 6u> cube::textCenters = {
		"W", "Y", "G", "B", "R", "O"
	};

	// Array with all centers racks (sorted)
	const std::array<cube::center_racks, 6u> cube::centerRacksAll = {
		center_racks::U, center_racks::D, center_racks::F, center_racks::B, center_racks::R, center_racks::L
	};

	// Array with all center racks texts
	const std::array<char[2], 6u> cube::textCenterRacks = {
		"U", "D", "F", "B", "R", "L"
	};

	// Array with all edges (sorted)
	const std::array<cube::edges, 12u> cube::edgesAll = {
		edges::WG, edges::WB, edges::WR, edges::WO, 
		edges::YG, edges::YB, edges::YR, edges::YO, 
		edges::GR, edges::GO, edges::BR, edges::BO
	};
	
	// Array with all edges slots (sorted)
	const std::array<cube::edge_slots, 12u> cube::edgeSlotsAll = {
		edge_slots::WG, edge_slots::WB, edge_slots::WR, edge_slots::WO, 
		edge_slots::YG, edge_slots::YB, edge_slots::YR, edge_slots::YO, 
		edge_slots::GR, edge_slots::GO, edge_slots::BR, edge_slots::BO
	};
	
	// Array with all edges / edge slots texts
	const std::array<char[3], 12u> cube::textEdges = {
		"WG", "WB", "WR", "WO", "YG", "YB", "YR", "YO", "GR", "GO", "BR", "BO"
	};
	
	// Array with all edges racks (sorted)
	const std::array<cube::edge_racks, 12u> cube::edgeRacksAll = {
		edge_racks::UF, edge_racks::UB, edge_racks::UR, edge_racks::UL, 
		edge_racks::DF, edge_racks::DB, edge_racks::DR, edge_racks::DL, 
		edge_racks::FR, edge_racks::FL, edge_racks::BR, edge_racks::BL
	};
	
	// Array with all edge racks texts
	const std::array<char[3], 12u> cube::textEdgeRacks = {
		"UF", "UB", "UR", "UL", "DF", "DB", "DR", "DL", "FR", "FL", "BR", "BL"
	};
	
	// Array with all corners (sorted)
	const std::array<cube::corners, 8u> cube::cornersAll = {
		corners::WGR, corners::WBO, corners::YGO, corners::YBR,
		corners::YBO, corners::YGR, corners::WBR, corners::WGO
	};
	
	// Array with all corner slots (sorted)
	const std::array<cube::corner_slots, 8u> cube::cornerSlotsAll = {
		corner_slots::WGR, corner_slots::WBO, corner_slots::YGO, corner_slots::YBR,
		corner_slots::YBO, corner_slots::YGR, corner_slots::WBR, corner_slots::WGO
	};
	
	// Array with all corners / corner slots texts
	const std::array<char[4], 8u> cube::textCorners = {
		"WGR", "WBO", "YGO", "YBR", "YBO", "YGR", "WBR", "WGO"
	};
	
	// Array with all corner racks (sorted)
	const std::array<cube::corner_racks, 8u> cube::cornerRacksAll = {
		corner_racks::UFR, corner_racks::UBL, corner_racks::DFL, corner_racks::DBR,
		corner_racks::DBL, corner_racks::DFR, corner_racks::UBR, corner_racks::UFL
	};
	
	// Array with all corner racks texts
	const std::array<char[4], 8u> cube::textCornerRacks = {
		"UFR", "UBL", "DFL", "DBR", "DBL", "DFR", "UBR", "UFL"
	};

	// Array to follow spin when a cube has a y rotation
	const std::array<cube::spins, 24u> cube::spins_y = {
		spins::WRB, spins::WOG, spins::YOB, spins::YRG,
		spins::RYB, spins::RWG, spins::OWB, spins::OYG,
		spins::WBO, spins::WGR, spins::YGO, spins::YBR,
		spins::GWO, spins::GYR, spins::BYO, spins::BWR,
		spins::GOY, spins::GRW, spins::BRY, spins::BOW,
		spins::RGY, spins::RBW, spins::OBY, spins::OGW
	};

	// Array to follow spin when a cube has a y' rotation
	const std::array<cube::spins, 24u> cube::spins_yp = {
		spins::WOG, spins::WRB, spins::YRG, spins::YOB,
		spins::RWG, spins::RYB, spins::OYG, spins::OWB,
		spins::WGR, spins::WBO, spins::YBR, spins::YGO,
		spins::GYR, spins::GWO, spins::BWR, spins::BYO,
		spins::GRW, spins::GOY, spins::BOW, spins::BRY,
		spins::RBW, spins::RGY, spins::OGW, spins::OBY
	};

	// Array to follow spin when a cube has a y2 rotation
	const std::array<cube::spins, 24u> cube::spins_y2 = {
		spins::WBO, spins::WGR, spins::YBR, spins::YGO,
		spins::RBW, spins::RGY, spins::OBY, spins::OGW,
		spins::WOG, spins::WRB, spins::YOB, spins::YRG,
		spins::GOY, spins::GRW, spins::BOW, spins::BRY,
		spins::GYR, spins::GWO, spins::BYO, spins::BWR,
		spins::RYB, spins::RWG, spins::OYG, spins::OWB,
	};

	// Array to follow spin when a cube has a z rotation
	const std::array<cube::spins, 24u> cube::spins_z = {
		spins::OGW, spins::RBW, spins::RGY, spins::OBY,
		spins::WGR, spins::YBR, spins::YGO, spins::WBO,
		spins::GRW, spins::BOW, spins::BRY, spins::GOY,
		spins::YRG, spins::WOG, spins::WRB, spins::YOB,
		spins::RWG, spins::OYG, spins::OWB, spins::RYB,
		spins::BWR, spins::GYR, spins::GWO, spins::BYO
	};

	// Array to follow spin when a cube has a z' rotation
	const std::array<cube::spins, 24u> cube::spins_zp = {
		spins::RGY, spins::OBY, spins::OGW, spins::RBW,
		spins::YGO, spins::WBO, spins::WGR, spins::YBR,
		spins::BRY, spins::GOY, spins::GRW, spins::BOW,
		spins::WRB, spins::YOB, spins::YRG, spins::WOG,
		spins::OWB, spins::RYB, spins::RWG, spins::OYG,
		spins::GWO, spins::BYO, spins::BWR, spins::GYR
	};

	// Array to follow spin when a cube has a z2 rotation
	const std::array<cube::spins, 24u> cube::spins_z2 = {
		spins::YGO, spins::YBR, spins::WGR, spins::WBO,
		spins::OGW, spins::OBY, spins::RGY, spins::RBW,
		spins::YRG, spins::YOB, spins::WRB, spins::WOG,
		spins::BRY, spins::BOW, spins::GRW, spins::GOY,
		spins::BWR, spins::BYO, spins::GWO, spins::GYR,
		spins::OWB, spins::OYG, spins::RWG, spins::RYB
	};

    // Array to follow spin when a cube has a x rotation
	const std::array<cube::spins, 24u> cube::spins_x = {
		spins::GYR ,spins::BYO, spins::GWO, spins::BWR,
		spins::GOY, spins::BOW, spins::GRW, spins::BRY,
		spins::RYB, spins::OYG, spins::RWG, spins::OWB,
		spins::RBW, spins::OBY, spins::RGY, spins::OGW,
		spins::WBO, spins::YBR, spins::WGR, spins::YGO,
		spins::WOG, spins::YOB, spins::WRB, spins::YRG
	};

	// Array to follow spin when a cube has a x' rotation
	const std::array<cube::spins, 24u> cube::spins_xp = {
		spins::BWR, spins::GWO, spins::BYO, spins::GYR,
		spins::BRY, spins::GRW, spins::BOW, spins::GOY,
		spins::OWB, spins::RWG, spins::OYG, spins::RYB,
		spins::OGW, spins::RGY, spins::OBY, spins::RBW,
		spins::YGO, spins::WGR, spins::YBR, spins::WBO,
		spins::YRG, spins::WRB, spins::YOB, spins::WOG
	};

	// Array to follow spin when a cube has a x2 rotation
	const std::array<cube::spins, 24u> cube::spins_x2 = {
		spins::YBR, spins::YGO, spins::WBO, spins::WGR,
		spins::OBY, spins::OGW, spins::RBW, spins::RGY,
		spins::YOB, spins::YRG, spins::WOG, spins::WRB,
		spins::BOW, spins::BRY, spins::GOY, spins::GRW,
		spins::BYO, spins::BWR, spins::GYR, spins::GWO,
		spins::OYG, spins::OWB, spins::RYB, spins::RWG
	};

	// Center slots from spins and racks
	const cube::center_slots cube::centerSlotsRacks[24][6] = {
		//		U				D				F					B				R				L
		{ center_slots::W, center_slots::Y, center_slots::G, center_slots::B, center_slots::R, center_slots::O }, // WGR
		{ center_slots::W, center_slots::Y, center_slots::B, center_slots::G, center_slots::O, center_slots::R }, // WBO
		{ center_slots::Y, center_slots::W, center_slots::G, center_slots::B, center_slots::O, center_slots::R }, // YGO
		{ center_slots::Y, center_slots::W, center_slots::B, center_slots::G, center_slots::R, center_slots::O }, // YBR
		{ center_slots::R, center_slots::O, center_slots::G, center_slots::B, center_slots::Y, center_slots::W }, // RGY
		{ center_slots::R, center_slots::O, center_slots::B, center_slots::G, center_slots::W, center_slots::Y }, // RBW
		{ center_slots::O, center_slots::R, center_slots::G, center_slots::B, center_slots::W, center_slots::Y }, // OGW
		{ center_slots::O, center_slots::R, center_slots::B, center_slots::G, center_slots::Y, center_slots::W }, // OBY
		{ center_slots::W, center_slots::Y, center_slots::R, center_slots::O, center_slots::B, center_slots::G }, // WRB
		{ center_slots::W, center_slots::Y, center_slots::O, center_slots::R, center_slots::G, center_slots::B }, // WOG
		{ center_slots::Y, center_slots::W, center_slots::R, center_slots::O, center_slots::G, center_slots::B }, // YRG
		{ center_slots::Y, center_slots::W, center_slots::O, center_slots::R, center_slots::B, center_slots::G }, // YOB
		{ center_slots::G, center_slots::B, center_slots::R, center_slots::O, center_slots::W, center_slots::Y }, // GRW
		{ center_slots::G, center_slots::B, center_slots::O, center_slots::R, center_slots::Y, center_slots::W }, // GOY
		{ center_slots::B, center_slots::G, center_slots::R, center_slots::O, center_slots::Y, center_slots::W }, // BRY
		{ center_slots::B, center_slots::G, center_slots::O, center_slots::R, center_slots::W, center_slots::Y }, // BOW
		{ center_slots::G, center_slots::B, center_slots::W, center_slots::Y, center_slots::O, center_slots::R }, // GWO
		{ center_slots::G, center_slots::B, center_slots::Y, center_slots::W, center_slots::R, center_slots::O }, // GYR
		{ center_slots::B, center_slots::G, center_slots::W, center_slots::Y, center_slots::R, center_slots::O }, // BWR
		{ center_slots::B, center_slots::G, center_slots::Y, center_slots::W, center_slots::O, center_slots::R }, // BYO
		{ center_slots::R, center_slots::O, center_slots::W, center_slots::Y, center_slots::G, center_slots::B }, // RWG
		{ center_slots::R, center_slots::O, center_slots::Y, center_slots::W, center_slots::B, center_slots::G }, // RYB
		{ center_slots::O, center_slots::R, center_slots::W, center_slots::Y, center_slots::B, center_slots::G }, // OWB
		{ center_slots::O, center_slots::R, center_slots::Y, center_slots::W, center_slots::G, center_slots::B }  // OYG
	};

	// Edge slots from spins and racks
	const cube::edge_slots cube::edgeSlotsRacks[24][12] = {
		//		UF				UB				UR				UL				DF				DB				DR				DL				FR				FL				BR				BL
		{ edge_slots::WG, edge_slots::WB, edge_slots::WR, edge_slots::WO, edge_slots::YG, edge_slots::YB, edge_slots::YR, edge_slots::YO, edge_slots::GR, edge_slots::GO, edge_slots::BR, edge_slots::BO }, // WGR
		{ edge_slots::WB, edge_slots::WG, edge_slots::WO, edge_slots::WR, edge_slots::YB, edge_slots::YG, edge_slots::YO, edge_slots::YR, edge_slots::BO, edge_slots::BR, edge_slots::GO, edge_slots::GR }, // WBO
		{ edge_slots::YG, edge_slots::YB, edge_slots::YO, edge_slots::YR, edge_slots::WG, edge_slots::WB, edge_slots::WO, edge_slots::WR, edge_slots::GO, edge_slots::GR, edge_slots::BO, edge_slots::BR }, // YGO
		{ edge_slots::YB, edge_slots::YG, edge_slots::YR, edge_slots::YO, edge_slots::WB, edge_slots::WG, edge_slots::WR, edge_slots::WO, edge_slots::BR, edge_slots::BO, edge_slots::GR, edge_slots::GO }, // YBR
		{ edge_slots::GR, edge_slots::BR, edge_slots::YR, edge_slots::WR, edge_slots::GO, edge_slots::BO, edge_slots::YO, edge_slots::WO, edge_slots::YG, edge_slots::WG, edge_slots::YB, edge_slots::WB }, // RGY
		{ edge_slots::BR, edge_slots::GR, edge_slots::WR, edge_slots::YR, edge_slots::BO, edge_slots::GO, edge_slots::WO, edge_slots::YO, edge_slots::WB, edge_slots::YB, edge_slots::WG, edge_slots::YG }, // RBW
		{ edge_slots::GO, edge_slots::BO, edge_slots::WO, edge_slots::YO, edge_slots::GR, edge_slots::BR, edge_slots::WR, edge_slots::YR, edge_slots::WG, edge_slots::YG, edge_slots::WB, edge_slots::YB }, // OGW
		{ edge_slots::BO, edge_slots::GO, edge_slots::YO, edge_slots::WO, edge_slots::BR, edge_slots::GR, edge_slots::YR, edge_slots::WR, edge_slots::YB, edge_slots::WB, edge_slots::YG, edge_slots::WG }, // OBY
		{ edge_slots::WR, edge_slots::WO, edge_slots::WB, edge_slots::WG, edge_slots::YR, edge_slots::YO, edge_slots::YB, edge_slots::YG, edge_slots::BR, edge_slots::GR, edge_slots::BO, edge_slots::GO }, // WRB
		{ edge_slots::WO, edge_slots::WR, edge_slots::WG, edge_slots::WB, edge_slots::YO, edge_slots::YR, edge_slots::YG, edge_slots::YB, edge_slots::GO, edge_slots::BO, edge_slots::GR, edge_slots::BR }, // WOG
		{ edge_slots::YR, edge_slots::YO, edge_slots::YG, edge_slots::YB, edge_slots::WR, edge_slots::WO, edge_slots::WG, edge_slots::WB, edge_slots::GR, edge_slots::BR, edge_slots::GO, edge_slots::BO }, // YRG
		{ edge_slots::YO, edge_slots::YR, edge_slots::YB, edge_slots::YG, edge_slots::WO, edge_slots::WR, edge_slots::WB, edge_slots::WG, edge_slots::BO, edge_slots::GO, edge_slots::BR, edge_slots::GR }, // YOB
		{ edge_slots::GR, edge_slots::GO, edge_slots::WG, edge_slots::YG, edge_slots::BR, edge_slots::BO, edge_slots::WB, edge_slots::YB, edge_slots::WR, edge_slots::YR, edge_slots::WO, edge_slots::YO }, // GRW
		{ edge_slots::GO, edge_slots::GR, edge_slots::YG, edge_slots::WG, edge_slots::BO, edge_slots::BR, edge_slots::YB, edge_slots::WB, edge_slots::YO, edge_slots::WO, edge_slots::YR, edge_slots::WR }, // GOY
		{ edge_slots::BR, edge_slots::BO, edge_slots::YB, edge_slots::WB, edge_slots::GR, edge_slots::GO, edge_slots::YG, edge_slots::WG, edge_slots::YR, edge_slots::WR, edge_slots::YO, edge_slots::WO }, // BRY
		{ edge_slots::BO, edge_slots::BR, edge_slots::WB, edge_slots::YB, edge_slots::GO, edge_slots::GR, edge_slots::WG, edge_slots::YG, edge_slots::WO, edge_slots::YO, edge_slots::WR, edge_slots::YR }, // BOW
		{ edge_slots::WG, edge_slots::YG, edge_slots::GO, edge_slots::GR, edge_slots::WB, edge_slots::YB, edge_slots::BO, edge_slots::BR, edge_slots::WO, edge_slots::WR, edge_slots::YO, edge_slots::YR }, // GWO
		{ edge_slots::YG, edge_slots::WG, edge_slots::GR, edge_slots::GO, edge_slots::YB, edge_slots::WB, edge_slots::BR, edge_slots::BO, edge_slots::YR, edge_slots::YO, edge_slots::WR, edge_slots::WO }, // GYR
		{ edge_slots::WB, edge_slots::YB, edge_slots::BR, edge_slots::BO, edge_slots::WG, edge_slots::YG, edge_slots::GR, edge_slots::GO, edge_slots::WR, edge_slots::WO, edge_slots::YR, edge_slots::YO }, // BWR
		{ edge_slots::YB, edge_slots::WB, edge_slots::BO, edge_slots::BR, edge_slots::YG, edge_slots::WG, edge_slots::GO, edge_slots::GR, edge_slots::YO, edge_slots::YR, edge_slots::WO, edge_slots::WR }, // BYO
		{ edge_slots::WR, edge_slots::YR, edge_slots::GR, edge_slots::BR, edge_slots::WO, edge_slots::YO, edge_slots::GO, edge_slots::BO, edge_slots::WG, edge_slots::WB, edge_slots::YG, edge_slots::YB }, // RWG
		{ edge_slots::YR, edge_slots::WR, edge_slots::BR, edge_slots::GR, edge_slots::YO, edge_slots::WO, edge_slots::BO, edge_slots::GO, edge_slots::YB, edge_slots::YG, edge_slots::WB, edge_slots::WG }, // RYB
		{ edge_slots::WO, edge_slots::YO, edge_slots::BO, edge_slots::GO, edge_slots::WR, edge_slots::YR, edge_slots::BR, edge_slots::GR, edge_slots::WB, edge_slots::WG, edge_slots::YB, edge_slots::YG }, // OWB
		{ edge_slots::YO, edge_slots::WO, edge_slots::GO, edge_slots::BO, edge_slots::YR, edge_slots::WR, edge_slots::GR, edge_slots::BR, edge_slots::YG, edge_slots::YB, edge_slots::WG, edge_slots::WB }  // OYG
	};	
		
	// Corners slots from spins and racks
	const cube::corner_slots cube::cornerSlotsRacks[24][8] = {
		//		UFR					UBL					DFL				DBR					DBL					DFR				UBR					UFL
		{ corner_slots::WGR, corner_slots::WBO, corner_slots::YGO, corner_slots::YBR, corner_slots::YBO, corner_slots::YGR, corner_slots::WBR, corner_slots::WGO }, // WGR
		{ corner_slots::WBO, corner_slots::WGR, corner_slots::YBR, corner_slots::YGO, corner_slots::YGR, corner_slots::YBO, corner_slots::WGO, corner_slots::WBR }, // WBO
		{ corner_slots::YGO, corner_slots::YBR, corner_slots::WGR, corner_slots::WBO, corner_slots::WBR, corner_slots::WGO, corner_slots::YBO, corner_slots::YGR }, // YGO
		{ corner_slots::YBR, corner_slots::YGO, corner_slots::WBO, corner_slots::WGR, corner_slots::WGO, corner_slots::WBR, corner_slots::YGR, corner_slots::YBO }, // YBR
		{ corner_slots::YGR, corner_slots::WBR, corner_slots::WGO, corner_slots::YBO, corner_slots::WBO, corner_slots::YGO, corner_slots::YBR, corner_slots::WGR }, // RGY
		{ corner_slots::WBR, corner_slots::YGR, corner_slots::YBO, corner_slots::WGO, corner_slots::YGO, corner_slots::WBO, corner_slots::WGR, corner_slots::YBR }, // RBW
		{ corner_slots::WGO, corner_slots::YBO, corner_slots::YGR, corner_slots::WBR, corner_slots::YBR, corner_slots::WGR, corner_slots::WBO, corner_slots::YGO }, // OGW
		{ corner_slots::YBO, corner_slots::WGO, corner_slots::WBR, corner_slots::YGR, corner_slots::WGR, corner_slots::YBR, corner_slots::YGO, corner_slots::WBO }, // OBY
		{ corner_slots::WBR, corner_slots::WGO, corner_slots::YGR, corner_slots::YBO, corner_slots::YGO, corner_slots::YBR, corner_slots::WBO, corner_slots::WGR }, // WRB
		{ corner_slots::WGO, corner_slots::WBR, corner_slots::YBO, corner_slots::YGR, corner_slots::YBR, corner_slots::YGO, corner_slots::WGR, corner_slots::WBO }, // WOG
		{ corner_slots::YGR, corner_slots::YBO, corner_slots::WBR, corner_slots::WGO, corner_slots::WBO, corner_slots::WGR, corner_slots::YGO, corner_slots::YBR }, // YRG
		{ corner_slots::YBO, corner_slots::YGR, corner_slots::WGO, corner_slots::WBR, corner_slots::WGR, corner_slots::WBO, corner_slots::YBR, corner_slots::YGO }, // YOB
		{ corner_slots::WGR, corner_slots::YGO, corner_slots::YBR, corner_slots::WBO, corner_slots::YBO, corner_slots::WBR, corner_slots::WGO, corner_slots::YGR }, // GRW
		{ corner_slots::YGO, corner_slots::WGR, corner_slots::WBO, corner_slots::YBR, corner_slots::WBR, corner_slots::YBO, corner_slots::YGR, corner_slots::WGO }, // GOY
		{ corner_slots::YBR, corner_slots::WBO, corner_slots::WGR, corner_slots::YGO, corner_slots::WGO, corner_slots::YGR, corner_slots::YBO, corner_slots::WBR }, // BRY
		{ corner_slots::WBO, corner_slots::YBR, corner_slots::YGO, corner_slots::WGR, corner_slots::YGR, corner_slots::WGO, corner_slots::WBR, corner_slots::YBO }, // BOW
		{ corner_slots::WGO, corner_slots::YGR, corner_slots::WBR, corner_slots::YBO, corner_slots::YBR, corner_slots::WBO, corner_slots::YGO, corner_slots::WGR }, // GWO
		{ corner_slots::YGR, corner_slots::WGO, corner_slots::YBO, corner_slots::WBR, corner_slots::WBO, corner_slots::YBR, corner_slots::WGR, corner_slots::YGO }, // GYR
		{ corner_slots::WBR, corner_slots::YBO, corner_slots::WGO, corner_slots::YGR, corner_slots::YGO, corner_slots::WGR, corner_slots::YBR, corner_slots::WBO }, // BWR
		{ corner_slots::YBO, corner_slots::WBR, corner_slots::YGR, corner_slots::WGO, corner_slots::WGR, corner_slots::YGO, corner_slots::WBO, corner_slots::YBR }, // BYO
		{ corner_slots::WGR, corner_slots::YBR, corner_slots::WBO, corner_slots::YGO, corner_slots::YBO, corner_slots::WGO, corner_slots::YGR, corner_slots::WBR }, // RWG
		{ corner_slots::YBR, corner_slots::WGR, corner_slots::YGO, corner_slots::WBO, corner_slots::WGO, corner_slots::YBO, corner_slots::WBR, corner_slots::YGR }, // RYB
		{ corner_slots::WBO, corner_slots::YGO, corner_slots::WGR, corner_slots::YBR, corner_slots::YGR, corner_slots::WBR, corner_slots::YBO, corner_slots::WGO }, // OWB
		{ corner_slots::YGO, corner_slots::WBO, corner_slots::YBR, corner_slots::WGR, corner_slots::WBR, corner_slots::YGR, corner_slots::WGO, corner_slots::YBO }  // OYG
	};

		// Center racks from spins and slots
	const cube::center_racks cube::centerRacksSlots[24][6] = {
		//		W				Y				G					B				R				O
		{ center_racks::U, center_racks::D, center_racks::F, center_racks::B, center_racks::R, center_racks::L }, // WGR
		{ center_racks::U, center_racks::D, center_racks::B, center_racks::F, center_racks::L, center_racks::R }, // WBO
		{ center_racks::D, center_racks::U, center_racks::F, center_racks::B, center_racks::L, center_racks::R }, // YGO
		{ center_racks::D, center_racks::U, center_racks::B, center_racks::F, center_racks::R, center_racks::L }, // YBR
		{ center_racks::L, center_racks::R, center_racks::F, center_racks::B, center_racks::U, center_racks::D }, // RGY
		{ center_racks::R, center_racks::L, center_racks::B, center_racks::F, center_racks::U, center_racks::D }, // RBW
		{ center_racks::R, center_racks::L, center_racks::F, center_racks::B, center_racks::D, center_racks::U }, // OGW
		{ center_racks::L, center_racks::R, center_racks::B, center_racks::F, center_racks::D, center_racks::U }, // OBY
		{ center_racks::U, center_racks::D, center_racks::L, center_racks::R, center_racks::F, center_racks::B }, // WRB
		{ center_racks::U, center_racks::D, center_racks::R, center_racks::L, center_racks::B, center_racks::F }, // WOG
		{ center_racks::D, center_racks::U, center_racks::R, center_racks::L, center_racks::F, center_racks::B }, // YRG
		{ center_racks::D, center_racks::U, center_racks::L, center_racks::R, center_racks::B, center_racks::F }, // YOB
		{ center_racks::R, center_racks::L, center_racks::U, center_racks::D, center_racks::F, center_racks::B }, // GRW
		{ center_racks::L, center_racks::R, center_racks::U, center_racks::D, center_racks::B, center_racks::F }, // GOY
		{ center_racks::L, center_racks::R, center_racks::D, center_racks::U, center_racks::F, center_racks::B }, // BRY
		{ center_racks::R, center_racks::L, center_racks::D, center_racks::U, center_racks::B, center_racks::F }, // BOW
		{ center_racks::F, center_racks::B, center_racks::U, center_racks::D, center_racks::L, center_racks::R }, // GWO
		{ center_racks::B, center_racks::F, center_racks::U, center_racks::D, center_racks::R, center_racks::L }, // GYR
		{ center_racks::F, center_racks::B, center_racks::D, center_racks::U, center_racks::R, center_racks::L }, // BWR
		{ center_racks::B, center_racks::F, center_racks::D, center_racks::U, center_racks::L, center_racks::R }, // BYO
		{ center_racks::F, center_racks::B, center_racks::R, center_racks::L, center_racks::U, center_racks::D }, // RWG
		{ center_racks::B, center_racks::F, center_racks::L, center_racks::R, center_racks::U, center_racks::D }, // RYB
		{ center_racks::F, center_racks::B, center_racks::L, center_racks::R, center_racks::D, center_racks::U }, // OWB
		{ center_racks::B, center_racks::F, center_racks::R, center_racks::L, center_racks::D, center_racks::U }  // OYG
	};

	// Edge racks from spins and slots
	const cube::edge_racks cube::edgeRacksSlots[24][12] = {
		//	WG				WB				WR				WO				YG				YB				YR				YO				GR				GO				BR				BO
		{ edge_racks::UF, edge_racks::UB, edge_racks::UR, edge_racks::UL, edge_racks::DF, edge_racks::DB, edge_racks::DR, edge_racks::DL, edge_racks::FR, edge_racks::FL, edge_racks::BR, edge_racks::BL }, // WGR 
		{ edge_racks::UB, edge_racks::UF, edge_racks::UL, edge_racks::UR, edge_racks::DB, edge_racks::DF, edge_racks::DL, edge_racks::DR, edge_racks::BL, edge_racks::BR, edge_racks::FL, edge_racks::FR }, // WBO 
		{ edge_racks::DF, edge_racks::DB, edge_racks::DL, edge_racks::DR, edge_racks::UF, edge_racks::UB, edge_racks::UL, edge_racks::UR, edge_racks::FL, edge_racks::FR, edge_racks::BL, edge_racks::BR }, // YGO 
		{ edge_racks::DB, edge_racks::DF, edge_racks::DR, edge_racks::DL, edge_racks::UB, edge_racks::UF, edge_racks::UR, edge_racks::UL, edge_racks::BR, edge_racks::BL, edge_racks::FR, edge_racks::FL }, // YBR 
		{ edge_racks::FL, edge_racks::BL, edge_racks::UL, edge_racks::DL, edge_racks::FR, edge_racks::BR, edge_racks::UR, edge_racks::DR, edge_racks::UF, edge_racks::DF, edge_racks::UB, edge_racks::DB }, // RGY 
		{ edge_racks::BR, edge_racks::FR, edge_racks::UR, edge_racks::DR, edge_racks::BL, edge_racks::FL, edge_racks::UL, edge_racks::DL, edge_racks::UB, edge_racks::DB, edge_racks::UF, edge_racks::DF }, // RBW 
		{ edge_racks::FR, edge_racks::BR, edge_racks::DR, edge_racks::UR, edge_racks::FL, edge_racks::BL, edge_racks::DL, edge_racks::UL, edge_racks::DF, edge_racks::UF, edge_racks::DB, edge_racks::UB }, // OGW 
		{ edge_racks::BL, edge_racks::FL, edge_racks::DL, edge_racks::UL, edge_racks::BR, edge_racks::FR, edge_racks::DR, edge_racks::UR, edge_racks::DB, edge_racks::UB, edge_racks::DF, edge_racks::UF }, // OBY 
		{ edge_racks::UL, edge_racks::UR, edge_racks::UF, edge_racks::UB, edge_racks::DL, edge_racks::DR, edge_racks::DF, edge_racks::DB, edge_racks::FL, edge_racks::BL, edge_racks::FR, edge_racks::BR }, // WRB 
		{ edge_racks::UR, edge_racks::UL, edge_racks::UB, edge_racks::UF, edge_racks::DR, edge_racks::DL, edge_racks::DB, edge_racks::DF, edge_racks::BR, edge_racks::FR, edge_racks::BL, edge_racks::FL }, // WOG 
		{ edge_racks::DR, edge_racks::DL, edge_racks::DF, edge_racks::DB, edge_racks::UR, edge_racks::UL, edge_racks::UF, edge_racks::UB, edge_racks::FR, edge_racks::BR, edge_racks::FL, edge_racks::BL }, // YRG 
		{ edge_racks::DL, edge_racks::DR, edge_racks::DB, edge_racks::DF, edge_racks::UL, edge_racks::UR, edge_racks::UB, edge_racks::UF, edge_racks::BL, edge_racks::FL, edge_racks::BR, edge_racks::FR }, // YOB 
		{ edge_racks::UR, edge_racks::DR, edge_racks::FR, edge_racks::BR, edge_racks::UL, edge_racks::DL, edge_racks::FL, edge_racks::BL, edge_racks::UF, edge_racks::UB, edge_racks::DF, edge_racks::DB }, // GRW 
		{ edge_racks::UL, edge_racks::DL, edge_racks::BL, edge_racks::FL, edge_racks::UR, edge_racks::DR, edge_racks::BR, edge_racks::FR, edge_racks::UB, edge_racks::UF, edge_racks::DB, edge_racks::DF }, // GOY 
		{ edge_racks::DL, edge_racks::UL, edge_racks::FL, edge_racks::BL, edge_racks::DR, edge_racks::UR, edge_racks::FR, edge_racks::BR, edge_racks::DF, edge_racks::DB, edge_racks::UF, edge_racks::UB }, // BRY 
		{ edge_racks::DR, edge_racks::UR, edge_racks::BR, edge_racks::FR, edge_racks::DL, edge_racks::UL, edge_racks::BL, edge_racks::FL, edge_racks::DB, edge_racks::DF, edge_racks::UB, edge_racks::UF }, // BOW 
		{ edge_racks::UF, edge_racks::DF, edge_racks::FL, edge_racks::FR, edge_racks::UB, edge_racks::DB, edge_racks::BL, edge_racks::BR, edge_racks::UL, edge_racks::UR, edge_racks::DL, edge_racks::DR }, // GWO 
		{ edge_racks::UB, edge_racks::DB, edge_racks::BR, edge_racks::BL, edge_racks::UF, edge_racks::DF, edge_racks::FR, edge_racks::FL, edge_racks::UR, edge_racks::UL, edge_racks::DR, edge_racks::DL }, // GYR 
		{ edge_racks::DF, edge_racks::UF, edge_racks::FR, edge_racks::FL, edge_racks::DB, edge_racks::UB, edge_racks::BR, edge_racks::BL, edge_racks::DR, edge_racks::DL, edge_racks::UR, edge_racks::UL }, // BWR 
		{ edge_racks::DB, edge_racks::UB, edge_racks::BL, edge_racks::BR, edge_racks::DF, edge_racks::UF, edge_racks::FL, edge_racks::FR, edge_racks::DL, edge_racks::DR, edge_racks::UL, edge_racks::UR }, // BYO 
		{ edge_racks::FR, edge_racks::FL, edge_racks::UF, edge_racks::DF, edge_racks::BR, edge_racks::BL, edge_racks::UB, edge_racks::DB, edge_racks::UR, edge_racks::DR, edge_racks::UL, edge_racks::DL }, // RWG 
		{ edge_racks::BL, edge_racks::BR, edge_racks::UB, edge_racks::DB, edge_racks::FL, edge_racks::FR, edge_racks::UF, edge_racks::DF, edge_racks::UL, edge_racks::DL, edge_racks::UR, edge_racks::DR }, // RYB 
		{ edge_racks::FL, edge_racks::FR, edge_racks::DF, edge_racks::UF, edge_racks::BL, edge_racks::BR, edge_racks::DB, edge_racks::UB, edge_racks::DL, edge_racks::UL, edge_racks::DR, edge_racks::UR }, // OWB 
		{ edge_racks::BR, edge_racks::BL, edge_racks::DB, edge_racks::UB, edge_racks::FR, edge_racks::FL, edge_racks::DF, edge_racks::UF, edge_racks::DR, edge_racks::UR, edge_racks::DL, edge_racks::UL }  // OYG 
	};

	// Corners racks from spins and slots
	const cube::corner_racks cube::cornerRacksSlots[24][8] = {
		//	WGR					WBO					YGO				YBR					YBO					YGR					WBR				WGO
		{ corner_racks::UFR, corner_racks::UBL, corner_racks::DFL, corner_racks::DBR, corner_racks::DBL, corner_racks::DFR, corner_racks::UBR, corner_racks::UFL }, // WGR 
		{ corner_racks::UBL, corner_racks::UFR, corner_racks::DBR, corner_racks::DFL, corner_racks::DFR, corner_racks::DBL, corner_racks::UFL, corner_racks::UBR }, // WBO 
		{ corner_racks::DFL, corner_racks::DBR, corner_racks::UFR, corner_racks::UBL, corner_racks::UBR, corner_racks::UFL, corner_racks::DBL, corner_racks::DFR }, // YGO 
		{ corner_racks::DBR, corner_racks::DFL, corner_racks::UBL, corner_racks::UFR, corner_racks::UFL, corner_racks::UBR, corner_racks::DFR, corner_racks::DBL }, // YBR 
		{ corner_racks::UFL, corner_racks::DBL, corner_racks::DFR, corner_racks::UBR, corner_racks::DBR, corner_racks::UFR, corner_racks::UBL, corner_racks::DFL }, // RGY 
		{ corner_racks::UBR, corner_racks::DFR, corner_racks::DBL, corner_racks::UFL, corner_racks::DFL, corner_racks::UBL, corner_racks::UFR, corner_racks::DBR }, // RBW 
		{ corner_racks::DFR, corner_racks::UBR, corner_racks::UFL, corner_racks::DBL, corner_racks::UBL, corner_racks::DFL, corner_racks::DBR, corner_racks::UFR }, // OGW 
		{ corner_racks::DBL, corner_racks::UFL, corner_racks::UBR, corner_racks::DFR, corner_racks::UFR, corner_racks::DBR, corner_racks::DFL, corner_racks::UBL }, // OBY 
		{ corner_racks::UFL, corner_racks::UBR, corner_racks::DBL, corner_racks::DFR, corner_racks::DBR, corner_racks::DFL, corner_racks::UFR, corner_racks::UBL }, // WRB 
		{ corner_racks::UBR, corner_racks::UFL, corner_racks::DFR, corner_racks::DBL, corner_racks::DFL, corner_racks::DBR, corner_racks::UBL, corner_racks::UFR }, // WOG 
		{ corner_racks::DFR, corner_racks::DBL, corner_racks::UBR, corner_racks::UFL, corner_racks::UBL, corner_racks::UFR, corner_racks::DFL, corner_racks::DBR }, // YRG 
		{ corner_racks::DBL, corner_racks::DFR, corner_racks::UFL, corner_racks::UBR, corner_racks::UFR, corner_racks::UBL, corner_racks::DBR, corner_racks::DFL }, // YOB 
		{ corner_racks::UFR, corner_racks::DBR, corner_racks::UBL, corner_racks::DFL, corner_racks::DBL, corner_racks::UFL, corner_racks::DFR, corner_racks::UBR }, // GRW 
		{ corner_racks::UBL, corner_racks::DFL, corner_racks::UFR, corner_racks::DBR, corner_racks::DFR, corner_racks::UBR, corner_racks::DBL, corner_racks::UFL }, // GOY 
		{ corner_racks::DFL, corner_racks::UBL, corner_racks::DBR, corner_racks::UFR, corner_racks::UBR, corner_racks::DFR, corner_racks::UFL, corner_racks::DBL }, // BRY 
		{ corner_racks::DBR, corner_racks::UFR, corner_racks::DFL, corner_racks::UBL, corner_racks::UFL, corner_racks::DBL, corner_racks::UBR, corner_racks::DFR }, // BOW 
		{ corner_racks::UFL, corner_racks::DFR, corner_racks::UBR, corner_racks::DBL, corner_racks::DBR, corner_racks::UBL, corner_racks::DFL, corner_racks::UFR }, // GWO 
		{ corner_racks::UBR, corner_racks::DBL, corner_racks::UFL, corner_racks::DFR, corner_racks::DFL, corner_racks::UFR, corner_racks::DBR, corner_racks::UBL }, // GYR 
		{ corner_racks::DFR, corner_racks::UFL, corner_racks::DBL, corner_racks::UBR, corner_racks::UBL, corner_racks::DBR, corner_racks::UFR, corner_racks::DFL }, // BWR 
		{ corner_racks::DBL, corner_racks::UBR, corner_racks::DFR, corner_racks::UFL, corner_racks::UFR, corner_racks::DFL, corner_racks::UBL, corner_racks::DBR }, // BYO 
		{ corner_racks::UFR, corner_racks::DFL, corner_racks::DBR, corner_racks::UBL, corner_racks::DBL, corner_racks::UBR, corner_racks::UFL, corner_racks::DFR }, // RWG 
		{ corner_racks::UBL, corner_racks::DBR, corner_racks::DFL, corner_racks::UFR, corner_racks::DFR, corner_racks::UFL, corner_racks::UBR, corner_racks::DBL }, // RYB 
		{ corner_racks::DFL, corner_racks::UFR, corner_racks::UBL, corner_racks::DBR, corner_racks::UBR, corner_racks::DBL, corner_racks::DFR, corner_racks::UFL }, // OWB 
		{ corner_racks::DBR, corner_racks::UBL, corner_racks::UFR, corner_racks::DFL, corner_racks::UFL, corner_racks::DFR, corner_racks::DBL, corner_racks::UBR }, // OYG 
	};

	// Cube to solve condition with default spin (WGR)
	void cube::reset() {
		sp = spins::WGR; // Default = WGR
		cp = SOLVED_CORNERS; // All corners in position
		ep = SOLVED_EDGES; // All edges in position
		cd = SOLVED_CORNERS_DIR; // All edges with UD direction & related corner-slots
		ed = SOLVED_EDGES_DIR; // All corners with positive direction
	}

    // Functions for corners directions

    void cube::cd_W1(u16& _cd) {
      uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
               d2 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
               d3 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
               d4 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR;

		  _cd &= ~MASK_CORNERS_DIR_W;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WGO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WGO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WBR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
	}

	void cube::cd_W2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d3 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d4 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR;

		  _cd &= ~MASK_CORNERS_DIR_W;

		  _cd |= (d1 << SHF_DIR_WBO) | 
				 (d2 << SHF_DIR_WGR) | 
				 (d3 << SHF_DIR_WBR) | 
				 (d4 << SHF_DIR_WGO);
	}

	void cube::cd_W3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d3 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d4 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO;

		  _cd &= ~MASK_CORNERS_DIR_W;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WBR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WGO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WGO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
	}

	void cube::cd_Y1(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR,
				   d2 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO;

		  _cd &= ~MASK_CORNERS_DIR_Y;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YBR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YBR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YGO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YGO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
	}

	void cube::cd_Y2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR,
				   d2 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d3 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d4 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR;

		  _cd &= ~MASK_CORNERS_DIR_Y;

		  _cd |= (d1 << SHF_DIR_YBO) | 
				 (d2 << SHF_DIR_YGR) | 
				 (d3 << SHF_DIR_YBR) | 
				 (d4 << SHF_DIR_YGO);
	}

	void cube::cd_Y3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR,
				   d2 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR;

		  _cd &= ~MASK_CORNERS_DIR_Y;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YGO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YGO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YBR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YBR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_WY << SHF_DIR_YGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_RO << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
	}

	void cube::cd_G1(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR,
				   d3 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d4 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO;

		  _cd &= ~MASK_CORNERS_DIR_G;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YGR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YGR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YGO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YGO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WGO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
	}

	void cube::cd_G2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d3 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d4 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR;

		  _cd &= ~MASK_CORNERS_DIR_G;

		  _cd |= (d1 << SHF_DIR_YGO) | 
				 (d2 << SHF_DIR_WGR) | 
				 (d3 << SHF_DIR_YGR) | 
				 (d4 << SHF_DIR_WGO);
	}

	void cube::cd_G3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d3 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d4 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR;

		  _cd &= ~MASK_CORNERS_DIR_G;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WGO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YGO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YGO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YGR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YGR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
	}

	void cube::cd_B1(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d2 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR;

		  _cd &= ~MASK_CORNERS_DIR_B;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WBO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WBO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YBR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YBR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WBR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
	}

	void cube::cd_B2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d2 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d3 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d4 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR;

		  _cd &= ~MASK_CORNERS_DIR_B;

		  _cd |= (d1 << SHF_DIR_YBO) | 
				 (d2 << SHF_DIR_WBR) | 
				 (d3 << SHF_DIR_YBR) | 
				 (d4 << SHF_DIR_WBO);
	}

	void cube::cd_B3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d2 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO;

		  _cd &= ~MASK_CORNERS_DIR_B;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YBR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YBR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WBO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WBO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_RO << SHF_DIR_WBR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_GB << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
	}

	void cube::cd_R1(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d3 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR,
				   d4 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR;

		  _cd &= ~MASK_CORNERS_DIR_R;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WBR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WBR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YBR;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YBR;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YGR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
	}

	void cube::cd_R2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR,
				   d3 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR,
				   d4 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR;

		  _cd &= ~MASK_CORNERS_DIR_R;

		  _cd |= (d1 << SHF_DIR_YBR) | 
				 (d2 << SHF_DIR_WGR) | 
				 (d3 << SHF_DIR_YGR) | 
				 (d4 << SHF_DIR_WBR);
	}

	void cube::cd_R3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGR) >> SHF_DIR_WGR,
				   d2 = (_cd & MASK_DIR_YGR) >> SHF_DIR_YGR,
				   d3 = (_cd & MASK_DIR_YBR) >> SHF_DIR_YBR,
				   d4 = (_cd & MASK_DIR_WBR) >> SHF_DIR_WBR;
               
		  _cd &= ~MASK_CORNERS_DIR_R;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YGR;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YGR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YGR;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YBR;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YBR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YBR;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WBR;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WBR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WBR;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WGR;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WGR;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WGR;
	}

	void cube::cd_O1(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d2 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO;
               
		  _cd &= ~MASK_CORNERS_DIR_O;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YGO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YGO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WBO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WBO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WGO;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
	}

	void cube::cd_O2(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d2 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d3 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d4 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO;

		  _cd &= ~MASK_CORNERS_DIR_O;

		  _cd |= (d1 << SHF_DIR_YBO) | 
				 (d2 << SHF_DIR_WGO) | 
				 (d3 << SHF_DIR_YGO) | 
				 (d4 << SHF_DIR_WBO);
	}

	void cube::cd_O3(u16& _cd) {
		  uint16_t d1 = (_cd & MASK_DIR_WGO) >> SHF_DIR_WGO,
				   d2 = (_cd & MASK_DIR_WBO) >> SHF_DIR_WBO,
				   d3 = (_cd & MASK_DIR_YBO) >> SHF_DIR_YBO,
				   d4 = (_cd & MASK_DIR_YGO) >> SHF_DIR_YGO;

		  _cd &= ~MASK_CORNERS_DIR_O;
    
		  if (d1 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WBO;
		  else if (d1 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WBO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WBO;

		  if (d2 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YBO;
		  else if (d2 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YBO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YBO;

		  if (d3 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_YGO;
		  else if (d3 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_YGO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_YGO;

		  if (d4 == CORNER_DIR_WY) _cd |= CORNER_DIR_GB << SHF_DIR_WGO;
		  else if (d4 == CORNER_DIR_GB) _cd |= CORNER_DIR_WY << SHF_DIR_WGO;
		  else _cd |= CORNER_DIR_RO << SHF_DIR_WGO;
	}

    // Functions for edges directions

    void cube::ed_W1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_W) |
                ((_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_WO) |
                ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_WB) |
                ((_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_WR) |
                ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_WG);
    }

    void cube::ed_W2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_W) |
            ((_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_WB) |
            ((_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_WG) |
            ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_WO) |
            ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_WR);
    }

    void cube::ed_W3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_W) |
            ((_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_WR) |
            ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_WB) |
            ((_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_WO) |
            ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_WG);
    }

    void cube::ed_Y1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_Y) |
            ((_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_YR) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_YB) |
            ((_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_YG);
    }

    void cube::ed_Y2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_Y) |
            ((_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_YB) |
            ((_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_YG) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_YR);
    }

    void cube::ed_Y3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_Y) |
            ((_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_YB) |
            ((_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_YR) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_YG);
    }

    void cube::ed_G1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_G) |
            ((~_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_GR) |
            ((~_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_YG) |
            ((~_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_GO) |
            ((~_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_WG);
    }

    void cube::ed_G2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_G) |
            ((_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_YG) |
            ((_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_WG) |
            ((_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_GO) |
            ((_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_GR);
    }

    void cube::ed_G3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_G) |
            ((~_ed & MASK_DIR_WG) >> SHF_DIR_WG << SHF_DIR_GO) |
            ((~_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_YG) |
            ((~_ed & MASK_DIR_YG) >> SHF_DIR_YG << SHF_DIR_GR) |
            ((~_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_WG);
    }

    void cube::ed_B1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_B) |
            ((~_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_BO) |
            ((~_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_YB) |
            ((~_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_BR) |
            ((~_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_WB);
    }

    void cube::ed_B2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_B) |
            ((_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_YB) |
            ((_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_WB) |
            ((_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_BO) |
            ((_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_BR);
    }

    void cube::ed_B3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_B) |
            ((~_ed & MASK_DIR_WB) >> SHF_DIR_WB << SHF_DIR_BR) |
            ((~_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_YB) |
            ((~_ed & MASK_DIR_YB) >> SHF_DIR_YB << SHF_DIR_BO) |
            ((~_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_WB);
    }

    void cube::ed_R1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_R) |
            ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_BR) |
            ((_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_YR) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_GR) |
            ((_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_WR);
    }

    void cube::ed_R2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_R) |
            ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_YR) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_WR) |
            ((_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_BR) |
            ((_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_GR);
    }

    void cube::ed_R3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_R) |
            ((_ed & MASK_DIR_WR) >> SHF_DIR_WR << SHF_DIR_GR) |
            ((_ed & MASK_DIR_GR) >> SHF_DIR_GR << SHF_DIR_YR) |
            ((_ed & MASK_DIR_YR) >> SHF_DIR_YR << SHF_DIR_BR) |
            ((_ed & MASK_DIR_BR) >> SHF_DIR_BR << SHF_DIR_WR);
    }

    void cube::ed_O1(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_O) |
            ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_GO) |
            ((_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_BO) |
            ((_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_WO);
    }

    void cube::ed_O2(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_O) |
            ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_WO) |
            ((_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_BO) |
            ((_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_GO);
    }

    void cube::ed_O3(u16& _ed) {
        _ed = (_ed & ~MASK_EDGES_DIR_O) |
            ((_ed & MASK_DIR_WO) >> SHF_DIR_WO << SHF_DIR_BO) |
            ((_ed & MASK_DIR_BO) >> SHF_DIR_BO << SHF_DIR_YO) |
            ((_ed & MASK_DIR_YO) >> SHF_DIR_YO << SHF_DIR_GO) |
            ((_ed & MASK_DIR_GO) >> SHF_DIR_GO << SHF_DIR_WO);
    }

    void cube::U() {	
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W1(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y1(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G1(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B1(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R1(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O1(); break;
		}                                                               
	}                                                                   
	void cube::Up() {                  
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W3(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y3(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G3(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B3(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R3(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::U2() {
		switch (sp) {                                                           
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W2(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y2(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G2(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B2(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R2(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O2(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::D() {
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y1(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W1(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B1(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G1(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O1(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R1(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::Dp() {                   
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y3(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W3(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B3(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G3(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O3(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::D2() {          
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y2(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W2(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B2(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G2(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O2(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R2(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::F() {                     
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W1(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y1(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G1(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B1(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R1(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O1(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::Fp() {                   
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W3(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y3(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G3(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B3(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R3(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::F2() {
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W2(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y2(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G2(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B2(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R2(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O2(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::B() {             
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y1(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W1(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B1(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G1(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O1(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R1(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::Bp() {              
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y3(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W3(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B3(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G3(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O3(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::B2() {               
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y2(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W2(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B2(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G2(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O2(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R2(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::R() {                    
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W1(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y1(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G1(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B1(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R1(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O1(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::Rp() {                    
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W3(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y3(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G3(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B3(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R3(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::R2() {         
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W2(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y2(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G2(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B2(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R2(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O2(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::L() {              
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y1(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W1(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B1(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G1(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O1(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R1(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::Lp() {     
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y3(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W3(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B3(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G3(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O3(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R3(); break;
		}                                                               
	}                                                                   
                                                                        
	void cube::L2() {       
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y2(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W2(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B2(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G2(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O2(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R2(); break;
		}
	}

    void cube::u() {	
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y1(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W1(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B1(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G1(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O1(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R1(); break;
		}
		y();                                                               
	}                                                                   
	void cube::up() {                  
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y3(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W3(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B3(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G3(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O3(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R3(); break;
		}
		yp();                                                            
	}                                                                   
                                                                        
	void cube::u2() {
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _Y2(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W2(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _B2(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G2(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _O2(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R2(); break;
		}    
		y2();                                                           
	}                                                                   
                                                                        
	void cube::d() {
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W1(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y1(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G1(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B1(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R1(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O1(); break;
		}
		yp();                                                           
	}                                                                   
                                                                        
	void cube::dp() {                   
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W3(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y3(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G3(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B3(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R3(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O3(); break;
		}    
		y();                                                           
	}                                                                   
                                                                        
	void cube::d2() {          
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W2(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _Y2(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G2(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _B2(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R2(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _O2(); break;
		}   
		y2();                                                            
	}                                                                   
                                                                        
	void cube::f() {                     
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y1(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W1(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B1(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G1(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O1(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R1(); break;
		}    
		z();                                                           
	}                                                                   
                                                                        
	void cube::fp() {                   
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y3(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W3(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B3(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G3(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O3(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R3(); break;
		}   
		zp();                                                            
	}                                                                   
                                                                        
	void cube::f2() {
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _Y2(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W2(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _B2(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G2(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _O2(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R2(); break;
		}    
		z2();                                                           
	}                                                                   
                                                                        
	void cube::b() {             
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W1(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y1(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G1(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B1(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R1(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O1(); break;
		}    
		zp();                                                           
	}                                                                   
                                                                        
	void cube::bp() {              
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W3(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y3(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G3(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B3(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R3(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O3(); break;
		}    
		z();                                                           
	}                                                                   
                                                                        
	void cube::b2() {
		switch (sp) {
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W2(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _Y2(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G2(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _B2(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R2(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _O2(); break;
		}   
		z2();                                                            
	}                                                                   
                                                                        
	void cube::r() {
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y1(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W1(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B1(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G1(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O1(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R1(); break;
		}    
		x();                                                           
	}                                                                   
                                                                        
	void cube::rp() {
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y3(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W3(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B3(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G3(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O3(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R3(); break;
		}   
		xp();                                                            
	}                                                                   
                                                                        
	void cube::r2() {         
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _Y2(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W2(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _B2(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G2(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _O2(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R2(); break;
		}    
		x2();                                                           
	}                                                                   
                                                                        
	void cube::l() {              
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W1(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y1(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G1(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B1(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R1(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O1(); break;
		}    
		xp();                                                           
	}                                                                   
                                                                        
	void cube::lp() {     
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W3(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y3(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G3(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B3(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R3(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O3(); break;
		}    
		x();                                                           
	}                                                                   
                                                                        
	void cube::l2() {       
		switch (sp) {
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W2(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _Y2(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G2(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _B2(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R2(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _O2(); break;
		}
		x2();
	}
	
	void cube::E() {	
		switch (sp) {
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W1(); _Y3(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W3(); _Y1(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G1(); _B3(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G3(); _B1(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R1(); _O3(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R3(); _O1(); break;
		}
		yp();                                                               
	}                                                                   
	void cube::Ep() {                  
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG: _W3(); _Y1(); break;
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W1(); _Y3(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY: _G3(); _B1(); break;
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G1(); _B3(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW: _R3(); _O1(); break;
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R1(); _O3(); break;
		}    
		y();                                                           
	}                                                                 
                                                                        
	void cube::E2() {
		switch (sp) {                                                               
		case spins::WGR: case spins::WRB: case spins::WBO: case spins::WOG:
		case spins::YGO: case spins::YRG: case spins::YBR: case spins::YOB: _W2(); _Y2(); break;
		case spins::GWO: case spins::GRW: case spins::GYR: case spins::GOY:
		case spins::BWR: case spins::BRY: case spins::BYO: case spins::BOW: _G2(); _B2(); break;
		case spins::RWG: case spins::RGY: case spins::RYB: case spins::RBW:
		case spins::OWB: case spins::OGW: case spins::OYG: case spins::OBY: _R2(); _O2(); break;
		}   
		y2();                                                            
	}                                                                   
                                                                        
	void cube::S() {
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W3(); _Y1(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W1(); _Y3(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G3(); _B1(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G1(); _B3(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R3(); _O1(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R1(); _O3(); break;
		}    
		z();                                                           
	}                                                                   
                                                                        
	void cube::Sp() {
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB: _W1(); _Y3(); break;
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W3(); _Y1(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW: _G1(); _B3(); break;
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G3(); _B1(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY: _R1(); _O3(); break;
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R3(); _O1(); break;
		}   
		zp();                                                            
	}                                                                   
                                                                        
	void cube::S2() {          
		switch (sp) {                                                               
		case spins::GWO: case spins::BWR: case spins::RWG: case spins::OWB:
		case spins::GYR: case spins::BYO: case spins::RYB: case spins::OYG: _W2(); _Y2(); break;
		case spins::WGR: case spins::YGO: case spins::RGY: case spins::OGW:
		case spins::WBO: case spins::YBR: case spins::RBW: case spins::OBY: _G2(); _B2(); break;
		case spins::WRB: case spins::YRG: case spins::GRW: case spins::BRY:
		case spins::WOG: case spins::YOB: case spins::GOY: case spins::BOW: _R2(); _O2(); break;
		}    
		z2();                                                           
	}                                                                   
                                                                        
	void cube::M() {                     
		switch (sp) {                                                               
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W1(); _Y3(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W3(); _Y1(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G1(); _B3(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G3(); _B1(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R1(); _O3(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R3(); _O1(); break;
		}    
		xp();                                                           
	}                                                                   
                                                                        
	void cube::Mp() {                   
		switch (sp) {                                                               
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW: _W3(); _Y1(); break;
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W1(); _Y3(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG: _G3(); _B1(); break;
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G1(); _B3(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR: _R3(); _O1(); break;
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R1(); _O3(); break;
		}    
		x();                                                           
	}                                                                   
                                                                        
	void cube::M2() {
		switch (sp) {                                                               
		case spins::GRW: case spins::BOW: case spins::RBW: case spins::OGW:
		case spins::GOY: case spins::BRY: case spins::RGY: case spins::OBY: _W2(); _Y2(); break;
		case spins::WOG: case spins::YRG: case spins::RWG: case spins::OYG:
		case spins::WRB: case spins::YOB: case spins::RYB: case spins::OWB: _G2(); _B2(); break;
		case spins::WGR: case spins::YBR: case spins::GYR: case spins::BWR:
		case spins::WBO: case spins::YGO: case spins::GWO: case spins::BYO: _R2(); _O2(); break;
		}   
		x2();                                                            
	}

	void cube::apply(const alg::steps s) {
		switch (s) {
			case alg::steps::U:  U();  break;
			case alg::steps::U2: U2(); break;
			case alg::steps::Up: Up(); break;
			case alg::steps::D:  D();  break;
			case alg::steps::D2: D2(); break;
			case alg::steps::Dp: Dp(); break;
			case alg::steps::F:  F();  break;
			case alg::steps::F2: F2(); break;
			case alg::steps::Fp: Fp(); break;
			case alg::steps::B:  B();  break;
			case alg::steps::B2: B2(); break;
			case alg::steps::Bp: Bp(); break;
			case alg::steps::R:  R();  break;
			case alg::steps::R2: R2(); break;
			case alg::steps::Rp: Rp(); break;
			case alg::steps::L:  L();  break;
			case alg::steps::L2: L2(); break;
			case alg::steps::Lp: Lp(); break;

			case alg::steps::y:  y();  break;
			case alg::steps::y2: y2(); break;
			case alg::steps::yp: yp(); break;
			case alg::steps::z:  z();  break;
			case alg::steps::z2: z2(); break;
			case alg::steps::zp: zp(); break;
			case alg::steps::x:  x();  break;
			case alg::steps::x2: x2(); break;
			case alg::steps::xp: xp(); break;

			case alg::steps::E:  E();  break;
			case alg::steps::E2: E2(); break;
			case alg::steps::Ep: Ep(); break;
			case alg::steps::S:  S();  break;
			case alg::steps::S2: S2(); break;
			case alg::steps::Sp: Sp(); break;
			case alg::steps::M:  M();  break;
			case alg::steps::M2: M2(); break;
			case alg::steps::Mp: Mp(); break;

			case alg::steps::u:  u();  break;
			case alg::steps::u2: u2(); break;
			case alg::steps::up: up(); break;
			case alg::steps::d:  d();  break;
			case alg::steps::d2: d2(); break;
			case alg::steps::dp: dp(); break;
			case alg::steps::f:  f();  break;
			case alg::steps::f2: f2(); break;
			case alg::steps::fp: fp(); break;
			case alg::steps::b:  b();  break;
			case alg::steps::b2: b2(); break;
			case alg::steps::bp: bp(); break;
			case alg::steps::r:  r();  break;
			case alg::steps::r2: r2(); break;
			case alg::steps::rp: rp(); break;
			case alg::steps::l:  l();  break;
			case alg::steps::l2: l2(); break;
			case alg::steps::lp: lp(); break;

			default: break;
		}
	}

	// Check if last layer cube group is solved or needs one or some <U> movements to be solved
	bool cube::isSolvedWithUMov(const groups g) const {
		if (isSolved(g)) return true;
		cube c = *this;
		c.U();
		if (c.isSolved(g)) return true;
		c.U();
		if (c.isSolved(g)) return true;
		c.U();
		if (c.isSolved(g)) return true;
		return false;
	}
	
	// Get edges orientations from cube status
	u16 cube::getEO() const {
		switch (sp) {
			case spins::WRB: case spins::WOG:
			case spins::YRG: case spins::YOB:
			case spins::GRW: case spins::GOY:
			case spins::BRY: case spins::BOW: return getEdgesOrientationAux1();
			case spins::GWO: case spins::GYR:
			case spins::BWR: case spins::BYO:
			case spins::RWG: case spins::RYB:
			case spins::OWB: case spins::OYG: return getEdgesOrientationAux2();
			// case spins::WGR: case spins::WBO:
			// case spins::YGO: case spins::YBR:
			// case spins::RGY: case spins::RBW:
			// case spins::OGW: case spins::OBY:
			default: return ed; // Directions and orientations are equivalent
		}
	}
	
	// Get edges orientations for spins WRB, WOG, YRG, YOB, GRW, GOY, BRY & BOW
	u16 cube::getEdgesOrientationAux1() const {
		// Slots - Edges array for edges direction - orientation equivalence
		static const u16 auxEO[12] = { // [slot]
			// WG		WB		 WR		  WO	   YG	    YB		 YR		  YO	   GR	    GO		 BR		  BO
			0x00FFu, 0x00FFu, 0x00FFu, 0x00FFu, 0x00FFu, 0x00FFu, 0x00FFu, 0x00FFu, 0x0F00u, 0x0F00u, 0x0F00u, 0x0F00u 
		};
		u64 edge;
		u16 edoMask = 0xF000u;
		for (int slot = 0; slot < 12; slot++) {
			edge = (ep >> (slot << 2)) & 0xFull; // (slot * 4)
			if ((auxEO[slot] >> edge) & 0x1u) edoMask |= (1u << slot);
		}
		return ((ed & edoMask) | (ed ^ (~edoMask))) & 0xFFFFu;
	}

	// Get edges orientations for spins GWO, GYR, BWR, BYO, RWG, RYB, OWB & OYG
	u16 cube::getEdgesOrientationAux2() const {
		// Slots - Edges array for edges direction - orientation equivalence
		static const u16 auxEO[12] = { // [slot]
			// WG		WB		 WR		  WO	   YG	    YB		 YR		  YO	   GR	    GO		 BR		  BO
			0x0033u, 0x0033u, 0x0FCCu, 0x0FCCu, 0x0033u, 0x0033u, 0x0FCCu, 0x0FCCu, 0x0FCCu, 0x0FCCu, 0x0FCCu, 0x0FCCu 
		};
		u64 edge;
		u16 edoMask = 0xF000u;
		for (int slot = 0; slot < 12; slot++) {
			edge = (ep >> (slot << 2)) & 0xFull; // (slot * 4)
			if ((auxEO[slot] >> edge) & 0x1u) edoMask |= (1u << slot);
		}
		return ((ed & edoMask) | (ed ^ (~edoMask))) & 0xFFFFu;
	}

	// Get corners orientations from cube status
	u16 cube::getCO() const {
		switch (sp) {
			//case spins::WGR: // Strong: WY / Medium: GB / Weak: RO
			//case spins::WBO: 
			//case spins::YGO: 
			//case spins::YBR: return cd;
			case spins::WRB: // Strong: WY / Medium: RO / Weak: GB
			case spins::WOG: 
			case spins::YRG: 
			case spins::YOB: return getCornersOrientationAux1();
			case spins::GWO: // Strong: GB / Medium: WY / Weak: RO
			case spins::GYR: 
			case spins::BWR: 
			case spins::BYO: return getCornersOrientationAux2();
			case spins::GRW: // Strong: GB / Medium: RO / Weak: WY
			case spins::GOY: 
			case spins::BRY: 
			case spins::BOW: return getCornersOrientationAux3();
			case spins::RWG: // Strong: RO / Medium: WY / Weak: GB
			case spins::RYB:
			case spins::OWB:
			case spins::OYG: return getCornersOrientationAux4();
			case spins::RGY: // Strong: RO / Medium: GB / Weak: WY
			case spins::RBW: 
			case spins::OGW: 
			case spins::OBY: return getCornersOrientationAux5();
			default: return cd; 
		}
	}

	// Get corners orientations for spins WRB, WOG, YRG & YOB
	u16 cube::getCornersOrientationAux1() const { // Strong: WY / Medium: RO / Weak: GB
		u16 co = 0x0u;
		for (int slot2 = 0; slot2 < 16; slot2 += 2) {
			switch ((cd >> slot2) & MASK16_2BITS) {
				case CORNER_DIR_WY: co |= (CORNER_STRONG << slot2); break;
				case CORNER_DIR_GB: co |= (CORNER_WEAK << slot2); break;
				case CORNER_DIR_RO: co |= (CORNER_MEDIUM << slot2); break;
				default: co |= (CORNER_DIR_ERROR << slot2); break;
			}
		}
		return co;
	}

	// Get corners orientations for spins GWO, GYR, BWR & BYO
	u16 cube::getCornersOrientationAux2() const { // Strong: GB / Medium: WY / Weak: RO
		u16 co = 0x0u;
		for (int slot = 0, slot2 = 0; slot < 8; slot++, slot2 += 2) {
			switch ((cd >> slot2) & MASK16_2BITS) {
				case CORNER_DIR_WY: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_WEAK : CORNER_STRONG) << slot2); break;
				case CORNER_DIR_GB: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_MEDIUM : CORNER_WEAK) << slot2); break;
				case CORNER_DIR_RO: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_STRONG : CORNER_MEDIUM) << slot2); break;
				default: co |= (CORNER_DIR_ERROR << slot2); break;
			}
		}
		return co;
	}
	
	// Get corners orientations for spins GRW, GOY, BRY & BOW
	u16 cube::getCornersOrientationAux3() const { // Strong: GB / Medium: RO / Weak: WY
		u16 co = 0x0u;
		for (int slot = 0, slot2 = 0; slot < 8; slot++, slot2 += 2) {
			switch ((cd >> slot2) & MASK16_2BITS) {
				case CORNER_DIR_WY: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_MEDIUM : CORNER_STRONG) << slot2); break;
				case CORNER_DIR_GB: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_WEAK : CORNER_MEDIUM) << slot2); break;
				case CORNER_DIR_RO: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_STRONG : CORNER_WEAK) << slot2); break;
				default: co |= (CORNER_DIR_ERROR << slot2); break;
			}
		}
		return co;
	}

	// Get corners orientations for spins RWG, RYB, OWB & OYG
	u16 cube::getCornersOrientationAux4() const { // Strong: RO / Medium: WY / Weak: GB
		u16 co = 0x0u;
		for (int slot = 0, slot2 = 0; slot < 8; slot++, slot2 += 2) {
			switch ((cd >> slot2) & MASK16_2BITS) {
				case CORNER_DIR_WY: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_WEAK : CORNER_STRONG) << slot2); break;
				case CORNER_DIR_GB: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_STRONG : CORNER_MEDIUM) << slot2); break;
				case CORNER_DIR_RO: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_MEDIUM : CORNER_WEAK) << slot2); break;
				default: co |= (CORNER_DIR_ERROR << slot2); break;
			}
		}
		return co;
	}

	// Get corners orientations for spins RGY, RBW, OGW & OBY
	u16 cube::getCornersOrientationAux5() const { // Strong: RO / Medium: GB / Weak: WY
		u16 co = 0x0u;
		for (int slot = 0, slot2 = 0; slot < 8; slot++, slot2 += 2) {
			switch ((cd >> slot2) & MASK16_2BITS) {
				case CORNER_DIR_WY: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_MEDIUM : CORNER_STRONG) << slot2); break;
				case CORNER_DIR_GB: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_STRONG : CORNER_WEAK) << slot2); break;
				case CORNER_DIR_RO: co |= ((isUnrelated(static_cast<corner_slots>(slot)) ? CORNER_WEAK : CORNER_MEDIUM) << slot2); break;
				default: co |= (CORNER_DIR_ERROR << slot2); break;
			}
		}
		return co;
	}
	
	// Mask generation function for corner positions
	u32 cube::genMaskCP(const std::vector<corner_slots>& cs) {
		u32 mask = 0ul;
		for (const auto s : cs) {
			switch (s) {
				case corner_slots::WGR: mask |= MASK_WGR; break;
				case corner_slots::WGO: mask |= MASK_WGO; break; 
				case corner_slots::WBR: mask |= MASK_WBR; break; 
				case corner_slots::WBO: mask |= MASK_WBO; break; 
				case corner_slots::YGR: mask |= MASK_YGR; break; 
				case corner_slots::YGO: mask |= MASK_YGO; break; 
				case corner_slots::YBR: mask |= MASK_YBR; break; 
				case corner_slots::YBO: mask |= MASK_YBO; break;
				default: break;
			}
		}
		return mask;
	}
	
	// Mask generation function for corner directions
	u16 cube::genMaskCD(const std::vector<corner_slots>& cs) {
		u16 mask = 0u;
		for (const auto s : cs) {
			switch (s) {
				case corner_slots::WGR: mask |= MASK_DIR_WGR; break;
				case corner_slots::WGO: mask |= MASK_DIR_WGO; break;
				case corner_slots::WBR: mask |= MASK_DIR_WBR; break;
				case corner_slots::WBO: mask |= MASK_DIR_WBO; break;
				case corner_slots::YGR: mask |= MASK_DIR_YGR; break;
				case corner_slots::YGO: mask |= MASK_DIR_YGO; break;
				case corner_slots::YBR: mask |= MASK_DIR_YBR; break;
				case corner_slots::YBO: mask |= MASK_DIR_YBO; break;
				default: break;
			}
		}
		return mask;
	}
	
	// Mask generation function for edge positions
	u64 cube::genMaskEP(const std::vector<edge_slots>& es) {
		u64 mask = 0ull;
		for (const auto s : es) {
			switch (s) {
				case edge_slots::WG: mask |= MASK_WG; break;
				case edge_slots::WB: mask |= MASK_WB; break; 
				case edge_slots::WR: mask |= MASK_WR; break; 
				case edge_slots::WO: mask |= MASK_WO; break; 
				case edge_slots::YG: mask |= MASK_YG; break; 
				case edge_slots::YB: mask |= MASK_YB; break; 
				case edge_slots::YR: mask |= MASK_YR; break; 
				case edge_slots::YO: mask |= MASK_YO; break;
				case edge_slots::GR: mask |= MASK_GR; break; 
				case edge_slots::GO: mask |= MASK_GO; break; 
				case edge_slots::BR: mask |= MASK_BR; break; 
				case edge_slots::BO: mask |= MASK_BO; break;
				default: break;
			}
		}
		return mask;
	}
	
	// Mask generation function for edge directions
	u16 cube::genMaskED(const std::vector<edge_slots>& es) {
		u16 mask = 0u;
		for (const auto s : es) {
			switch (s) {
				case edge_slots::WG: mask |= MASK_DIR_WG; break;
				case edge_slots::WB: mask |= MASK_DIR_WB; break; 
				case edge_slots::WR: mask |= MASK_DIR_WR; break; 
				case edge_slots::WO: mask |= MASK_DIR_WO; break; 
				case edge_slots::YG: mask |= MASK_DIR_YG; break; 
				case edge_slots::YB: mask |= MASK_DIR_YB; break; 
				case edge_slots::YR: mask |= MASK_DIR_YR; break; 
				case edge_slots::YO: mask |= MASK_DIR_YO; break;
				case edge_slots::GR: mask |= MASK_DIR_GR; break; 
				case edge_slots::GO: mask |= MASK_DIR_GO; break; 
				case edge_slots::BR: mask |= MASK_DIR_BR; break; 
				case edge_slots::BO: mask |= MASK_DIR_BO; break;
				default: break;
			}
		}
		return mask;
	}
	
	void cube::addMasksGroup(typeMasksGroups& G, const groups g, const u8 c, const u16 e) {
		std::vector<corner_slots> cv;
		std::vector<edge_slots> ev;
		for (int s = 0; s < 24; s++) {
			ev.clear();
			cv.clear();
			if ((e >>  0) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::UF));
			if ((e >>  1) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::UB));
			if ((e >>  2) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::UR));
			if ((e >>  3) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::UL));
			if ((e >>  4) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::DF));
			if ((e >>  5) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::DB));
			if ((e >>  6) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::DR));
			if ((e >>  7) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::DL));
			if ((e >>  8) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::FR));
			if ((e >>  9) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::FL));
			if ((e >> 10) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::BR));
			if ((e >> 11) & 1u) ev.push_back(getSlot(static_cast<spins>(s), edge_racks::BL));			
			if ((c >> 0) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::UFR));
			if ((c >> 1) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::UFL));
			if ((c >> 2) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::UBR));
			if ((c >> 3) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::UBL));
			if ((c >> 4) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::DFR));
			if ((c >> 5) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::DFL));
			if ((c >> 6) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::DBR));
			if ((c >> 7) & 1u) cv.push_back(getSlot(static_cast<spins>(s), corner_racks::DBL));
			G[static_cast<uint>(g)][s] = typeMasks { genMaskCP(cv), genMaskEP(ev), genMaskCD(cv), genMaskED(ev) };
		}
	}
	
	// Generate masks for groups of pieces
	cube::typeMasksGroups cube::genMasksForGroups() {
		typeMasksGroups G;
		addMasksGroup(G, groups::NONE, 0x00u, 0x000u);
		addMasksGroup(G, groups::CORNERS, 0xFFu, 0x000u);
		addMasksGroup(G, groups::EDGES, 0x00u, 0xFFFu);
		addMasksGroup(G, groups::ALL, 0xFFu, 0xFFFu);
		addMasksGroup(G, groups::UF, 0x00u, 0x001u);
		addMasksGroup(G, groups::UB, 0x00u, 0x002u);
		addMasksGroup(G, groups::UR, 0x00u, 0x004u);
		addMasksGroup(G, groups::UL, 0x00u, 0x008u);
		addMasksGroup(G, groups::DF, 0x00u, 0x010u);
		addMasksGroup(G, groups::DB, 0x00u, 0x020u);
		addMasksGroup(G, groups::DR, 0x00u, 0x040u);
		addMasksGroup(G, groups::DL, 0x00u, 0x080u);
		addMasksGroup(G, groups::FR, 0x00u, 0x100u);
		addMasksGroup(G, groups::FL, 0x00u, 0x200u);
		addMasksGroup(G, groups::BR, 0x00u, 0x400u);
		addMasksGroup(G, groups::BL, 0x00u, 0x800u);
		addMasksGroup(G, groups::UFR, 0x01u, 0x000u);
		addMasksGroup(G, groups::UFL, 0x02u, 0x000u);
		addMasksGroup(G, groups::UBR, 0x04u, 0x000u);
		addMasksGroup(G, groups::UBL, 0x08u, 0x000u);
		addMasksGroup(G, groups::DFR, 0x10u, 0x000u);
		addMasksGroup(G, groups::DFL, 0x20u, 0x000u);
		addMasksGroup(G, groups::DBR, 0x40u, 0x000u);
		addMasksGroup(G, groups::DBL, 0x80u, 0x000u);
		addMasksGroup(G, groups::CROSS_U, 0x00u, 0x00Fu);
		addMasksGroup(G, groups::CROSS_D, 0x00u, 0x0F0u);
		addMasksGroup(G, groups::CROSS_F, 0x00u, 0x311u);
		addMasksGroup(G, groups::CROSS_B, 0x00u, 0xC22u);
		addMasksGroup(G, groups::CROSS_R, 0x00u, 0x544u);
		addMasksGroup(G, groups::CROSS_L, 0x00u, 0xA88u);
		addMasksGroup(G, groups::CORNERS_U, 0x0Fu, 0x000u);
		addMasksGroup(G, groups::CORNERS_D, 0xF0u, 0x000u);
		addMasksGroup(G, groups::CORNERS_F, 0x33u, 0x000u);
		addMasksGroup(G, groups::CORNERS_B, 0xCCu, 0x000u);
		addMasksGroup(G, groups::CORNERS_R, 0x55u, 0x000u);
		addMasksGroup(G, groups::CORNERS_L, 0xAAu, 0x000u);
		addMasksGroup(G, groups::LAYER_U, 0x0Fu, 0x00Fu);
		addMasksGroup(G, groups::LAYER_D, 0xF0u, 0x0F0u);
		addMasksGroup(G, groups::LAYER_F, 0x33u, 0x311u);
		addMasksGroup(G, groups::LAYER_B, 0xCCu, 0xC22u);
		addMasksGroup(G, groups::LAYER_R, 0x55u, 0x544u);
		addMasksGroup(G, groups::LAYER_L, 0xAAu, 0xA88u);
		addMasksGroup(G, groups::LAYER_E, 0x00u, 0xF00u);
		addMasksGroup(G, groups::LAYER_S, 0x00u, 0x0CCu);
		addMasksGroup(G, groups::LAYER_M, 0x00u, 0x033u);
		addMasksGroup(G, groups::F2L_u, 0x0Fu, 0xF0Fu);
		addMasksGroup(G, groups::F2L_d, 0xF0u, 0xFF0u);
		addMasksGroup(G, groups::F2L_f, 0x33u, 0x3DDu);
		addMasksGroup(G, groups::F2L_b, 0xCCu, 0xCEEu);
		addMasksGroup(G, groups::F2L_r, 0x55u, 0x577u);
		addMasksGroup(G, groups::F2L_l, 0xAAu, 0xABBu);
		addMasksGroup(G, groups::PAIR_uFR, 0x01u, 0x100u);
		addMasksGroup(G, groups::PAIR_uFL, 0x02u, 0x200u);
		addMasksGroup(G, groups::PAIR_uBR, 0x04u, 0x400u);
		addMasksGroup(G, groups::PAIR_uBL, 0x08u, 0x800u);
		addMasksGroup(G, groups::PAIR_dFR, 0x10u, 0x100u);
		addMasksGroup(G, groups::PAIR_dFL, 0x20u, 0x200u);
		addMasksGroup(G, groups::PAIR_dBR, 0x40u, 0x400u);
		addMasksGroup(G, groups::PAIR_dBL, 0x80u, 0x800u);
		addMasksGroup(G, groups::PAIR_UfR, 0x01u, 0x004u);
		addMasksGroup(G, groups::PAIR_UfL, 0x02u, 0x008u);
		addMasksGroup(G, groups::PAIR_UbR, 0x04u, 0x004u);
		addMasksGroup(G, groups::PAIR_UbL, 0x08u, 0x008u);
		addMasksGroup(G, groups::PAIR_DfR, 0x10u, 0x040u);
		addMasksGroup(G, groups::PAIR_DfL, 0x20u, 0x080u);
		addMasksGroup(G, groups::PAIR_DbR, 0x40u, 0x040u);
		addMasksGroup(G, groups::PAIR_DbL, 0x80u, 0x080u);
		addMasksGroup(G, groups::PAIR_UFr, 0x01u, 0x001u);
		addMasksGroup(G, groups::PAIR_UFl, 0x02u, 0x001u);
		addMasksGroup(G, groups::PAIR_UBr, 0x04u, 0x002u);
		addMasksGroup(G, groups::PAIR_UBl, 0x08u, 0x002u);
		addMasksGroup(G, groups::PAIR_DFr, 0x10u, 0x010u);
		addMasksGroup(G, groups::PAIR_DFl, 0x20u, 0x010u);
		addMasksGroup(G, groups::PAIR_DBr, 0x40u, 0x020u);
		addMasksGroup(G, groups::PAIR_DBl, 0x80u, 0x020u);
		addMasksGroup(G, groups::LINE_UM, 0x00u, 0x003u);
		addMasksGroup(G, groups::LINE_US, 0x00u, 0x00Cu);
		addMasksGroup(G, groups::LINE_DM, 0x00u, 0x030u);
		addMasksGroup(G, groups::LINE_DS, 0x00u, 0x0C0u);
		addMasksGroup(G, groups::LINE_FE, 0x00u, 0x300u);
		addMasksGroup(G, groups::LINE_FM, 0x00u, 0x011u);
		addMasksGroup(G, groups::LINE_BE, 0x00u, 0xC00u);
		addMasksGroup(G, groups::LINE_BM, 0x00u, 0x022u);
		addMasksGroup(G, groups::LINE_RE, 0x00u, 0x500u);
		addMasksGroup(G, groups::LINE_RS, 0x00u, 0x044u);
		addMasksGroup(G, groups::LINE_LE, 0x00u, 0xA00u);
		addMasksGroup(G, groups::LINE_LS, 0x00u, 0x088u);
		addMasksGroup(G, groups::LINE_UF, 0x03u, 0x001u);
		addMasksGroup(G, groups::LINE_UB, 0x0Cu, 0x002u);
		addMasksGroup(G, groups::LINE_UR, 0x05u, 0x004u);
		addMasksGroup(G, groups::LINE_UL, 0x0Au, 0x008u);
		addMasksGroup(G, groups::LINE_DF, 0x30u, 0x010u);
		addMasksGroup(G, groups::LINE_DB, 0xC0u, 0x020u);
		addMasksGroup(G, groups::LINE_DR, 0x50u, 0x040u);
		addMasksGroup(G, groups::LINE_DL, 0xA0u, 0x080u);
		addMasksGroup(G, groups::LINE_FR, 0x11u, 0x100u);
		addMasksGroup(G, groups::LINE_FL, 0x22u, 0x200u);
		addMasksGroup(G, groups::LINE_BR, 0x44u, 0x400u);
		addMasksGroup(G, groups::LINE_BL, 0x88u, 0x800u);
		addMasksGroup(G, groups::ARROW_Df, 0x00u, 0x0D0u);
		addMasksGroup(G, groups::ARROW_Db, 0x00u, 0x0E0u);
		addMasksGroup(G, groups::ARROW_Dr, 0x00u, 0x070u);
		addMasksGroup(G, groups::ARROW_Dl, 0x00u, 0x0B0u);
		addMasksGroup(G, groups::BLOCK122_dFr, 0x10u, 0x110u);
		addMasksGroup(G, groups::BLOCK122_dFl, 0x20u, 0x210u);
		addMasksGroup(G, groups::BLOCK122_dBr, 0x40u, 0x420u);
		addMasksGroup(G, groups::BLOCK122_dBl, 0x80u, 0x820u);
		addMasksGroup(G, groups::BLOCK122_dfR, 0x10u, 0x140u);
		addMasksGroup(G, groups::BLOCK122_dfL, 0x20u, 0x280u);
		addMasksGroup(G, groups::BLOCK122_dbR, 0x40u, 0x440u);
		addMasksGroup(G, groups::BLOCK122_dbL, 0x80u, 0x880u);
		addMasksGroup(G, groups::BLOCK123_dF, 0x30u, 0x310u);
		addMasksGroup(G, groups::BLOCK123_dB, 0xC0u, 0xC20u);
		addMasksGroup(G, groups::BLOCK123_dR, 0x50u, 0x540u);
		addMasksGroup(G, groups::BLOCK123_dL, 0xA0u, 0xA80u);
		addMasksGroup(G, groups::BLOCK123_Df, 0x30u, 0x0D0u);
		addMasksGroup(G, groups::BLOCK123_Db, 0xC0u, 0x0E0u);
		addMasksGroup(G, groups::BLOCK123_Dr, 0x50u, 0x070u);
		addMasksGroup(G, groups::BLOCK123_Dl, 0xA0u, 0x0B0u);
		addMasksGroup(G, groups::BLOCK222_ufr, 0x01u, 0x105u);
		addMasksGroup(G, groups::BLOCK222_ufl, 0x02u, 0x209u);
		addMasksGroup(G, groups::BLOCK222_ubr, 0x04u, 0x406u);
		addMasksGroup(G, groups::BLOCK222_ubl, 0x08u, 0x80Au);
		addMasksGroup(G, groups::BLOCK222_dfr, 0x10u, 0x150u);
		addMasksGroup(G, groups::BLOCK222_dfl, 0x20u, 0x290u);
		addMasksGroup(G, groups::BLOCK222_dbr, 0x40u, 0x460u);
		addMasksGroup(G, groups::BLOCK222_dbl, 0x80u, 0x8A0u);
		addMasksGroup(G, groups::BLOCK223_uf, 0x03u, 0x30Du);
		addMasksGroup(G, groups::BLOCK223_ub, 0x0Cu, 0xC0Eu);
		addMasksGroup(G, groups::BLOCK223_df, 0x30u, 0x3D0u);
		addMasksGroup(G, groups::BLOCK223_db, 0xC0u, 0xCE0u);
		addMasksGroup(G, groups::BLOCK223_ur, 0x05u, 0x507u);
		addMasksGroup(G, groups::BLOCK223_ul, 0x0Au, 0xA0Bu);
		addMasksGroup(G, groups::BLOCK223_dr, 0x50u, 0x570u);
		addMasksGroup(G, groups::BLOCK223_dl, 0xA0u, 0xAB0u);
		addMasksGroup(G, groups::BLOCK223_fr, 0x11u, 0x155u);
		addMasksGroup(G, groups::BLOCK223_fl, 0x22u, 0x299u);
		addMasksGroup(G, groups::BLOCK223_br, 0x44u, 0x466u);
		addMasksGroup(G, groups::BLOCK223_bl, 0x88u, 0x8AAu);
		addMasksGroup(G, groups::ROUX_L6E, 0x00u, 0x03Fu);
		addMasksGroup(G, groups::BELT_E_FR, 0x00u, 0xE00u);
		addMasksGroup(G, groups::BELT_E_FL, 0x00u, 0xD00u);
		addMasksGroup(G, groups::BELT_E_BR, 0x00u, 0xB00u);
		addMasksGroup(G, groups::BELT_E_BL, 0x00u, 0x700u);

		return G;
	}

	// Gets a chars array with each stickers colors (array must have capacity for 54 chars + '\0')
	void cube::getStickerColors(char* const colors) const {
		if (colors == nullptr) return;
		u8 n = 0u;
		for (const center_slots s : centerSlotsAll) {
			switch (s) {
				case center_slots::W: colors[n] = 'W'; break;
				case center_slots::Y: colors[n] = 'Y'; break;
				case center_slots::G: colors[n] = 'G'; break;
				case center_slots::B: colors[n] = 'B'; break;
				case center_slots::R: colors[n] = 'R'; break;
				case center_slots::O: colors[n] = 'O'; break;
				default: colors[n] = '-'; break;
			}
			n++;
		}
		for (const corner_slots s : cornerSlotsAll) {
			char c1, c2, c3;
			switch (getCorner(s)) {
				case corners::WGR: c1 = 'W'; c2 = 'G'; c3 = 'R'; break;
				case corners::WGO: c1 = 'W'; c2 = 'G'; c3 = 'O'; break;
				case corners::WBR: c1 = 'W'; c2 = 'B'; c3 = 'R'; break;
				case corners::WBO: c1 = 'W'; c2 = 'B'; c3 = 'O'; break;
				case corners::YGR: c1 = 'Y'; c2 = 'G'; c3 = 'R'; break;
				case corners::YGO: c1 = 'Y'; c2 = 'G'; c3 = 'O'; break;
				case corners::YBR: c1 = 'Y'; c2 = 'B'; c3 = 'R'; break;
				case corners::YBO: c1 = 'Y'; c2 = 'B'; c3 = 'O'; break;
				default: c1 = '-'; c2 = '-'; c3 = '-'; break;
			}
			switch (getDirection(s)) {
				case CORNER_DIR_WY:
					if (isUnrelated(s)) { colors[n] = c1; colors[n + 1u] = c3; colors[n + 2u] = c2; }
					else { colors[n] = c1; colors[n + 1u] = c2; colors[n + 2u] = c3; }
					break;
				case CORNER_DIR_GB:
					if (isUnrelated(s)) { colors[n] = c2; colors[n + 1u] = c1; colors[n + 2u] = c3; }
					else { colors[n] = c3; colors[n + 1u] = c1; colors[n + 2u] = c2; }
					break;
				case CORNER_DIR_RO: 
					if (isUnrelated(s)) { colors[n] = c3; colors[n + 1u] = c2; colors[n + 2u] = c1; }
					else { colors[n] = c2; colors[n + 1u] = c3; colors[n + 2u] = c1; }
					break;
				default: colors[n] = '_'; colors[n + 1u] = '_'; colors[n + 2u] = '_'; break;
			}
			n += 3u;
		}
		for (const edge_slots s : edgeSlotsAll) {
			char c1, c2;
			switch (getEdge(s)) {
				case edges::WG: c1 = 'W'; c2 = 'G'; break;
				case edges::WB: c1 = 'W'; c2 = 'B'; break;
				case edges::WR: c1 = 'W'; c2 = 'R'; break;
				case edges::WO: c1 = 'W'; c2 = 'O'; break;
				case edges::YG: c1 = 'Y'; c2 = 'G'; break;
				case edges::YB: c1 = 'Y'; c2 = 'B'; break;
				case edges::YR: c1 = 'Y'; c2 = 'R'; break;
				case edges::YO: c1 = 'Y'; c2 = 'O'; break;
				case edges::GR: c1 = 'G'; c2 = 'R'; break;
				case edges::GO: c1 = 'G'; c2 = 'O'; break;
				case edges::BR: c1 = 'B'; c2 = 'R'; break;
				case edges::BO: c1 = 'B'; c2 = 'O'; break;
				default: c1 = '-'; c2 = '-'; break;
			}
			switch (getDirection(s)) {
				case EDGE_DIR_POS: colors[n] = c1; colors[n + 1u] = c2; break;
				case EDGE_DIR_NEG: colors[n] = c2; colors[n + 1u] = c1; break;
				default: colors[n] = '_'; colors[n + 1u] = '_'; break;
			}
			n += 2u;
		}
		colors[n] = '\0';
	}

	// Get corner slots list from a mask
	const std::vector<cube::corner_slots> cube::getCornerSlotsFromMask(const cube::typeMasks& m) {
		std::vector<cube::corner_slots> cs;
		if (m.cp & MASK_WGR) cs.push_back(corner_slots::WGR);
		if (m.cp & MASK_WGO) cs.push_back(corner_slots::WGO);
		if (m.cp & MASK_WBR) cs.push_back(corner_slots::WBR);
		if (m.cp & MASK_WBO) cs.push_back(corner_slots::WBO);
		if (m.cp & MASK_YGR) cs.push_back(corner_slots::YGR);
		if (m.cp & MASK_YGO) cs.push_back(corner_slots::YGO);
		if (m.cp & MASK_YBR) cs.push_back(corner_slots::YBR);
		if (m.cp & MASK_YBO) cs.push_back(corner_slots::YBO);
		return cs;
	}

	// Get edge slots list from a mask
	const std::vector<cube::edge_slots> cube::getEdgeSlotsFromMask(const cube::typeMasks& m) {
		std::vector<edge_slots> es;
		if (m.ep & MASK_WG) es.push_back(edge_slots::WG);
		if (m.ep & MASK_WB) es.push_back(edge_slots::WB);
		if (m.ep & MASK_WR) es.push_back(edge_slots::WR);
		if (m.ep & MASK_WO) es.push_back(edge_slots::WO);
		if (m.ep & MASK_YG) es.push_back(edge_slots::YG);
		if (m.ep & MASK_YB) es.push_back(edge_slots::YB);
		if (m.ep & MASK_YR) es.push_back(edge_slots::YR);
		if (m.ep & MASK_YO) es.push_back(edge_slots::YO);
		if (m.ep & MASK_GR) es.push_back(edge_slots::GR);
		if (m.ep & MASK_GO) es.push_back(edge_slots::GO);
		if (m.ep & MASK_BR) es.push_back(edge_slots::BR);
		if (m.ep & MASK_BO) es.push_back(edge_slots::BO);
		return es;
	}

	// Check if a corner slot and a edge slot are adjacents
	bool cube::adjacent(const corner_slots c, const edge_slots e) {
		switch (c) {
			case corner_slots::WGR: return e == edge_slots::WG || e == edge_slots::WR || e == edge_slots::GR;
			case corner_slots::WGO: return e == edge_slots::WG || e == edge_slots::WO || e == edge_slots::GO;
			case corner_slots::WBR: return e == edge_slots::WB || e == edge_slots::WR || e == edge_slots::BR;
			case corner_slots::WBO: return e == edge_slots::WB || e == edge_slots::WO || e == edge_slots::BO;
			case corner_slots::YGR: return e == edge_slots::YG || e == edge_slots::YR || e == edge_slots::GR;
			case corner_slots::YGO: return e == edge_slots::YG || e == edge_slots::YO || e == edge_slots::GO;
			case corner_slots::YBR: return e == edge_slots::YB || e == edge_slots::YR || e == edge_slots::BR;
			case corner_slots::YBO: return e == edge_slots::YB || e == edge_slots::YO || e == edge_slots::BO;
			default: return false;
		}
	}

	// Slots in the cube for centers
	cube::center_slots cube::getSlot(const centers c) const {
		if (getCenter(center_slots::W) == c) return center_slots::W;
		if (getCenter(center_slots::Y) == c) return center_slots::Y;
		if (getCenter(center_slots::G) == c) return center_slots::G;
		if (getCenter(center_slots::B) == c) return center_slots::B;
		if (getCenter(center_slots::R) == c) return center_slots::R;
		/*if (getCenter(center_slots::O) == c)*/ return center_slots::O;
	}

	// Slots in the cube for edges
	cube::edge_slots cube::getSlot(const edges e) const {
		if (getEdge(edge_slots::WG) == e) return edge_slots::WG;
		if (getEdge(edge_slots::WB) == e) return edge_slots::WB;
		if (getEdge(edge_slots::WR) == e) return edge_slots::WR;
		if (getEdge(edge_slots::WO) == e) return edge_slots::WO;
		if (getEdge(edge_slots::YG) == e) return edge_slots::YG;
		if (getEdge(edge_slots::YB) == e) return edge_slots::YB;
		if (getEdge(edge_slots::YR) == e) return edge_slots::YR;
		if (getEdge(edge_slots::YO) == e) return edge_slots::YO;
		if (getEdge(edge_slots::GR) == e) return edge_slots::GR;
		if (getEdge(edge_slots::GO) == e) return edge_slots::GO;
		if (getEdge(edge_slots::BR) == e) return edge_slots::BR;
		/*if (getEdge(edge_slots::BO) == e)*/ return edge_slots::BO;
	}

	// Slots in the cube for corners
	cube::corner_slots cube::getSlot(const corners c) const {
		if (getCorner(corner_slots::WGR) == c) return corner_slots::WGR;
		if (getCorner(corner_slots::WGO) == c) return corner_slots::WGO;
		if (getCorner(corner_slots::WBR) == c) return corner_slots::WBR;
		if (getCorner(corner_slots::WBO) == c) return corner_slots::WBO;
		if (getCorner(corner_slots::YGR) == c) return corner_slots::YGR;
		if (getCorner(corner_slots::YGO) == c) return corner_slots::YGO;
		if (getCorner(corner_slots::YBR) == c) return corner_slots::YBR;
		/*if (getCorner(corner_slots::YBO) == c)*/ return corner_slots::YBO;
	}
	
	// Gets the number of groups solved from the given vector
	uint cube::numSolved(const std::vector<groups>& gr) const {
		uint n = 0u;
		for (const auto g : gr) if (isSolved(g)) n++;
		return n;
	}

	// Checks if an algorithm keeps the same spin
	bool cube::sameSpin(const alg& a) {
		spins s = spins::WGR;
		const alg b = a.getDeveloped().getSimplified();
		for (size_t i = 0u; i < b.size(); i++)
			switch(b.at(i)) {
				case alg::steps::y: s = y(s); break;
				case alg::steps::yp: s = yp(s); break;
				case alg::steps::y2: s = y2(s); break;
				case alg::steps::z: s = z(s); break;
				case alg::steps::zp: s = zp(s); break;
				case alg::steps::z2: s = z2(s); break;
				case alg::steps::x: s = x(s); break;
				case alg::steps::xp: s = xp(s); break;
				case alg::steps::x2: s = x2(s); break;
				default: break;
			}
		return s == spins::WGR;
	}
	
	// Checks if an algorithm keeps the same face in the up position
	bool cube::sameUpFace(const alg& a) {
		spins s = spins::WGR;
		const alg b = a.getDeveloped().getSimplified();
		for (size_t i = 0u; i < b.size(); i++)
			switch(b.at(i)) {
				case alg::steps::y: s = y(s); break;
				case alg::steps::yp: s = yp(s); break;
				case alg::steps::y2: s = y2(s); break;
				case alg::steps::z: s = z(s); break;
				case alg::steps::zp: s = zp(s); break;
				case alg::steps::z2: s = z2(s); break;
				case alg::steps::x: s = x(s); break;
				case alg::steps::xp: s = xp(s); break;
				case alg::steps::x2: s = x2(s); break;
				default: break;
			}
		return s == spins::WGR || s ==  spins::WBO || s == spins::WRB || s == spins::WOG;
	}
}
