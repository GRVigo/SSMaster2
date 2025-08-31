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

#include "method.h"

#include <algorithm>

namespace cubeR {

	// Two rotations array for get a final spin from an inital spin [Start spin][Final spin][Rotations to pass from start to final spin]
	const std::array<std::array<method::rotPair, 24u>, 24u> method::spinsRotations = genSpinsRotations();
	const method::phases method::emptyPhase = phases(); // Empty algorithm definition

	const collection method::algsOLL = collection("data/OLL.xml"), 
					 method::algsPLL = collection("data/PLL.xml"),
					 method::algsZBLL = collection("data/ZBLL.xml"),
					 method::algs1LLL = collection("data/1LLL.xml"),
					 method::algsOCLL = collection("data/OCLL.xml"),
					 method::algsCOLL = collection("data/COLL.xml"),
					 method::algsEPLL = collection("data/EPLL.xml"),
					 method::algsCMLL = collection("data/CMLL.xml"),
					 method::algs2GLL = collection("data/2GLL.xml"),
                     method::algsEOLE = collection("data/EOLE.xml"), // Mehta algsets
                     method::algs6CO = collection("data/6CO.xml"),
                     method::algs6CP = collection("data/6CP.xml"),
                     method::algsL5EP = collection("data/L5EP.xml"),
                     method::algsAPDR = collection("data/APDR.xml"),
                     method::algsDCAL = collection("data/DCAL.xml"),
                     method::algsCDRLL = collection("data/CDRLL.xml"),
                     method::algsJTLE = collection("data/JTLE.xml"),
                     method::algsTDR = collection("data/TDR.xml"),
					 method::algsEODF = collection("data/EODF.xml"), // Nautilus algsets
                     method::algsNCLL = collection("data/NCLL.xml"),
                     method::algsNCOLL = collection("data/NCOLL.xml"),
                     method::algsTNCLL = collection("data/TNCLL.xml"),
                     method::algsL5E = collection("data/L5E.xml");

	  // Get a solve single sequence
    const method::phases& method::getSequence(const cube::spins s, const size_t n) const {
        return n < sequences[static_cast<uint>(s)].size() ? sequences[static_cast<uint>(s)][n] : method::emptyPhase;
    }

	// Generate rotation pairs to change between spins
	std::array<std::array<method::rotPair, 24u>, 24u> method::genSpinsRotations() {
		std::array<std::array<method::rotPair, 24u>, 24u> pairs;
		cube c;
		for (uint sp1 = 0u; sp1 < 24u; sp1++)
			for (uint sp2 = 0u; sp2 < 24u; sp2++) {
				if (sp1 == sp2) { 
					pairs[sp1][sp2] = rotPair { alg::steps::NONE, alg::steps::NONE };
					continue;
				}
				bool found = false;
				for (const auto r1 : alg::movsRots) {
					c.setSpin(static_cast<cube::spins>(sp1));
					c.apply(r1);
					if (c.getSpin() == static_cast<cube::spins>(sp2)) {
						pairs[sp1][sp2] = rotPair { r1, alg::steps::NONE };
						found = true;
						break;
					}
				}
				if (found) continue;
				for (const auto r1 : alg::movsRots)
					for (const auto r2 : alg::movsRots) {
						c.setSpin(static_cast<cube::spins>(sp1));
						c.apply(r1);
						c.apply(r2);
						if (c.getSpin() == static_cast<cube::spins>(sp2)) {
							pairs[sp1][sp2] = rotPair { r1, r2 };
							break;
						}
					}
			}
		return pairs;
	}

	// Get steps to go from a start spin to a final spin
	void method::getSpinsSteps(const cube::spins s1, const cube::spins s2, alg::steps& r1, alg::steps& r2) {
		r1 = spinsRotations[static_cast<uint>(s1)][static_cast<uint>(s2)].first;
		r2 = spinsRotations[static_cast<uint>(s1)][static_cast<uint>(s2)].second;
	}

    // Get the best algorithm from evaluation
    const alg& method::getBestAlg(const evaluation& e, const std::vector<alg>& s, const policies p) {
        size_t bestAlg;
        uint bestScore = 0u, score;				
        for (size_t nAlg = 0u; nAlg < s.size(); nAlg++) {
            score = rateAlg(e, s[nAlg], p);
            if (nAlg == 0u || score > bestScore) {
                bestScore = score;
                bestAlg = nAlg;
            }
        }
        return bestScore ? s[bestAlg] : alg::emptyAlg;
    }

	// Set the inspections based on the search spins and the number of inspections for each spin
    void method::setInspections(const std::vector<cube::spins>& searchSpins, const uint numInspections) {
        // Clear all sequences
        for (size_t nSpin = 0u; nSpin < sequences.size(); nSpin++) sequences[nSpin].clear();
        // Add inspections for search spins
        for (const auto spin : searchSpins) {
            // Get inspection algorithm for current spin
            alg::steps r1, r2;
            getSpinsSteps(cube::spins::WGR, spin, r1, r2);
            alg aInspection;
            if (alg::isRotation(r1)) aInspection.append(r1);
            if (alg::isRotation(r2)) aInspection.append(r2);
			// Add inspection as the first phase of the sequences 
            phases sequence;
			sequence.push_back(aInspection);
			for (uint ninsp = 0u; ninsp < numInspections; ninsp++)
				sequences[static_cast<uint>(spin)].push_back(sequence);
        }
    }
	
	// Corners permutation (begginers version)
    bool method::isYruRUCPBuilt(const cube& c) {
        if (!c.isSolved(cube::groups::LINE_DL)) return false; // Line for CP (1x1x3 block) must be solved
        // Get the corner positions
        const cube::corner_slots place1 = c.getSlot(cube::corner_racks::UFL), // Odd place / Couple 1
								 place2 = c.getSlot(cube::corner_racks::UBL), // Even place / Couple 1
								 place3 = c.getSlot(cube::corner_racks::UBR), // Odd place / Couple 2
								 place4 = c.getSlot(cube::corner_racks::UFR), // Even place / Couple 2
								 place5 = c.getSlot(cube::corner_racks::DFR), // Odd place / Couple 3
								 place6 = c.getSlot(cube::corner_racks::DBR); // Even place / Couple 3
		// Get the corners
        const cube::corners corner1 = static_cast<cube::corners>(place1),
							corner2 = static_cast<cube::corners>(place2),
							corner3 = static_cast<cube::corners>(place3),
							corner4 = static_cast<cube::corners>(place4),
							corner5 = static_cast<cube::corners>(place5),
							corner6 = static_cast<cube::corners>(place6);
        // Get the positions for each corner
        const cube::corner_slots placeForCorner1 = c.getSlot(corner1),
								 placeForCorner2 = c.getSlot(corner2),
								 placeForCorner3 = c.getSlot(corner3),
								 placeForCorner4 = c.getSlot(corner4),
								 placeForCorner5 = c.getSlot(corner5),
								 placeForCorner6 = c.getSlot(corner6);
        // Check if the corner 5 is in an odd place
        const bool corner5OddLocation = placeForCorner5 == place1 || placeForCorner5 == place3 || placeForCorner5 == place5;
        // Check if the corners 5 & 6 are in the same couple
        const bool corners5_6SameCouple = (placeForCorner5 == place1 && placeForCorner6 == place2) ||
										  (placeForCorner5 == place2 && placeForCorner6 == place1) ||
										  (placeForCorner5 == place3 && placeForCorner6 == place4) ||
										  (placeForCorner5 == place4 && placeForCorner6 == place3) ||
										  (placeForCorner5 == place5 && placeForCorner6 == place6) ||
										  (placeForCorner5 == place6 && placeForCorner6 == place5);
        // Check the parity for each corner (true = odd)
        const bool parityCorner1 = placeForCorner1 == place1 || placeForCorner1 == place3 || placeForCorner1 == place5,
                                   parityCorner2 = placeForCorner2 == place1 || placeForCorner2 == place3 || placeForCorner2 == place5,
                                   parityCorner3 = placeForCorner3 == place1 || placeForCorner3 == place3 || placeForCorner3 == place5,
                                   parityCorner4 = placeForCorner4 == place1 || placeForCorner4 == place3 || placeForCorner4 == place5,
                                   parityCorner5 = placeForCorner5 == place1 || placeForCorner5 == place3 || placeForCorner5 == place5,
                                   parityCorner6 = placeForCorner6 == place1 || placeForCorner6 == place3 || placeForCorner6 == place5;
        // Read the sequence or corners
        std::vector<cube::corners> sequence;
        if (corner5OddLocation) { // If Corner 5 is in an odd location, we will "read" the thread from UFL to DBR
            sequence.push_back(c.getCorner(place1));
            sequence.push_back(c.getCorner(place2));
            sequence.push_back(c.getCorner(place3));
            sequence.push_back(c.getCorner(place4));
            sequence.push_back(c.getCorner(place5));
            sequence.push_back(c.getCorner(place6));
        }
        else { // If corner 5 is in an even location, we will read from DBR to UFL
            sequence.push_back(c.getCorner(place6));
            sequence.push_back(c.getCorner(place5));
            sequence.push_back(c.getCorner(place4));
            sequence.push_back(c.getCorner(place3));
            sequence.push_back(c.getCorner(place2));
            sequence.push_back(c.getCorner(place1));
        }
        if (!corners5_6SameCouple) { // If corner 6 is in the couple of location of 5, do nothing.
            int placeCorner6Index = -1, placeForCorner6FriendIndex = -1, placeCorner5Index = -1, placeForCorner5FriendIndex = -1;
            // Get the index for corners 5 & 6
            for (size_t index = 0; index < sequence.size(); index++) {
                if (sequence[index] == corner5) placeCorner5Index = index;
                else if (sequence[index] == corner6) placeCorner6Index = index;
            }
            // Get the index for corner 5 friend
            if (placeCorner5Index % 2 == 0) placeForCorner5FriendIndex = placeCorner5Index + 1;
            else placeForCorner5FriendIndex = placeCorner5Index - 1;
            // Get the index for corner 6 friend
            if (placeCorner6Index % 2 == 0) placeForCorner6FriendIndex = placeCorner6Index + 1;
            else placeForCorner6FriendIndex = placeCorner6Index - 1;
            // The first swap is always done between "6" and "the friend of 5", so that now 5 and 6 are friends
            cube::corners buffer = sequence[placeCorner6Index];
            sequence[placeCorner6Index] = sequence[placeForCorner5FriendIndex];
            sequence[placeForCorner5FriendIndex] = buffer;
            // Second swap
            if (parityCorner5 == parityCorner6) {
                // Search the third corner with the same parity than corners 5 & 6
                int thirdCornerSameParityIndex = -1;
                if (parityCorner1 == parityCorner5) {
                    for (size_t index = 0u; index < sequence.size(); index++) {
                        if (sequence[index] == corner1) {
                            thirdCornerSameParityIndex = static_cast<int>(index);
                            break;
                        }
                    }
                }
                else if (parityCorner2 == parityCorner5) {
                    for (size_t index = 0u; index < sequence.size(); index++) {
                        if (sequence[index] == corner2) {
                            thirdCornerSameParityIndex = static_cast<int>(index);
                            break;
                        }
                    }
                }
                else if (parityCorner3 == parityCorner5) {
                    for (size_t index = 0; index < sequence.size(); index++) {
                        if (sequence[index] == corner3) {
                            thirdCornerSameParityIndex = static_cast<int>(index);
                            break;
                        }
                    }
                }
                else if (parityCorner4 == parityCorner5) {
                    for (size_t index = 0; index < sequence.size(); index++) {
                        if (sequence[index] == corner4) {
                            thirdCornerSameParityIndex = static_cast<int>(index);
                            break;
                        }
                    }
                }
                else return false; // Should not happend
                // If 5 and 6 initially have the same parity, swap the third corner with the same parity with the friend of 6
                cube::corners buffer = sequence[placeForCorner6FriendIndex];
                sequence[placeForCorner6FriendIndex] = sequence[thirdCornerSameParityIndex];
                sequence[thirdCornerSameParityIndex] = buffer;
            }
            else { // ParityCorner5 != ParityCorner6
                // Get the indexes for the third couple or corners
                int thirdCoupleCorner1Index = -1, thirdCoupleCorner2Index = -1;
                for (int index = 0; index < static_cast<int>(sequence.size()); index++) {
                    if (index != placeCorner5Index && index != placeForCorner5FriendIndex &&
                        index != placeCorner6Index && index != placeForCorner6FriendIndex) {
                        thirdCoupleCorner1Index = index;
                        break;
                    }
                }
                for (int index = 0; index < static_cast<int>(sequence.size()); index++) {
                    if (index != placeCorner5Index && index != placeForCorner5FriendIndex &&
                        index != placeCorner6Index && index != placeForCorner6FriendIndex && index != thirdCoupleCorner1Index) {
                        thirdCoupleCorner2Index = index;
                        break;
                    }
                }
                // Swap the third pair of friends (i.e. the pair of friends that neither 5 nor 6 is a part of) with each other.
                cube::corners buffer = sequence[thirdCoupleCorner1Index];
                sequence[thirdCoupleCorner1Index] = sequence[thirdCoupleCorner2Index];
                sequence[thirdCoupleCorner2Index] = buffer;
            }
        }
        // Remove from the sequence corners 5 & 6
        std::vector<cube::corners> seq4;
        for (int index = 0; index < static_cast<int>(sequence.size()); index++)
            if (sequence[index] != corner5 && sequence[index] != corner6) seq4.push_back(sequence[index]);
        // Get the index for corner 4
        int corner4Index = -1;
        for (int index = 0; index < static_cast<int>(seq4.size()); index++)
            if (seq4[index] == corner4) {
                corner4Index = index;
                break;
            }
        // Check if, in the sequence, the two corners next to corner 4 (cyclic) are corners 1 & 2
        switch (corner4Index) {
        case 0: return seq4[1] == corner1 && seq4[2] == corner2;
        case 1: return seq4[2] == corner1 && seq4[3] == corner2;
        case 2: return seq4[3] == corner1 && seq4[0] == corner2;
        case 3: return seq4[0] == corner1 && seq4[1] == corner2;
        default: return false;
        }
    }

	// Initial phase search, solve the first group of pieces for all search spins
    double method::phaseInitial(const cube::groups solveGroup, const cube::groups orientGroup, const size_t d, const int t) {	
        const auto time_start = std::chrono::system_clock::now();

		const size_t depth = d < 4u ? 4u : d > 10u ? 10u : d;

		search::unit rootUnit(search::sequenceTypes::TRIPLE),
					 singleUnit(search::sequenceTypes::SINGLE);
	
		const std::vector<alg::steps> vecSingle(alg::movsSingle.begin(), alg::movsSingle.end());
		rootUnit.setMainSteps(vecSingle);
		singleUnit.setMainSteps(vecSingle);

		search::level rootLevel(false), singleLevel(true);
		rootLevel.add(rootUnit);
		singleLevel.add(singleUnit);

		const cube c(scramble);
		search s(c);
		for (uint nSpin = 0u; nSpin < 24u; nSpin++) {
			if (sequences[nSpin].empty()) continue;
			s.addOptionSolves(solveGroup, static_cast<cube::spins>(nSpin));
			if (orientGroup != cube::groups::NONE) s.addMandatoryOrient(orientGroup, static_cast<cube::spins>(nSpin));
		}
		for (size_t l = 0u; l < 3u; l++) s.addLevel(singleLevel);
		s.runPool(t); // Search first three levels (very fast, only three movements)
		s.clearLevels();
		s.addLevel(rootLevel); // First level for root branches algorithms (triple)
		for (size_t l = 3u; l < depth; l++) s.addLevel(singleLevel); 
		s.runPool(t); // Levels with more branches distributed among threads
        distributeInitialPhase(s.getSolves(), policies::BEST);
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Distribute initial phase solves among sequences
    void method::distributeInitialPhase(const std::vector<alg>& solves, const policies p) {
		const cube cbase(scramble);
        std::vector<std::pair<alg, uint>> scoredSolves;
        for (uint nSpin = 0u; nSpin < 24u; nSpin++) {
            if (sequences[nSpin].empty()) continue;
            scoredSolves.clear();
			alg::steps r1, r2;
            getSpinsSteps(cube::spins::WGR, static_cast<cube::spins>(nSpin), r1, r2);
            for (const alg& a : solves) {
                // Adapt solve algorithm to current spin
				const alg solve = a.getRotated(r1).getRotated(r2);
                cube c = cbase;
                if (r1 != alg::steps::NONE) c.apply(r1);
				if (r2 != alg::steps::NONE) c.apply(r2);
				c.apply(solve);
                uint score;
                switch (currentMethod) {
                    case methods::CFOP: 
                    case methods::CF_1LLL: 
                    case methods::CF_EO_ZBLL: 
                    case methods::CF_EO_OCLL_PLL: 
                    case methods::CF_EO_COLL_EPLL: score = rateCross(eval, c, solve, p); break;
                    case methods::ROUX_CMLL_L6E3L: 
                    case methods::ROUX_CMLL_L6E1L: 
                    case methods::ROUX_COLL_L6E3L: 
                    case methods::ROUX_COLL_L6E1L: 
					case methods::LEOR_A_ZBLL: 
                    case methods::LEOR_A_OCLL_PLL: 
                    case methods::LEOR_A_COLL_EPLL: score = rateRouxFB(eval, c, solve, p); break;
                    case methods::PETRUS_ZBLL: 
                    case methods::PETRUS_OCLL_PLL: 
                    case methods::PETRUS_COLL_EPLL:
					case methods::LEOR_B_ZBLL: 
                    case methods::LEOR_B_OCLL_PLL: 
                    case methods::LEOR_B_COLL_EPLL: score = ratePetrusFB(eval, c, solve, p); break;
                    case methods::ZZ_ZBLL: 
                    case methods::ZZ_OCLL_PLL: 
					case methods::ZZ_COLL_EPLL: score = rateZZEOX(eval, c, solve, p); break;
                    case methods::CEOR_YRURU_CPLINE: score = rateCEORCPLine(eval, c, solve, p); break;
                    case methods::CEOR_YRURU_NOCPLINE: score = rateCEORCPLine_NoCP(eval, c, solve, p); break;
                    case methods::MEHTA_TDR_ZBLL:
                    case methods::MEHTA_TDR_OCLL_PLL:
                    case methods::MEHTA_TDR_COLL_EPLL:
                    case methods::MEHTA_6CO_6CP_L5EP:
                    case methods::MEHTA_6CO_APDR_PLL:
                    case methods::MEHTA_DCAL_CDRLL_L5EP:
                    case methods::MEHTA_DCAL_JTLE_PLL: score = rateMehtaFB(eval, c, solve, p); break;
					case methods::NAUTILUS_ZBLL:
                    case methods::NAUTILUS_OCLL_PLL:
                    case methods::NAUTILUS_COLL_EPLL:
                    case methods::NAUTILUS_NCLL_L5E:
                    case methods::NAUTILUS_NCOLL_L5E:
                    case methods::NAUTILUS_TNCLL_L5E: score = rateNautilusFB(eval, c, solve, p); break;
                    default: score = rateAlg(eval, solve, p); break; // Rate only solve algorithm
                }
                if (score) scoredSolves.push_back(std::pair<alg, uint> { solve, score });
			}
            std::sort(scoredSolves.begin(), scoredSolves.end(), [](auto a, auto b) { return a.second > b.second; });
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                if (nSeq < scoredSolves.size()) sequences[nSpin][nSeq].push_back(scoredSolves[nSeq].first);
                else sequences[nSpin][nSeq].push_back(alg::emptyAlg);
            }
		}
    }

	// Search for multiple groups without defined order and number of groups to solve (0 means all groups)
	double method::phaseMultiple(const std::vector<cube::groups>& g, const std::vector<cube::groups>& m, const size_t n, const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

		search::unit unitSingleU(search::sequenceTypes::SINGLE);
		unitSingleU.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::Up, alg::steps::U2});

		search::unit unitSingleAll(search::sequenceTypes::SINGLE);
		unitSingleAll.setMainSteps(std::vector<alg::steps>(alg::movsSingle.begin(), alg::movsSingle.end()));

		search::unit unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE);
		unitConjugate.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::Up, alg::steps::U2 });
		unitConjugate.setAuxSteps(std::vector<alg::steps> { alg::steps::F, alg::steps::Fp, alg::steps::B, alg::steps::Bp, 
															alg::steps::R, alg::steps::Rp, alg::steps::L, alg::steps::Lp });

		search::unit unitPetrusSingle(search::sequenceTypes::SINGLE);
		unitPetrusSingle.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                                alg::steps::R, alg::steps::R2, alg::steps::Rp });

		search::unit unitZZLine(search::sequenceTypes::CONJUGATE_SINGLE);
		unitZZLine.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::Up, alg::steps::U2});
		unitZZLine.setAuxSteps(std::vector<alg::steps> { alg::steps::R, alg::steps::Rp, alg::steps::R2, 
                                                         alg::steps::L, alg::steps::Lp, alg::steps::L2 });

		search::unit unitZZCross(search::sequenceTypes::CONJUGATE_SINGLE);
		unitZZCross.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::Up, alg::steps::U2});
		unitZZCross.setAuxSteps(std::vector<alg::steps> { alg::steps::R, alg::steps::Rp, alg::steps::L, alg::steps::Lp });

		search::level levelStandard(true), levelFinal(true), levelAll(true), levelPetrus(true),
					  levelZZLine(true), levelZZLineFinal(true), levelZZCross(true), levelZZCrossFinal(true);

		levelStandard.add(unitSingleU);
		levelStandard.add(unitConjugate);

		levelFinal.add(unitConjugate);

		levelAll.add(unitSingleAll);

		levelPetrus.add(unitPetrusSingle);

		levelZZLine.add(unitSingleU);
		levelZZLine.add(unitZZLine);
		levelZZLineFinal.add(unitZZLine);

		levelZZCross.add(unitSingleU);
		levelZZCross.add(unitZZCross);
		levelZZCrossFinal.add(unitZZCross);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++) {
			bool groupFound = false; // Group found flag
			for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
				// Check mandatory solved groups (must be already solved)
				cube c(scramble);
				for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				bool flagMandatoryCheck = false;
				for (const auto mg : m) if (!c.isSolved(mg)) { flagMandatoryCheck = true; break; }
				if (flagMandatoryCheck) continue; // No solve in this phase
				// Select group of pieces to solve, and mandatory groups
				std::vector<cube::groups> gs, ms;
				if (currentMethod == methods::ZZ_ZBLL || currentMethod == methods::ZZ_OCLL_PLL || currentMethod == methods::ZZ_COLL_EPLL) {
					if (!c.isSolvedEO()) continue;  // Not valid solve
					if (c.isSolved(cube::groups::CROSS_D)) {
						gs = std::vector<cube::groups> { cube::groups::PAIR_dFR, cube::groups::PAIR_dBR, 
                                                         cube::groups::PAIR_dFL, cube::groups::PAIR_dBL };
						ms = std::vector<cube::groups> { cube::groups::CROSS_D };
					}
					else if (c.isSolved(cube::groups::LINE_DM)) {
						gs = std::vector<cube::groups> { cube::groups::BLOCK122_dfR, cube::groups::BLOCK122_dbR, 
                                                         cube::groups::BLOCK122_dfL, cube::groups::BLOCK122_dbL };
						ms = std::vector<cube::groups> { cube::groups::LINE_DM };
					}
					else continue; // Not valid solve
				}
				else { gs = g; ms = m; } // Use given groups if not ZZ selected
				do {
					c.reset();
					c.apply(scramble);
					for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
					// Check which groups are already solved
					std::vector<bool> flagSolvedGroups;
					for (const auto gr : gs) flagSolvedGroups.push_back(c.isSolved(gr));
					// Check if all groups are solved
		            const size_t maxGroups = ((n == 0u) || (n > gs.size())) ? gs.size() : n;
					uint numGroupsSolved = 0u;
					for (const auto flag : flagSolvedGroups) if (flag) numGroupsSolved++;
					if (numGroupsSolved >= maxGroups) break;
					search s(c);
					// Add needed search levels and mandatory groups in function of method
					switch (currentMethod) {
                        case methods::CFOP:
                        case methods::CF_1LLL:
                        case methods::CF_EO_ZBLL:
                        case methods::CF_EO_OCLL_PLL:
                        case methods::CF_EO_COLL_EPLL:
                            for (int l = 0; l < 4; l++) s.addLevel(levelStandard);
                            s.addLevel(levelFinal);
                            break;

                        case methods::PETRUS_ZBLL:
                        case methods::PETRUS_OCLL_PLL:
                        case methods::PETRUS_COLL_EPLL:
                            for (int l = 0; l < 10; l++) s.addLevel(levelPetrus);
                            break;

                        case methods::ZZ_ZBLL:
                        case methods::ZZ_OCLL_PLL:
                        case methods::ZZ_COLL_EPLL:
                            if (c.isSolved(cube::groups::CROSS_D)) {
                                for (int l = 0; l < 5; l++) s.addLevel(levelZZCross);
                                s.addLevel(levelZZCrossFinal);
                            }
                            else { // if (c.isSolved(cube::groups::LINE_DM))
                                for (int l = 0; l < 5; l++) s.addLevel(levelZZLine);
                                s.addLevel(levelZZLineFinal);
                            }
                            break;

                        default: return 0.0; // Not valid method for multiple search
					}
					for (const auto mr : ms) s.addMandatorySolves(mr, c.getSpin());
					for (uint nGroup = 0u; nGroup < gs.size(); nGroup++) {
						if (flagSolvedGroups[nGroup]) s.addMandatorySolves(gs[nGroup], c.getSpin());
						else s.addOptionSolves(gs[nGroup], c.getSpin());
					}
					s.runPool(t);
					const std::vector<alg> solves = s.getSolves();
					alg bestSolve;
					uint bestScore = 0u;
					for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
						cube cBest = c;
						cBest.apply(solves[nSolve]);
						uint score = rateAlg(eval, solves[nSolve], p);
						score += rateF2LPair(cBest, cube::groups::PAIR_dFR, p);
						score += rateF2LPair(cBest, cube::groups::PAIR_dFL, p);
						score += rateF2LPair(cBest, cube::groups::PAIR_dBR, p);
						score += rateF2LPair(cBest, cube::groups::PAIR_dBL, p);
						if (nSolve == 0u || score > bestScore) {
							bestScore = score;
							bestSolve = solves[nSolve];
						}
					}
					if (bestScore) {
						c.apply(bestSolve);
						groupFound = false;
						for (uint nGroup = 0u; nGroup < gs.size(); nGroup++) {
							if (!flagSolvedGroups[nGroup] && c.isSolved(gs[nGroup])) {
								sequences[nSpin][nSeq].push_back(bestSolve);
								groupFound = true;
								break;
							}
						}
					}
				} while (groupFound);
			}
		}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

	// Search to complete F2L (if needed) and last layer edges orientation
    double method::phaseEOLL(const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        search::unit unitSingleAll(search::sequenceTypes::SINGLE);
		unitSingleAll.setMainSteps(std::vector<alg::steps>(alg::movsSingle.begin(), alg::movsSingle.end()));

		search::unit unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE);
		unitConjugate.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::Up, alg::steps::U2 });
		unitConjugate.setAuxSteps(std::vector<alg::steps> { alg::steps::F, alg::steps::Fp, alg::steps::B, alg::steps::Bp, 
															alg::steps::R, alg::steps::Rp, alg::steps::L, alg::steps::Lp });

        search::level levelStandard(true), levelFinal(true);
        levelStandard.add(unitSingleAll);
        levelStandard.add(unitConjugate);
        levelFinal.add(unitSingleAll);

        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
                if (!c.isSolved(cube::groups::CROSS_D) || (c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U))) continue;

                search s(c, search::policies::SHORT);
                s.addMandatorySolves(cube::groups::F2L_d, c.getSpin());
                s.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
                for (int l = 0; l < 5; l++) s.addLevel(levelStandard);
                s.addLevel(levelFinal);

                s.runPool(t);

                const std::vector<alg> solves = s.getSolves();
				alg bestSolve;
				uint bestScore = 0u, score;

				for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
					score = rateAlg(eval, solves[nSolve], p);
					if (nSolve == 0u || score > bestScore) {
						bestScore = score;
						bestSolve = solves[nSolve];
					}
				}
				if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
            }
        
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }

	// Search Roux 1x2x3 second block using moves that respect the first block
	double method::phaseRouxSB(const size_t d, const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        const size_t depth = d < 4u ? 4u : d > 10u ? 10u : d;
		
        search::unit unitSingle1(search::sequenceTypes::SINGLE), unitSingle2(search::sequenceTypes::SINGLE),
					 unitConjugate1(search::sequenceTypes::CONJUGATE_SINGLE), unitConjugate2(search::sequenceTypes::CONJUGATE_SINGLE);
						   
		unitSingle1.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up, alg::steps::R, alg::steps::R2, alg::steps::Rp, 
														   alg::steps::M, alg::steps::M2, alg::steps::Mp, alg::steps::r, alg::steps::rp });
		
		unitSingle2.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up });
		
		unitConjugate1.setMainSteps(std::vector<alg::steps> { alg::steps::R, alg::steps::R2, alg::steps::Rp });
		unitConjugate1.setAuxSteps(std::vector<alg::steps> { alg::steps::F, alg::steps::Bp });
		
		unitConjugate2.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up });
		unitConjugate2.setAuxSteps(std::vector<alg::steps> { alg::steps::F, alg::steps::Fp, alg::steps::B, alg::steps::Bp, alg::steps::R, alg::steps::Rp, alg::steps::L, alg::steps::Lp });
		
		search::level levelStandard1(true);
        levelStandard1.add(unitSingle1);
        levelStandard1.add(unitConjugate1);
		
		search::level levelStandard2(true);
        levelStandard2.add(unitSingle2);
        levelStandard2.add(unitConjugate2);
		
		search::level levelFinal2(true);
        levelFinal2.add(unitSingle2);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK123_dL) || c.isSolved(cube::groups::BLOCK123_dR)) continue;
				
				// First search for full second block, or, at least, one square
				if (!c.isSolved(cube::groups::BLOCK122_dfR) && !c.isSolved(cube::groups::BLOCK122_dbR)) { 
					search s(c);
					s.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin()); // First block
					s.addOptionSolves(cube::groups::BLOCK122_dfR, c.getSpin()); // Second block square 1
					s.addOptionSolves(cube::groups::BLOCK122_dbR, c.getSpin()); // Second block square 2
					for (size_t l = 0u; l < depth; l++) s.addLevel(levelStandard1); // Add needed search levels

					s.runPool(t);

					const std::vector<alg> solves = s.getSolves();
					alg bestSolve;
					uint bestScore = 0u, score;				
					for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
						cube cRoux = c;
						cRoux.apply(solves[nSolve]);
						score = rateRouxFB(eval, cRoux, solves[nSolve], p);
						if (nSolve == 0u || score > bestScore) {
							bestScore = score;
							bestSolve = solves[nSolve];
						}
					}
					if (bestScore) {
						sequences[nSpin][nSeq].push_back(bestSolve);
						c.apply(bestSolve);
					}
				}
				
				// Second search for full second block, if wasn't found in first search
				if (!c.isSolved(cube::groups::BLOCK123_dL) || c.isSolved(cube::groups::BLOCK123_dR)) continue;
				
				if (c.isSolved(cube::groups::BLOCK122_dfR) || c.isSolved(cube::groups::BLOCK122_dbR)) {
					search s(c);
					s.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin()); // First block
					s.addMandatorySolves(cube::groups::BLOCK123_dR, c.getSpin()); // Second block
					for (size_t l = 0u; l < depth; l++) s.addLevel(levelStandard2);
					s.addLevel(levelFinal2);
					
					s.runPool(t);

					const std::vector<alg> solves = s.getSolves();
					alg bestSolve;
					uint bestScore = 0u, score;				
					for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
						cube cRoux = c;
						cRoux.apply(solves[nSolve]);
						score = rateRouxSB(eval, cRoux, solves[nSolve], p);
						if (nSolve == 0u || score > bestScore) {
							bestScore = score;
							bestSolve = solves[nSolve];
						}
					}
					if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
				}
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Search the Roux last six edges with U & M layer movements
    double method::phaseRouxL6E(const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        // First level is extended in the search to improve the multithreading
        search::unit unitRoot(search::sequenceTypes::TRIPLE),
					 unitSingle(search::sequenceTypes::SINGLE);
					 
		unitRoot.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                        alg::steps::M, alg::steps::M2, alg::steps::Mp });
		unitSingle.setMainSteps(std::vector<alg::steps> { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                          alg::steps::M, alg::steps::M2, alg::steps::Mp });

        search::level levelRoot(false), levelSingle(true);
        levelRoot.add(unitRoot);
        levelSingle.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isSolved(cube::groups::BLOCK123_dR) || 
                    !c.isOriented(cube::groups::CORNERS_U) || c.isSolved()) continue;

				// Search for last six edges in 3 movements (very fast, uncommon but possible)
				search s0(c, search::policies::SHORT);
				s0.addMandatorySolves(cube::groups::ALL); // Search the full cube
				s0.addLevel(levelSingle);
				s0.addLevel(levelSingle);
				s0.addLevel(levelSingle);
				s0.runPool(t);
                if (!s0.empty()) {
					sequences[nSpin][nSeq].push_back(getBestAlg(eval, s0.getSolves(), p));
					continue; // L6E solve in three movements found
				}

                if (currentMethod == methods::ROUX_CMLL_L6E3L || currentMethod == methods::ROUX_COLL_L6E3L) {
                    // Search the last six edges oriented
                    if (!c.isOriented(cube::groups::EDGES)) {
                        search s1(c, search::policies::SHORT);
                        s1.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin());
                        s1.addMandatorySolves(cube::groups::BLOCK123_dR, c.getSpin());
                        s1.addMandatorySolves(cube::groups::CORNERS_U, c.getSpin());
                        s1.addMandatoryOrient(cube::groups::ROUX_L6E, c.getSpin());
                        s1.addLevel(levelRoot); // Levels for three steps -TRIPLE- root algorithms
                        for (int l = 3; l < 10; l++) s1.addLevel(levelSingle); // Levels 4 to 10
                        s1.runPool(t);
                        const alg a = getBestAlg(eval, s1.getSolves(), p);
                        sequences[nSpin][nSeq].push_back(a);
                        c.apply(a);
                    }

                    // Search the UR & UL edges
                    if (c.isOriented(cube::groups::EDGES) && !c.isSolved(cube::groups::LINE_US)) {
                        search s2(c, search::policies::SHORT);
                        s2.addMandatorySolves(cube::groups::LAYER_L, c.getSpin());
                        s2.addMandatorySolves(cube::groups::LAYER_R, c.getSpin());
                        s2.addMandatoryOrient(cube::groups::LAYER_M, c.getSpin());
                        s2.addLevel(levelRoot); // Levels for three steps -TRIPLE- root algorithms
                        for (int l = 3; l < 12; l++) s2.addLevel(levelSingle); // Levels 4 to 12
                        s2.runPool(t);
                        const alg a = getBestAlg(eval, s2.getSolves(), p);
                        sequences[nSpin][nSeq].push_back(a);
                        c.apply(a);
                    }
                }

				// Full search for last six edges
                search s3(c, search::policies::SHORT);
				s3.addMandatorySolves(cube::groups::ALL); // Search the full cube
				s3.addLevel(levelRoot); // Levels for three steps -TRIPLE- root algorithms
				for (int l = 3; l < 15; l++) s3.addLevel(levelSingle); // Levels 4 to 15
				s3.runPool(t);
                sequences[nSpin][nSeq].push_back(getBestAlg(eval, s3.getSolves(), p));
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }

    // Search the best Petrus expanded block solve algorithm
    double method::phasePetrusExpandedBlock(const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        search::unit unitRoot(search::sequenceTypes::DOUBLE),
				     unitSingle(search::sequenceTypes::SINGLE);

        static const std::vector<alg::steps> stepsEB = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                         alg::steps::R, alg::steps::R2, alg::steps::Rp, 
                                                         alg::steps::F, alg::steps::F2, alg::steps::Fp };
        unitRoot.setMainSteps(stepsEB);
        unitSingle.setMainSteps(stepsEB);

		search::level levelRoot(false), levelSingle(true);
		levelRoot.add(unitRoot);
        levelSingle.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
                if (!c.isSolved(cube::groups::BLOCK222_dbl) || c.isSolved(cube::groups::BLOCK223_dl)) continue;
				// Search for expanded block
                search s(c, search::policies::SHORT);
				s.addMandatorySolves(cube::groups::BLOCK223_dl, c.getSpin());
				s.addLevel(levelRoot);
                for (int l = 1; l < 8; l++) s.addLevel(levelSingle); 
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cPetrus = c;
                    cPetrus.apply(solves[nSolve]);
                    score = ratePetrusEB(eval, cPetrus, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Orientate the other edges outside the block and solve the edge in DR position
    double method::phasePetrusEODR(const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        search::unit unitSingle(search::sequenceTypes::SINGLE),
					 unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE);

        static const std::vector<alg::steps> stepsR = { alg::steps::R, alg::steps::R2, alg::steps::Rp },
                                             stepsUR = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                         alg::steps::R, alg::steps::R2, alg::steps::Rp },
                                             stepsOR_R = { alg::steps::F, alg::steps::S, alg::steps::Bp, 
                                                           alg::steps::f, alg::steps::bp };
        unitSingle.setMainSteps(stepsUR);
        unitConjugate.setMainSteps(stepsR);
        unitConjugate.setAuxSteps(stepsOR_R);
                            
        search::level levelStandard(true);
		levelStandard.add(unitSingle);
		levelStandard.add(unitConjugate);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
                if (!c.isSolved(cube::groups::BLOCK223_dl) || (c.isSolved(cube::groups::DR) && c.isOriented(cube::groups::EDGES))) continue;
				// Search for edges orientation and DR edge
                search s(c, search::policies::SHORT);
				s.addMandatorySolves(cube::groups::BLOCK223_dl, c.getSpin());
				s.addMandatorySolves(cube::groups::DR, c.getSpin());
				s.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
				s.addMandatoryOrient(cube::groups::LINE_RE, c.getSpin());
				for (int l = 0; l < 5; l++) s.addLevel(levelStandard); // Add needed search levels
                s.runPool(t);
                const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cPetrus = c;
                    cPetrus.apply(solves[nSolve]);
                    score = ratePetrusF2L(eval, cPetrus, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Orient all edges while simultaneously solving DF and DB (LEOR)
	double method::phaseEOStripe(const size_t d, const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

		const size_t depth = d < 4u ? 4u : d > 7u ? 7u : d;
        
        search::unit unitSingle(search::sequenceTypes::SINGLE),
					 unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE);

		static const std::vector<alg::steps> stepsSingle = { alg::steps::U, alg::steps::U2, alg::steps::Up, alg::steps::R, alg::steps::R2, alg::steps::Rp, 
							 								 alg::steps::M, alg::steps::M2, alg::steps::Mp, alg::steps::r, alg::steps::r2, alg::steps::rp },
											 stepsR = { alg::steps::R, alg::steps::R2, alg::steps::Rp },
											 stepsFBp = { alg::steps::F, alg::steps::Bp };
		unitSingle.setMainSteps(stepsSingle);
		unitConjugate.setMainSteps(stepsR);
		unitConjugate.setAuxSteps(stepsFBp);
		
		search::level levelStandard(true);
        levelStandard.add(unitSingle);
		levelStandard.add(unitConjugate);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK222_dbl) && !c.isSolved(cube::groups::BLOCK123_dL)) continue;
                search s(c, search::policies::SHORT); // Search for edges orientation
				s.addMandatorySolves(cube::groups::BLOCK223_dl, c.getSpin());
				s.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
				s.addMandatoryOrient(cube::groups::LINE_RE, c.getSpin());
				for (size_t l = 0u; l < depth; l++) s.addLevel(levelStandard); // Add needed search levels
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cLEOR = c;
                    cLEOR.apply(solves[nSolve]);
                    score = rateLEOREOStripe(eval, cLEOR, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Solve the FL pairs (LEOR-B)
	double method::phaseFLPair(const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

        search::unit unitRoot(search::sequenceTypes::DOUBLE),
					 unitSingle(search::sequenceTypes::SINGLE);

		static const std::vector<alg::steps> stepsEB = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
														 alg::steps::R, alg::steps::R2, alg::steps::Rp,
														 alg::steps::F, alg::steps::F2, alg::steps::Fp };
		unitRoot.setMainSteps(stepsEB);
		unitSingle.setMainSteps(stepsEB);
		
		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitRoot);
		levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK222_dbl) || c.isSolved(cube::groups::PAIR_dFL)) continue; // dFL pair already solved or not block solved
                search s(c, search::policies::SHORT); // Search for dFL pair
				s.addMandatorySolves(cube::groups::BLOCK222_dbl, c.getSpin());
				s.addMandatorySolves(cube::groups::PAIR_dFL, c.getSpin());
				// Add needed search levels
				s.addLevel(levelRoot);
				for (int l = 2; l < 8; l++) s.addLevel(levelStandard); 
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cLEOR = c;
                    cLEOR.apply(solves[nSolve]);
                    score = rateLEORFLPair(eval, cLEOR, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// F2L complete search with edges previously oriented (LEOR)
    double method::phaseLEORF2L(const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

        search::unit unitDouble(search::sequenceTypes::DOUBLE),
		             unitSingle(search::sequenceTypes::SINGLE);

		static const std::vector<alg::steps> stepsUR = { alg::steps::U, alg::steps::U2, alg::steps::Up, alg::steps::R, alg::steps::R2, alg::steps::Rp };
		
		unitDouble.setMainSteps(stepsUR);
		unitSingle.setMainSteps(stepsUR);
		
		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitDouble);
        levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				
				if ((!c.isSolved(cube::groups::BLOCK222_dbl) && !c.isSolved(cube::groups::BLOCK123_dL)) || 
					(c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U))) continue; // Second block already solved
				search s(c, search::policies::SHORT); // Search for F2L
				s.addMandatorySolves(cube::groups::F2L_d, c.getSpin());
				s.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
                // Add needed search levels
				s.addLevel(levelRoot);
				for (int l = 2; l < 13; l++) s.addLevel(levelStandard); 
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    score = rateAlg(eval, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Search the best YruRU CP solve algorithm
	double method::phaseYruRUCP(const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();
		
		search::unit unitRoot(search::sequenceTypes::DOUBLE), unitSingle(search::sequenceTypes::SINGLE);
        
		const std::vector<alg::steps> stepsSingle = { alg::steps::U, alg::steps::U2, alg::steps::Up, alg::steps::D, alg::steps::D2, alg::steps::Dp,
		                     						  alg::steps::F, alg::steps::F2, alg::steps::Fp, alg::steps::B, alg::steps::B2, alg::steps::Bp,
		                     						  alg::steps::R, alg::steps::R2, alg::steps::Rp, alg::steps::L, alg::steps::L2, alg::steps::Lp };
		unitRoot.setMainSteps(stepsSingle);
		unitSingle.setMainSteps(stepsSingle);
		
        search::level levelRoot(false), levelSingle(true);
        levelRoot.add(unitRoot);
        levelSingle.add(unitSingle);
		
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
                if (!c.isSolved(cube::groups::LINE_DL) || isYruRUCPBuilt(c)) continue;
                search s(c);
                s.addMandatorySolves(cube::groups::LINE_DL, c.getSpin());
				s.addLevel(levelRoot);
				for (int l = 2; l < 4; l++) s.addLevel(levelSingle); // Add single levels to complete depth
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cCEOR = c;
                    cCEOR.apply(solves[nSolve]);
                    score = rateCEORCPLine(eval, cCEOR, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}

    // Search the best YruRU pEO extension solve algorithm
	double method::phaseYruRUpEO(const size_t d, const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

		const size_t depth = d < 6u ? 6u : d > 9u ? 9u : d;

		search::unit unitDouble(search::sequenceTypes::DOUBLE),
		             unitSingle(search::sequenceTypes::SINGLE);

        const std::vector<alg::steps> stepsURur = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                    alg::steps::R, alg::steps::R2, alg::steps::Rp, 
							 						alg::steps::u, alg::steps::u2, alg::steps::up,
                                                    alg::steps::r, alg::steps::r2, alg::steps::rp };
        unitDouble.setMainSteps(stepsURur);
        unitSingle.setMainSteps(stepsURur);

		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitDouble);
        levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!isYruRUCPBuilt(c) || (c.isSolved(cube::groups::BLOCK123_dL) && c.isOriented(cube::groups::DB))) continue;
				search s(c, search::policies::SHORT); // Search for pEO extension
				s.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin());
				s.addMandatoryOrient(cube::groups::DB, c.getSpin());
				s.addLevel(levelRoot);
				for (size_t l = 2u; l < depth; l++) s.addLevel(levelStandard); 
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cCEOR = c;
                    cCEOR.apply(solves[nSolve]);
                    score = rateYruRUpEO(eval, cCEOR, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }

    // Complete the EO-BF in two phases
	double method::phaseYruRUEOBF(const size_t d, const policies p, const int t) {
		auto time_start = std::chrono::system_clock::now();

        const size_t depth = d < 6u ? 6u : d > 9u ? 9u : d;

        search::unit unitDouble(search::sequenceTypes::DOUBLE),
		             unitSingle(search::sequenceTypes::SINGLE);

        const std::vector<alg::steps> stepsURr = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                   alg::steps::R, alg::steps::R2, alg::steps::Rp, 
                                                   alg::steps::r, alg::steps::r2, alg::steps::rp };
        unitDouble.setMainSteps(stepsURr);
        unitSingle.setMainSteps(stepsURr);

		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitDouble);
        levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				alg bestSolve;
				if (c.isSolved(cube::groups::BLOCK123_dL) && !c.isOriented(cube::groups::EDGES)) {
					search s1(c, search::policies::SHORT); // Search for EO
					s1.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin());
					s1.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
					s1.addMandatoryOrient(cube::groups::LINE_DM, c.getSpin());
					s1.addMandatoryOrient(cube::groups::LINE_RE, c.getSpin());
					s1.addLevel(levelRoot);
					for (int l = 2; l < 9; l++) s1.addLevel(levelStandard);
                    s1.runPool(t);
                    const std::vector<alg> solves = s1.getSolves();
                    uint bestScore = 0u, score;				
                    for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                        cube cCEOR = c;
                        cCEOR.apply(solves[nSolve]);
                        score = rateYruRUEO(eval, cCEOR, solves[nSolve], p);
                        if (nSolve == 0u || score > bestScore) {
                            bestScore = score;
                            bestSolve = solves[nSolve];
                        }
                    }
                    if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
				}
                // Solve BF
                c.apply(bestSolve);
                if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isOriented(cube::groups::EDGES) || 
                    c.isSolved(cube::groups::BLOCK223_dl)) continue;

                search s2(c, search::policies::SHORT); // Search for EO-BF
				s2.addMandatorySolves(cube::groups::BLOCK223_dl, c.getSpin());
				s2.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
				s2.addMandatoryOrient(cube::groups::LINE_RE, c.getSpin());
				s2.addLevel(levelRoot);
				for (size_t l = 2u; l < depth; l++) s2.addLevel(levelStandard);

				s2.runPool(t);
                const std::vector<alg> solves = s2.getSolves();
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    cube cCEOR = c;
                    cCEOR.apply(solves[nSolve]);
                    score = rateYruRUEOBF(eval, cCEOR, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
            }
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

    // F2L complete search using YruRU restrictions
    double method::phaseYruRUF2L(const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

        search::unit unitDouble(search::sequenceTypes::DOUBLE),
		             unitSingle(search::sequenceTypes::SINGLE);

        const std::vector<alg::steps> stepsUR = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                   alg::steps::R, alg::steps::R2, alg::steps::Rp };
        unitDouble.setMainSteps(stepsUR);
        unitSingle.setMainSteps(stepsUR);

		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitDouble);
        levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);

				if (!c.isSolved(cube::groups::BLOCK223_dl) || !c.isOriented(cube::groups::EDGES) ||
                    c.isSolved(cube::groups::F2L_d)) continue;

				search s(c, search::policies::SHORT); // Search for F2L
				s.addMandatorySolves(cube::groups::F2L_d, c.getSpin());
				s.addMandatoryOrient(cube::groups::CROSS_U, c.getSpin());
				s.addLevel(levelRoot);
				for (int l = 2; l < 13; l++) s.addLevel(levelStandard); 
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    score = rateAlg(eval, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

    // Search 3 Quarters Belt - Solve 3 E-slice edges relative to the centers (Mehta)
	double method::phaseMehta3QB(const size_t d, const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

		const size_t depth = d < 6u ? 6u : d > 10u ? 10u : d;

		// First level is extended in the search to improve the multithreading - first level will not be checked
		// (it's supose that the first block not will be solved in a single movement)
        search::unit unitRoot(search::sequenceTypes::DOUBLE),
					 unitSingle(search::sequenceTypes::SINGLE);

        const static std::vector<alg::steps> steps3QB = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                          alg::steps::u, alg::steps::u2, alg::steps::up, 
                                                          alg::steps::R, alg::steps::R2, alg::steps::Rp };
        unitRoot.setMainSteps(steps3QB);
        unitSingle.setMainSteps(steps3QB);

		search::level levelRoot(false), levelStandard(true);
		levelRoot.add(unitRoot);
		levelStandard.add(unitSingle);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK123_Dl)) continue;
                search s(c); // Search for 3QB
				s.addMandatorySolves(cube::groups::BLOCK123_Dl, c.getSpin());
				s.addOptionSolves(cube::groups::BELT_E_FR, c.getSpin());
				s.addOptionSolves(cube::groups::BELT_E_FL, c.getSpin());
				s.addOptionSolves(cube::groups::BELT_E_BR, c.getSpin());
				s.addOptionSolves(cube::groups::BELT_E_BL, c.getSpin());
				s.addLevel(levelRoot); // Level 1 (two steps -DOUBLE- root algorithms)
				for (size_t l = 2u; l < depth; l++) s.addLevel(levelStandard); // Add needed search levels
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    score = rateAlg(eval, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

	// Search the best Nautilus second block solve algorithm with the given search depth
	double method::phaseNautilusSB(const size_t d, const policies p, const int t) {
        const auto time_start = std::chrono::system_clock::now();

        const size_t depth = d < 6u ? 6u : d > 10u ? 10u : d;
		
        search::unit unitSingle(search::sequenceTypes::SINGLE),
					 unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE);

        const static std::vector<alg::steps> stepsrRUM = { alg::steps::U, alg::steps::U2, alg::steps::Up, 
                                                           alg::steps::R, alg::steps::R2, alg::steps::Rp, 
							 							   alg::steps::M, alg::steps::M2, alg::steps::Mp,
                                                           alg::steps::r, alg::steps::r2, alg::steps::rp },
                                             stepsR = { alg::steps::R, alg::steps::R2, alg::steps::Rp },
                                             stepsFBp = { alg::steps::F, alg::steps::Bp };
        unitSingle.setMainSteps(stepsrRUM);
        unitConjugate.setMainSteps(stepsR);
        unitConjugate.setAuxSteps(stepsFBp);

		search::level levelStandard(true);
        levelStandard.add(unitSingle);
		levelStandard.add(unitConjugate);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK123_dL) || c.isSolved(cube::groups::BLOCK222_dbr)) continue;
                search s(c, search::policies::SHORT); // Search for second block
				s.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin());
				s.addMandatorySolves(cube::groups::BLOCK222_dbr, c.getSpin());
				for (size_t l = 0u; l < depth; l++) s.addLevel(levelStandard); // Add needed search levels
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    score = rateAlg(eval, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Add the pair containing the DFR corner and FR edge
	double method::phaseNautilusPairdFR(const bool flagNoCornerOriented, const policies p, const int t) {
		const auto time_start = std::chrono::system_clock::now();

		search::unit unitSingle(search::sequenceTypes::SINGLE), // Search::Steps_SINGLE_U, Search::Steps_NONE),
					 unitConjugate(search::sequenceTypes::CONJUGATE_SINGLE); // Search::Steps_SINGLE_U, Search::Steps_NAUTILUS_PAIR);

        const static std::vector<alg::steps> stepsU = { alg::steps::U, alg::steps::U2, alg::steps::Up },
                                             stepsNPair = { alg::steps::R, alg::steps::Fp, alg::steps::r, alg::steps::Mp };

        unitSingle.setMainSteps(stepsU);
        unitConjugate.setMainSteps(stepsU);
        unitConjugate.setAuxSteps(stepsNPair);

		search::level levelStandard(true), levelFinal(true);
		levelStandard.add(unitSingle);
		levelStandard.add(unitConjugate);
		levelFinal.add(unitConjugate);

		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                cube c(scramble);
                for (const auto& phase : sequences[nSpin][nSeq]) c.apply(phase);
				if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isSolved(cube::groups::BLOCK222_dbr) || 
                    c.isSolved(cube::groups::PAIR_dFR)) continue; // dFR pair already solved or not blocks solved
                search s(c, search::policies::SHORT); // Search for dFR pair
				s.addMandatorySolves(cube::groups::BLOCK123_dL, c.getSpin());
				s.addMandatorySolves(cube::groups::BLOCK222_dbr, c.getSpin());
				if (flagNoCornerOriented) {
					s.addMandatorySolves(cube::groups::FR, c.getSpin());
					s.addMandatoryPlaces(cube::groups::DFR, c.getSpin());
				}
				else s.addMandatorySolves(cube::groups::PAIR_dFR, c.getSpin());
				for (int l = 2; l < 5; l++) s.addLevel(levelStandard); 
				s.addLevel(levelFinal);
				s.runPool(t);
				const std::vector<alg> solves = s.getSolves();
                alg bestSolve;
                uint bestScore = 0u, score;				
                for (size_t nSolve = 0u; nSolve < solves.size(); nSolve++) {
                    score = rateAlg(eval, solves[nSolve], p);
                    if (nSolve == 0u || score > bestScore) {
                        bestScore = score;
                        bestSolve = solves[nSolve];
                    }
                }
                if (bestScore) sequences[nSpin][nSeq].push_back(bestSolve);
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

    // Rate algorithm only
    uint method::rateAlg(const evaluation& ev, const alg& s, const policies p) {
        // Based on the search policy, different conditions have different weights in the final score
        const uint solveSizeMagnitude = (p == policies::SHORT) ? 1000u : 100u;
        return (s.metric(ev.getMetric()) > 50u ? 0u : 50u - static_cast<uint>(s.size())) * solveSizeMagnitude - static_cast<uint>(ev.getEvaluation(s));
    }
	
	// Rate a F2L pair
    uint method::rateF2LPair(const cube& c, const cube::groups pair, const policies p) {
        // Group must be a F2L pair
        if (pair < cube::groups::PAIR_uFR || pair > cube::groups::PAIR_DBl) return 0u;
        // Based on the search policy, different conditions have different weights in the final score
        const uint magnitudePairSolved = (p == policies::SHORT) ? 100u : 1000u;
        if (c.isSolved(pair)) return magnitudePairSolved; // F2L pair solved score

		const uint magnitudePairIn1Sequence = (p == policies::SHORT) ? 50u : 50u, 
				   magnitudePairIn2Sequences = (p == policies::SHORT) ? 25u : 25u, 
				   magnitudePairIn3Sequences = (p == policies::SHORT) ? 10u : 10u;
        
		const cube::typeMasks pairMask = cube::getGroupMasks(pair, c.getSpin());
		const std::vector<cube::corner_slots> cs = cube::getCornerSlotsFromMask(pairMask);
		const std::vector<cube::edge_slots> es = cube::getEdgeSlotsFromMask(pairMask);

        if (cs.size() != 1u || es.size() != 1u) return 0u;
        const cube::corner_slots pairCornerSlot = c.getSlot(static_cast<cube::corners>(cs.front()));
        const cube::edge_slots pairEdgeSlot = c.getSlot(static_cast<cube::edges>(es.front()));

        const u16 eo = c.getEO(), co = c.getCO();

        const bool edge_in_last_layer = c.inLayerU(pairEdgeSlot),
                   corner_in_last_layer = c.inLayerU(pairCornerSlot),
                   edge_corner_adjacent = c.adjacent(pairCornerSlot, pairEdgeSlot),
                   edge_positive = cube::isSlotOriented(eo, pairEdgeSlot),
                   corner_strong = cube::isSlotStrong(co, pairCornerSlot), 
                   corner_medium = cube::isSlotMedium(co, pairCornerSlot), 
                   corner_weak = cube::isSlotWeak(co, pairCornerSlot);

        if (edge_corner_adjacent) {
            if (edge_in_last_layer && corner_in_last_layer) {
                if (corner_strong || (corner_medium && !edge_positive) || (corner_weak && edge_positive)) return magnitudePairIn3Sequences;
                return magnitudePairIn1Sequence;
            }
            if (edge_in_last_layer && !corner_in_last_layer) {
                if (corner_strong && !edge_positive) return magnitudePairIn2Sequences;
                return magnitudePairIn3Sequences;
            }
        }
        if (corner_in_last_layer && !edge_in_last_layer) {
            if (corner_strong && edge_positive) return magnitudePairIn2Sequences;
            return magnitudePairIn3Sequences;
        }
        if (edge_in_last_layer && corner_in_last_layer) {
            if ((corner_weak && !edge_positive) || (corner_medium && edge_positive)) return magnitudePairIn1Sequence;
            return magnitudePairIn2Sequences;
        }
        if (!corner_in_last_layer && !edge_in_last_layer) return magnitudePairIn3Sequences;
        return 0u;
    }

    // Rate CFOP cross
    uint method::rateCross(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::CROSS_D)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        score += rateF2LPair(c, cube::groups::PAIR_dFR, p); // Pairs score
        score += rateF2LPair(c, cube::groups::PAIR_dFL, p);
        score += rateF2LPair(c, cube::groups::PAIR_dBR, p);
        score += rateF2LPair(c, cube::groups::PAIR_dBL, p);
        return score;
    }

    // Rate Roux first blocks
    uint method::rateRouxFB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK123_dL)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeBlockSolved, magnitudeSquareSolved, magnitudePairSolved, magnitudeEdgeSolved, magnitudeCPSolved;
        switch (p) {
        case policies::SHORT:
			magnitudeBlockSolved = 500u;
			magnitudeSquareSolved = 200u;
            magnitudePairSolved = 100u;
            magnitudeEdgeSolved = 50u / 2u; // Evaluated two times
            magnitudeCPSolved = 75u;
            break;
        default: // BEST
			magnitudeBlockSolved = 1000u;
			magnitudeSquareSolved = 500u;
            magnitudePairSolved = 300u;
            magnitudeEdgeSolved = 150u / 2u; // Evaluated two times
            magnitudeCPSolved = 750u;
            break;
        }
		// Check second block
		if (c.isSolved(cube::groups::BLOCK123_dR)) score += magnitudeBlockSolved;
		else { // Check squares and pairs solves
			if (c.isSolved(cube::groups::BLOCK122_dfR)) score += magnitudeSquareSolved;
			else {
				if (c.isSolved(cube::groups::PAIR_dFR)) score += magnitudePairSolved;
				if (c.isSolved(cube::groups::DR)) score += magnitudeEdgeSolved;
			}
			if (c.isSolved(cube::groups::BLOCK122_dbR)) score += magnitudeSquareSolved;
			else {
				if (c.isSolved(cube::groups::PAIR_dBR)) score += magnitudePairSolved;
				if (c.isSolved(cube::groups::DR)) score += magnitudeEdgeSolved;
			}
		}
        // Check Yruru corners permutation
        if (isYruRUCPBuilt(c)) score += magnitudeCPSolved;
        return score;
    }
	
	// Rate Roux second blocks
    uint method::rateRouxSB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isSolved(cube::groups::BLOCK123_dR)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeCornersSolved, magnitudeCornersOriented, magnitudeCPSolved;
        switch (p) {
        case policies::SHORT:
			magnitudeCornersSolved = 500u;
			magnitudeCornersOriented = 200u;
            magnitudeCPSolved = 100u;
            break;
        default: // BEST
			magnitudeCornersSolved = 1000u;
			magnitudeCornersOriented = 500u;
            magnitudeCPSolved = 250u;
            break;
        }
		if (c.isSolved(cube::groups::CORNERS_U)) score += magnitudeCornersSolved + 1u;
		else {
			cube caux = c;
			caux.U();
			if (caux.isSolved(cube::groups::CORNERS_U)) score += magnitudeCornersSolved;
			else {
				caux.U();
				if (caux.isSolved(cube::groups::CORNERS_U)) score += magnitudeCornersSolved;
				else {
					caux.U();
					if (caux.isSolved(cube::groups::CORNERS_U)) score += magnitudeCornersSolved;
					else {
						if (c.isSolvedCO()) score += magnitudeCornersOriented;
						else if (isYruRUCPBuilt(c)) score += magnitudeCPSolved;
					}
				}
			}
		}
        return score;
    }

    // Rate Petrus first block
    uint method::ratePetrusFB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK222_dbl)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveExpandedBlock, magnitudeSolveEdge;
        switch (p) {
            case policies::SHORT:
                magnitudeSolveExpandedBlock = 500u;
                magnitudeSolveEdge = 50u;
                break;
            default: // BEST
                magnitudeSolveExpandedBlock = 1000u;
                magnitudeSolveEdge = 150u;
                break;
        }
        if (c.isSolved(cube::groups::BLOCK223_dl)) score += magnitudeSolveExpandedBlock;
        else {
            score += rateF2LPair(c, cube::groups::PAIR_dFL, p);
            if (c.isSolved(cube::groups::DF)) score += magnitudeSolveEdge;
        }
        return score;
    }
	
	// Rate Petrus expanded block
    uint method::ratePetrusEB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK223_dl)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveEdge, magnitudeOrientedEdges, magnitudeSolveCP;
        switch (p) {
            case policies::SHORT:
                magnitudeSolveEdge = 100u;
                magnitudeOrientedEdges = 50u;
                magnitudeSolveCP = 25u;
                break;
            default: // Only BEST; FIRST and RANDOM shouldn't apply here
                magnitudeSolveEdge = 1000u;
                magnitudeOrientedEdges = 500u;
                magnitudeSolveCP = 250u;
                break;
        }
		if (c.isSolved(cube::groups::DR)) score += magnitudeSolveEdge;
        if (c.isOriented(cube::groups::EDGES)) score += magnitudeOrientedEdges;
        if (isYruRUCPBuilt(c)) score += magnitudeSolveCP; // Check Yruru corners permutation
        return score;
    }

    // Rate Petrus first two layers
    uint method::ratePetrusF2L(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK223_dl) || !c.isSolved(cube::groups::DR) || !c.isOriented(cube::groups::EDGES)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveCP;
        switch (p) {
            case policies::SHORT:
                magnitudeSolveCP = 25u;
                break;
            default: // BEST
                magnitudeSolveCP = 250u;
                break;
        }
        score += rateF2LPair(c, cube::groups::PAIR_dFR, p); // Pairs score
        score += rateF2LPair(c, cube::groups::PAIR_dBR, p);
        if (isYruRUCPBuilt(c)) score += magnitudeSolveCP; // Check Yruru corners permutation
        return score;
    }

    // Rate ZZ EOX
    uint method::rateZZEOX(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::LINE_DM) || !c.isOriented(cube::groups::EDGES)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudoSolveEOArrow, magnitudeSolveEOCross, magnitudeSolveXEOLine, magnitudeSolveXEOCross, magnitudeSolveEO223;
        switch (p) {
            case policies::SHORT:
                magnitudoSolveEOArrow = 100u;
                magnitudeSolveEOCross = 150u;
                magnitudeSolveXEOLine = 200u;
                magnitudeSolveXEOCross = 250u;
                magnitudeSolveEO223 = 500u;
                break;
            default: // BEST
                magnitudoSolveEOArrow = 1000u;
                magnitudeSolveEOCross = 1500u;
                magnitudeSolveXEOLine = 2000u;
                magnitudeSolveXEOCross = 2500u;
                magnitudeSolveEO223 = 5000u;
                break;
        }
		if (c.isSolved(cube::groups::BLOCK223_dl) && c.isOriented(cube::groups::EDGES)) score += magnitudeSolveEO223;
		else if (c.isSolved(cube::groups::BLOCK222_dbl) && c.isSolved(cube::groups::CROSS_D) && 
                c.isOriented(cube::groups::EDGES)) score += magnitudeSolveXEOCross;
		else if (c.isSolved(cube::groups::BLOCK222_dbl) && c.isSolved(cube::groups::LINE_DM) && 
                c.isOriented(cube::groups::EDGES)) score += magnitudeSolveXEOLine;
		else if (c.isSolved(cube::groups::CROSS_D) && c.isOriented(cube::groups::EDGES)) score += magnitudeSolveEOCross;
		else if (c.isSolved(cube::groups::ARROW_Dl) && c.isOriented(cube::groups::EDGES)) score += magnitudoSolveEOArrow;
        return score;
    }
	
	// Rate LEOR EO stripe
    uint method::rateLEOREOStripe(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK223_dl) || !c.isOriented(cube::groups::EDGES)) return 0u;
		uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveCP, magnitudeSolveDR;
        switch (p) {
			case policies::SHORT:
				magnitudeSolveCP = 25u;
				magnitudeSolveDR = 50u;
				break;
			default: // BEST
				magnitudeSolveCP = 250u;
				magnitudeSolveDR = 500u;
				break;
        }
        score += rateF2LPair(c, cube::groups::PAIR_dFR, p); // Pairs score
        score += rateF2LPair(c, cube::groups::PAIR_dBR, p);
		if (c.isSolved(cube::groups::DR)) score += magnitudeSolveDR;
        if (isYruRUCPBuilt(c)) score += magnitudeSolveCP; // Check Yruru corners permutation
        return score;
    }

	// Rate LEOR-B FL pair
    uint method::rateLEORFLPair(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK222_dbl) || !c.isSolved(cube::groups::PAIR_dFL)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
        // Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveCP, magnitudeSolveEO, magnitudeSolveDF;
        switch (p) {
			case policies::SHORT:
				magnitudeSolveCP = 25u;
				magnitudeSolveEO = 50u;
				magnitudeSolveDF = 100u;
				break;
			default: // BEST
				magnitudeSolveCP = 100u;
				magnitudeSolveEO = 250u;
				magnitudeSolveDF = 1000u;
				break;
        }
		if (c.isSolved(cube::groups::DF)) score += magnitudeSolveDF;
		if (c.isOriented(cube::groups::EDGES)) score += magnitudeSolveEO;
        if (isYruRUCPBuilt(c)) score += magnitudeSolveCP; // Check Yruru corners permutation
        return score;
    }
	
	// Rate CEOR CP line
    uint method::rateCEORCPLine(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        return isYruRUCPBuilt(c) ? rateAlg(ev, s, p) : 0u;
    }

    // Rate CEOR line, avoid CP
    uint method::rateCEORCPLine_NoCP(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        return (c.isSolved(cube::groups::LINE_DL) && !isYruRUCPBuilt(c)) ? rateAlg(ev, s, p) : 0u;
    }

    // Rate YruRU pEO
    uint method::rateYruRUpEO(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!isYruRUCPBuilt(c) || !c.isSolved(cube::groups::BLOCK123_dL) || !c.isOriented(cube::groups::DB)) return 0u;
		uint score = rateAlg(ev, s, p); // Algorithm score
		// Based on the search policy, different conditions have different weights in the final score
        uint magnitudeOrientedEdges, magnitudeSolveDF, magnitudeSolveDB;
        switch (p) {
			case policies::SHORT:
				magnitudeOrientedEdges = 250u;
				magnitudeSolveDF = 75u;
				magnitudeSolveDB = 100u;
				break;
			default: // BEST
				magnitudeOrientedEdges = 1000u;
				magnitudeSolveDF = 150u;
				magnitudeSolveDB = 300u;
				break;
        }
		if (c.isOriented(cube::groups::EDGES)) score += magnitudeOrientedEdges;
		if (c.isSolved(cube::groups::DF)) score += magnitudeSolveDF;
		if (c.isSolved(cube::groups::DB)) score += magnitudeSolveDB;
        return score;
    }

	// Rate YruRU EO
    uint method::rateYruRUEO(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!isYruRUCPBuilt(c) || !c.isOriented(cube::groups::EDGES)) return 0u;
		uint score = rateAlg(ev, s, p); // Algorithm score
		// Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveDF, magnitudeSolveDB;
        switch (p) {
			case policies::SHORT:
				magnitudeSolveDF = 250u;
				magnitudeSolveDB = 250u;
				break;
			default: // BEST
				magnitudeSolveDF = 1000u;
				magnitudeSolveDB = 1000u;
				break;
        }
		if (c.isSolved(cube::groups::DF)) score += magnitudeSolveDF;
		if (c.isSolved(cube::groups::DB)) score += magnitudeSolveDB;
        return score;
    }

	// Rate YruRU EO+BF
    uint method::rateYruRUEOBF(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!isYruRUCPBuilt(c) || !c.isSolved(cube::groups::BLOCK223_dl) || !c.isOriented(cube::groups::EDGES)) return 0u;
		uint score = rateAlg(ev, s, p); // Algorithm score
		// Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolveDR;
        switch (p) {
			case policies::SHORT:
				magnitudeSolveDR = 250u;
				break;
			default: // BEST
				magnitudeSolveDR = 1000u;
				break;
        }
		if (c.isSolved(cube::groups::DR)) score += magnitudeSolveDR;
        score += rateF2LPair(c, cube::groups::PAIR_dFR, p); // Pairs score
        score += rateF2LPair(c, cube::groups::PAIR_dBR, p);
        return score;
    }

    // Rate Mehta first block
    uint method::rateMehtaFB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK123_Dl)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
		// Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolvedEdge, magnitudeSolved3QBEdge;
        switch (p) {
            case policies::SHORT:
                magnitudeSolvedEdge = 100u;
                magnitudeSolved3QBEdge = 250u;
                break;
            default: // BEST
                magnitudeSolvedEdge = 250u;
                magnitudeSolved3QBEdge = 1000u;
                break;
        }
		if (c.isSolved(cube::groups::FR)) score += magnitudeSolvedEdge;
		if (c.isSolved(cube::groups::FL)) score += magnitudeSolved3QBEdge;
        if (c.isSolved(cube::groups::BR)) score += magnitudeSolved3QBEdge;
		if (c.isSolved(cube::groups::BL)) score += magnitudeSolved3QBEdge;
        return score;
    }
	
	// Rate Nautilus first block
    uint method::rateNautilusFB(const evaluation& ev, const cube& c, const alg& s, const policies p) {
        if (!c.isSolved(cube::groups::BLOCK123_dL)) return 0u;
        uint score = rateAlg(ev, s, p); // Algorithm score
		// Based on the search policy, different conditions have different weights in the final score
        uint magnitudeSolvedEdge;
        switch (p) {
            case policies::SHORT:
                magnitudeSolvedEdge = 100u;
                break;
            default: // BEST
                magnitudeSolvedEdge = 250u;
                break;
        }
		if (c.isSolved(cube::groups::DB)) score += magnitudeSolvedEdge;
		score += rateF2LPair(c, cube::groups::PAIR_dBR, p);
        return score;
    }

	// Search for last layer orientation (OLL)
	double method::phaseOLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();

        for (uint nSpin = 0u; nSpin < 24; nSpin++)
            for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				
				if (!cBase.isSolved(cube::groups::F2L_d) || cBase.isOriented(cube::groups::LAYER_U)) continue;
                
                bool flagOLLFound = false;
                cube::spins sp1, sp2; // Cube spins before and after applying algorithm
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsOLL.getCasesNumber(); nCase++) {
                    const alg aOLL = algsOLL.getAlg(nCase, eval, p);

                    for (const auto movU: alg::movs_U) { // Try U movements before algorithm
                        cube c = cBase;
                        c.apply(movU);
                        c.apply(aOLL);

                        sp1 = cBase.getSpin();
                        sp2 = c.getSpin();
                        if (sp1 != sp2) {
                            getSpinsSteps(sp2, sp1, st1, st2);
                            if (st1 != alg::steps::NONE) c.apply(st1);
                            if (st2 != alg::steps::NONE) c.apply(st2);
                        }
                        else { st1 = st2 = alg::steps::NONE; }

                        if (!c.isSolved(cube::groups::F2L_d) || !c.isOriented(cube::groups::LAYER_U)) continue;

                        alg solveOLL;
                        if (movU != alg::steps::NONE) solveOLL.append(movU);
                        solveOLL.append(aOLL);
                        
                        // If the algorithm changes cube orientation, add turns to recover up layer
                        if (cube::getSlot(sp1, cube::center_racks::U) != cube::getSlot(sp2, cube::center_racks::U)) {
                            if (st1 != alg::steps::NONE) solveOLL.append(st1);
                            if (st2 != alg::steps::NONE) solveOLL.append(st2);
                        }

                        sequences[nSpin][nSeq].push_back(solveOLL);

                        flagOLLFound = true;
                        break; // Release UMovs for loop
                        
                    }
                    if (flagOLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Search for COLL
	double method::phaseCOLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();

        const bool isRouxMethod = currentMethod == methods::ROUX_CMLL_L6E1L || currentMethod == methods::ROUX_CMLL_L6E3L || 
                                  currentMethod == methods::ROUX_COLL_L6E1L || currentMethod == methods::ROUX_COLL_L6E3L;

        for (uint nSpin = 0u; nSpin < 24; nSpin++)
            for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				
                if (isRouxMethod) { // Same conditions than CMLL to be used in Roux method
				    if (!cBase.isSolved(cube::groups::BLOCK123_dL) || !cBase.isSolved(cube::groups::BLOCK123_dR) || 
                    cBase.isSolved(cube::groups::CORNERS_U)) continue;
                }
                else {
				    if (!cBase.isSolved(cube::groups::F2L_d) || cBase.isSolved(cube::groups::CORNERS_U)) continue;
                }
                bool flagCOLLFound = false;
                cube::spins sp1, sp2; // Cube spins before and after applying algorithm
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsCOLL.getCasesNumber(); nCase++) {
                    const alg aCOLL = algsCOLL.getAlg(nCase, eval, p);

                    for (const auto movU1: alg::movs_U) { // Try U movements before algorithm
						for (const auto movU2 : alg::movs_U) { // U movement after algorithm (AUF)
							cube c = cBase;
							c.apply(movU1);
							c.apply(aCOLL);
							sp1 = cBase.getSpin();
							sp2 = c.getSpin();
							if (sp1 != sp2) {
								getSpinsSteps(sp2, sp1, st1, st2);
								if (st1 != alg::steps::NONE) c.apply(st1);
								if (st2 != alg::steps::NONE) c.apply(st2);
							}
							else { st1 = st2 = alg::steps::NONE; }
							c.apply(movU2);

                            if (isRouxMethod) {
                                if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isSolved(cube::groups::BLOCK123_dR) || 
                                    !c.isSolved(cube::groups::CORNERS_U)) continue;
                            }
							else {
                                if (!c.isSolved(cube::groups::F2L_d) || !c.isSolved(cube::groups::CORNERS_U)) continue;
                            }

							alg solveCOLL;
							if (movU1 != alg::steps::NONE) solveCOLL.append(movU1);
							solveCOLL.append(aCOLL);
							
							// If the algorithm changes cube orientation, add turns to recover up layer
							if (cube::getSlot(sp1, cube::center_racks::U) != cube::getSlot(sp2, cube::center_racks::U)) {
								if (st1 != alg::steps::NONE) solveCOLL.append(st1);
								if (st2 != alg::steps::NONE) solveCOLL.append(st2);
							}

							sequences[nSpin][nSeq].push_back(solveCOLL);

							flagCOLLFound = true;
							break; // Release UMovs for loop
						}
                        if (flagCOLLFound) break; // Release algset for loop
                    }
                    if (flagCOLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Search for OCLL
	double method::phaseOCLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();

        for (uint nSpin = 0u; nSpin < 24; nSpin++)
            for (uint nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				
				if (!cBase.isSolved(cube::groups::F2L_d) || cBase.isOriented(cube::groups::CORNERS_U)) continue;
                
                bool flagOCLLFound = false;
                cube::spins sp1, sp2; // Cube spins before and after applying algorithm
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsOCLL.getCasesNumber(); nCase++) {
                    const alg aOCLL = algsOCLL.getAlg(nCase, eval, p);

                    for (const auto movU: alg::movs_U) { // Try U movements before algorithm
                        cube c = cBase;
                        c.apply(movU);
                        c.apply(aOCLL);

                        sp1 = cBase.getSpin();
                        sp2 = c.getSpin();
                        if (sp1 != sp2) {
                            getSpinsSteps(sp2, sp1, st1, st2);
                            if (st1 != alg::steps::NONE) c.apply(st1);
                            if (st2 != alg::steps::NONE) c.apply(st2);
                        }
                        else { st1 = st2 = alg::steps::NONE; }

                        if (!c.isSolved(cube::groups::F2L_d) || !c.isOriented(cube::groups::CORNERS_U)) continue;

                        alg solveOCLL;
                        if (movU != alg::steps::NONE) solveOCLL.append(movU);
                        solveOCLL.append(aOCLL);
                        
                        // If the algorithm changes cube orientation, add turns to recover up layer
                        if (cube::getSlot(sp1, cube::center_racks::U) != cube::getSlot(sp2, cube::center_racks::U)) {
                            if (st1 != alg::steps::NONE) solveOCLL.append(st1);
                            if (st2 != alg::steps::NONE) solveOCLL.append(st2);
                        }

                        sequences[nSpin][nSeq].push_back(solveOCLL);

                        flagOCLLFound = true;
                        break; // Release UMovs for loop
                        
                    }
                    if (flagOCLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}

	// Search of permutation of last layer (PLL) + AUF
	double method::phasePLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();
        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);

				if (!cBase.isSolved(cube::groups::F2L_d) || !cBase.isOriented(cube::groups::LAYER_U)) continue;

                bool flagPLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsPLL.getCasesNumber(); nCase++) {
                    const alg aPLL = algsPLL.getAlg(nCase, eval, p);
                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movAUF : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(aPLL);

                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movAUF);

                            if (!c.isSolved()) continue;

                            alg solvePLL;
                            if (movU1 != alg::steps::NONE) solvePLL.append(movU1);
                            solvePLL.append(aPLL);
                        
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solvePLL.append(st1);
                            	if (st2 != alg::steps::NONE) solvePLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solvePLL);

                            if (movAUF != alg::steps::NONE) {
                                alg aAUF;
                                aAUF.append(movAUF);
                                sequences[nSpin][nSeq].push_back(aAUF);
                            }

                            flagPLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagPLLFound) break; // Release UMov1 for loop
                    }
                    if (flagPLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Search of edges permutation of last layer (EPLL) + AUF
	double method::phaseEPLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();
        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);

				if (!cBase.isSolved(cube::groups::F2L_d) || !cBase.isOriented(cube::groups::CROSS_U)) continue;

                bool flagEPLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsEPLL.getCasesNumber(); nCase++) {
                    const alg aEPLL = algsEPLL.getAlg(nCase, eval, p);
                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movAUF : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(aEPLL);

                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movAUF);

                            if (!c.isSolved()) continue;

                            alg solveEPLL;
                            if (movU1 != alg::steps::NONE) solveEPLL.append(movU1);
                            solveEPLL.append(aEPLL);
                        
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solveEPLL.append(st1);
                            	if (st2 != alg::steps::NONE) solveEPLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solveEPLL);

                            if (movAUF != alg::steps::NONE) {
                                alg aAUF;
                                aAUF.append(movAUF);
                                sequences[nSpin][nSeq].push_back(aAUF);
                            }

                            flagEPLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagEPLLFound) break; // Release UMov1 for loop
                    }
                    if (flagEPLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Search of ZBLL + AUF
	double method::phaseZBLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();
        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);

				if (!cBase.isSolved(cube::groups::F2L_d) || !cBase.isOriented(cube::groups::CROSS_U) || cBase.isSolved()) continue;

                bool flagZBLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsZBLL.getCasesNumber(); nCase++) {
                    const alg aZBLL = algsZBLL.getAlg(nCase, eval, p);
                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movAUF : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(aZBLL);

                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movAUF);

                            if (!c.isSolved()) continue;

                            alg solveZBLL;
                            if (movU1 != alg::steps::NONE) solveZBLL.append(movU1);
                            solveZBLL.append(aZBLL);
                        
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solveZBLL.append(st1);
                            	if (st2 != alg::steps::NONE) solveZBLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solveZBLL);

                            if (movAUF != alg::steps::NONE) {
                                alg aAUF;
                                aAUF.append(movAUF);
                                sequences[nSpin][nSeq].push_back(aAUF);
                            }

                            flagZBLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagZBLLFound) break; // Release UMov1 for loop
                    }
                    if (flagZBLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Search of one look last layer (1LLL) + AUF
	double method::phase1LLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();
        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);

				if (!cBase.isSolved(cube::groups::F2L_d)) continue;

                bool flag1LLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algs1LLL.getCasesNumber(); nCase++) {
                    const alg a1LLL = algs1LLL.getAlg(nCase, eval, p);
                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movAUF : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(a1LLL);

                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movAUF);

                            if (!c.isSolved()) continue;

                            alg solve1LLL;
                            if (movU1 != alg::steps::NONE) solve1LLL.append(movU1);
                            solve1LLL.append(a1LLL);
                        
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solve1LLL.append(st1);
                            	if (st2 != alg::steps::NONE) solve1LLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solve1LLL);

                            if (movAUF != alg::steps::NONE) {
                                alg aAUF;
                                aAUF.append(movAUF);
                                sequences[nSpin][nSeq].push_back(aAUF);
                            }

                            flag1LLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flag1LLLFound) break; // Release UMov1 for loop
                    }
                    if (flag1LLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }

	// Search for solving last layer corners (CMLL) - Roux blocks not affected
    double method::phaseCMLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();

        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				
				if (!cBase.isSolved(cube::groups::BLOCK123_dL) || !cBase.isSolved(cube::groups::BLOCK123_dR) || cBase.isSolved(cube::groups::CORNERS_U)) continue;

                bool flagCMLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algsCMLL.getCasesNumber(); nCase++) {
                    const alg aCMLL = algsCMLL.getAlg(nCase, eval, p);
                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movU2 : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(aCMLL);

                           const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movU2);

                            if (!c.isSolved(cube::groups::BLOCK123_dL) || !c.isSolved(cube::groups::BLOCK123_dR) || 
								!c.isSolved(cube::groups::CORNERS_U)) continue;

                            alg solveCMLL;
                            if (movU1 != alg::steps::NONE) solveCMLL.append(movU1);
                            solveCMLL.append(aCMLL);

                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solveCMLL.append(st1);
                            	if (st2 != alg::steps::NONE) solveCMLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solveCMLL);

                            flagCMLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagCMLLFound) break; // Release UMov1 for loop
                    }
                    if (flagCMLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
	// Search of solve of last layer (2GLL) + AUF
	double method::phase2GLL(const collection::policies p) {
        const auto time_start = std::chrono::system_clock::now();

        for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				
				if (!cBase.isSolved(cube::groups::F2L_d) || !isYruRUCPBuilt(cBase)) continue;

                bool flag2GLLFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin

                for (size_t nCase = 0u; nCase < algs2GLL.getCasesNumber(); nCase++) {
                    const alg a2GLL = algs2GLL.getAlg(nCase, eval, p);

                    for (const auto movU1 : alg::movs_U) { // U movement before algorithm
                        for (const auto movAUF : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(movU1);
                            c.apply(a2GLL);

                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }

                            c.apply(movAUF);

                            if (!c.isSolved()) continue;

                            alg solve2GLL;
                            if (movU1 != alg::steps::NONE) solve2GLL.append(movU1);
                            solve2GLL.append(a2GLL);
                        
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) solve2GLL.append(st1);
                            	if (st2 != alg::steps::NONE) solve2GLL.append(st2);
                            }

                            sequences[nSpin][nSeq].push_back(solve2GLL);

                            if (movAUF != alg::steps::NONE) {
                                alg aAUF;
                                aAUF.append(movAUF);
                                sequences[nSpin][nSeq].push_back(aAUF);
                            }

                            flag2GLLFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flag2GLLFound) break; // Release UMov1 for loop
                    }
                    if (flag2GLLFound) break; // Release algset for loop
                }
            }

        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
    }
	
    // Edge Orientation + Last Edge - Insert the remaining E-slice edge while orienting all the edges
	double method::phaseMehtaEOLE(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehta3QBBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsEOLE.getCasesNumber(); nCase++) {
					const alg a = algsEOLE.getAlg(nCase, eval, p);
					for (const auto movU : alg::movs_U) { // U movement before algorithm
						for (const auto movE : alg::movs_E) { // E movement before algorithm
							cube c = cBase;
							if (movU != alg::steps::NONE) c.apply(movU);
							if (movE != alg::steps::NONE) c.apply(movE);
							c.apply(a);
							if (movE != alg::steps::NONE) c.apply(alg::getInverted(movE));
							if (isMehtaEOLEBuilt(c)) {
								flagFound = true;
								alg aEOLE;
								if (movU != alg::steps::NONE) {
									aEOLE.append(alg::steps::OPEN);
									aEOLE.append(movU);
									aEOLE.append(alg::steps::CLOSE);
								}
								if (movE != alg::steps::NONE) {
									aEOLE.append(alg::steps::OPEN);
									aEOLE.append(movE);
									aEOLE.append(alg::steps::CLOSE);
								}
								aEOLE.append(a);
								if (movE != alg::steps::NONE) {
									aEOLE.append(alg::steps::OPEN);
									aEOLE.append(alg::getInverted(movE));
									aEOLE.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(aEOLE);
								break;
							}
						}
						if (flagFound) break; // Release for loop
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Orient the 6 remaining corners
	double method::phaseMehta6CO(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehtaEOLEBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algs6CO.getCasesNumber(); nCase++) {
					const alg a = algs6CO.getAlg(nCase, eval, p);
					for (const auto movU : alg::movs_U) { // U movement before algorithm
						cube c = cBase;
						if (movU != alg::steps::NONE) c.apply(movU);
						c.apply(a);
						if (isMehta6COBuilt(c)) {
							flagFound = true;
							alg a6CO;
							if (movU != alg::steps::NONE) {
								a6CO.append(alg::steps::OPEN);
								a6CO.append(movU);
								a6CO.append(alg::steps::CLOSE);
							}
							a6CO.append(a);
							sequences[nSpin][nSeq].push_back(a6CO);
							break;
						}
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Permute the 6 remaining corners
	double method::phaseMehta6CP(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehta6COBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algs6CP.getCasesNumber(); nCase++) {
					const alg a = algs6CP.getAlg(nCase, eval, p);
					for (const auto movU1 : alg::movs_U) { // U movement before algorithm
						for (const auto movU2 : alg::movs_U) { // U movement after algorithm
							cube c = cBase;
							if (movU1 != alg::steps::NONE) c.apply(movU1);
							c.apply(a);
							if (movU2 != alg::steps::NONE) c.apply(movU2);
							if (isMehta6CPBuilt(c)) {
								flagFound = true;
								alg a6CP;
								if (movU1 != alg::steps::NONE) {
									a6CP.append(alg::steps::OPEN);
									a6CP.append(movU1);
									a6CP.append(alg::steps::CLOSE);
								}
								a6CP.append(a);
								if (movU2 != alg::steps::NONE) {
									a6CP.append(alg::steps::OPEN);
									a6CP.append(movU2);
									a6CP.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(a6CP);
								break;
							}
						}
						if (flagFound) break; // Release for loop
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Solve the cube by permuting the last 5 edges
    double method::phaseMehtaL5EP(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehta6CPBuilt(cBase) && !isMehtaCDRLLBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsL5EP.getCasesNumber(); nCase++) {
					const alg a = algsL5EP.getAlg(nCase, eval, p);
					for (const auto U1Mov : alg::movs_U) { // U movement before algorithm
						for (const auto U2Mov : alg::movs_U) { // U movement after algorithm
							cube c = cBase;
							if (U1Mov != alg::steps::NONE) c.apply(U1Mov);
							c.apply(a);
							if (U2Mov != alg::steps::NONE) c.apply(U2Mov);
							if (c.isSolved()) {
								flagFound = true;
								alg aL5EP;
								if (U1Mov != alg::steps::NONE) {
									aL5EP.append(alg::steps::OPEN);
									aL5EP.append(U1Mov);
									aL5EP.append(alg::steps::CLOSE);
								}
								aL5EP.append(a);
								if (U2Mov != alg::steps::NONE) {
									aL5EP.append(alg::steps::OPEN);
									aL5EP.append(U2Mov);
									aL5EP.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(aL5EP);
								break;
							}
						}
						if (flagFound) break; // Release for loop
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Solve the DR block
	double method::phaseMehtaAPDR(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehta6COBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsAPDR.getCasesNumber(); nCase++) {
					const alg a = algsAPDR.getAlg(nCase, eval, p);
					for (const auto UMov : alg::movs_U) { // U movement before algorithm
						cube c = cBase;
						if (UMov != alg::steps::NONE) c.apply(UMov);
						c.apply(a);
						if (isMehtaAPDRBuilt(c)) {
							flagFound = true;
							alg aAPDR;
							if (UMov != alg::steps::NONE) {
								aAPDR.append(alg::steps::OPEN);
								aAPDR.append(UMov);
								aAPDR.append(alg::steps::CLOSE);
							}
							aAPDR.append(a);
							sequences[nSpin][nSeq].push_back(aAPDR);
							break;
						}
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Solve the 2 corners of the D layer
	double method::phaseMehtaDCAL(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehtaEOLEBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsDCAL.getCasesNumber(); nCase++) {
					const alg a = algsDCAL.getAlg(nCase, eval, p);
					for (const auto UMov : alg::movs_U) { // U movement before algorithm
						cube c = cBase;
						if (UMov != alg::steps::NONE) c.apply(UMov);
						c.apply(a);
						if (isMehtaDCALBuilt(c)) {
							flagFound = true;
							alg aDCAL;
							if (UMov != alg::steps::NONE) {
								aDCAL.append(alg::steps::OPEN);
								aDCAL.append(UMov);
								aDCAL.append(alg::steps::CLOSE);
							}
							aDCAL.append(a);
							sequences[nSpin][nSeq].push_back(aDCAL);
							break;
						}
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Orient and permute the U layer corners (like COLL)
	double method::phaseMehtaCDRLL(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehtaDCALBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsCDRLL.getCasesNumber(); nCase++) {
					const alg a = algsCDRLL.getAlg(nCase, eval, p);
					for (const auto U1Mov : alg::movs_U) { // U movement before algorithm
						for (const auto U2Mov : alg::movs_U) { // U movement after algorithm
							cube c = cBase;
							if (U1Mov != alg::steps::NONE) c.apply(U1Mov);
							c.apply(a);
							if (U2Mov != alg::steps::NONE) c.apply(U2Mov);
							if (isMehtaCDRLLBuilt(c)) {
								flagFound = true;
								alg aCDRLL;
								if (U1Mov != alg::steps::NONE) {
									aCDRLL.append(alg::steps::OPEN);
									aCDRLL.append(U1Mov);
									aCDRLL.append(alg::steps::CLOSE);
								}
								aCDRLL.append(a);
								if (U2Mov != alg::steps::NONE) {
									aCDRLL.append(alg::steps::OPEN);
									aCDRLL.append(U2Mov);
									aCDRLL.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(aCDRLL);
								break;
							}
						}
						if (flagFound) break; // Release for loop
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Orient the U layer corners while inserting the DR edge
	double method::phaseMehtaJTLE(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehtaDCALBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsJTLE.getCasesNumber(); nCase++) {
					const alg a = algsJTLE.getAlg(nCase, eval, p);
					for (const auto UMov : alg::movs_U) { // U movement before algorithm
						cube c = cBase;
						if (UMov != alg::steps::NONE) c.apply(UMov);
						c.apply(a);
						if (isMehtaJTLEBuilt(c)) {
							flagFound = true;
							alg aJTLE;
							if (UMov != alg::steps::NONE) {
								aJTLE.append(alg::steps::OPEN);
								aJTLE.append(UMov);
								aJTLE.append(alg::steps::CLOSE);
							}
							aJTLE.append(a);
							sequences[nSpin][nSeq].push_back(aJTLE);
							break;
						}
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Solve the DR 1x1x3 block
	double method::phaseMehtaTDR(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isMehtaEOLEBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsTDR.getCasesNumber(); nCase++) {
					const alg a = algsTDR.getAlg(nCase, eval, p);
					for (const auto UMov : alg::movs_U) { // U movement before algorithm
						for (const auto DMov : alg::movs_D) { // D movement after algorithm
							cube c = cBase;
							if (UMov != alg::steps::NONE) c.apply(UMov);
							c.apply(a);
							if (DMov != alg::steps::NONE) c.apply(DMov);
							if (isMehtaTDRBuilt(c)) {
								flagFound = true;
								alg aTDR;
								if (UMov != alg::steps::NONE) {
									aTDR.append(alg::steps::OPEN);
									aTDR.append(UMov);
									aTDR.append(alg::steps::CLOSE);
								}
								aTDR.append(a);
								if (DMov != alg::steps::NONE) {
									aTDR.append(alg::steps::OPEN);
									aTDR.append(DMov);
									aTDR.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(aTDR);
								break;
							}
						}
						if (flagFound) break;
					}
					if (flagFound) break;
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}

	// Orient the remaining six edges while placing the DF edge
	double method::phaseNautilusEODF(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isNautilusBlocksBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsEODF.getCasesNumber(); nCase++) {
					const alg a = algsEODF.getAlg(nCase, eval, p);
					for (const auto UMov : alg::movs_U) { // U movement before algorithm
						cube c = cBase;
						if (UMov != alg::steps::NONE) c.apply(UMov);
						c.apply(a);
						if (isNautilusEODFBuilt(c)) {
							flagFound = true;
							alg aEODF;
							if (UMov != alg::steps::NONE) {
								aEODF.append(alg::steps::OPEN);
								aEODF.append(UMov);
								aEODF.append(alg::steps::CLOSE);
							}
							aEODF.append(a);
							sequences[nSpin][nSeq].push_back(aEODF);
							break;
						}
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
	
	// Nautilus NCLL search
    double method::phaseNautilusNCLL(const collection::policies p, const bool addLastUMov) {
        const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isNautilusBlocksBuilt(cBase) || !cBase.isSolved(cube::groups::PAIR_dFR) || !cBase.isSolved(cube::groups::PAIR_dFL) || 
                    !cBase.isSolved(cube::groups::PAIR_dBR) || !cBase.isSolved(cube::groups::PAIR_dBL)) continue;
				bool flagFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin
                for (uint nCase = 0u; nCase < algsNCLL.getCasesNumber(); nCase++) {
                    const alg a = algsEODF.getAlg(nCase, eval, p);
                    for (const auto UMov1 : alg::movs_U) { // U movement before algorithm
                        for (const auto UMov2 : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(UMov1);
                            c.apply(a);
                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                method::getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }
                            c.apply(UMov2);
                            if (!isNautilusBlocksBuilt(c) || !c.isSolved(cube::groups::PAIR_dFR) || 
                                !c.isSolved(cube::groups::PAIR_dFL) || !c.isSolved(cube::groups::PAIR_dBR) ||
                                !c.isSolved(cube::groups::PAIR_dBL) || !c.isSolved(cube::groups::CORNERS_U)) continue;
                            alg aNCLL;
                            if (UMov1 != alg::steps::NONE) aNCLL.append(UMov1);
                            aNCLL.append(a);
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) aNCLL.append(st1);
                                if (st2 != alg::steps::NONE) aNCLL.append(st2);
                            }
							if (addLastUMov && UMov2 != alg::steps::NONE) aNCLL.append(UMov2);
                            sequences[nSpin][nSeq].push_back(aNCLL);
                            flagFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagFound) break; // Release UMov1 for loop
                    }
                    if (flagFound) break; // Release algset for loop
                }
            }
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Nautilus NCOLL search
    double method::phaseNautilusNCOLL(const collection::policies p, const bool addLastUMov) {
        const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isNautilusBlocksBuilt(cBase) || !cBase.isSolved(cube::groups::PAIR_dFR) || !cBase.isSolved(cube::groups::PAIR_dFL) || 
                    !cBase.isSolved(cube::groups::PAIR_dBR) || !cBase.isSolved(cube::groups::PAIR_dBL)) continue;
				bool flagFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin
                for (uint nCase = 0u; nCase < algsNCOLL.getCasesNumber(); nCase++) {
                    const alg a = algsEODF.getAlg(nCase, eval, p);
                    for (const auto UMov1 : alg::movs_U) { // U movement before algorithm
                        for (const auto UMov2 : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(UMov1);
                            c.apply(a);
                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                method::getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }
                            c.apply(UMov2);
                            if (!isNautilusBlocksBuilt(c) || !c.isSolved(cube::groups::PAIR_dFR) || 
                                !c.isSolved(cube::groups::PAIR_dFL) || !c.isSolved(cube::groups::PAIR_dBR) ||
                                !c.isSolved(cube::groups::PAIR_dBL) || !c.isSolved(cube::groups::CORNERS_U)) continue;
                            alg aNCOLL;
                            if (UMov1 != alg::steps::NONE) aNCOLL.append(UMov1);
                            aNCOLL.append(aNCOLL);
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) aNCOLL.append(st1);
                                if (st2 != alg::steps::NONE) aNCOLL.append(st2);
                            }
							if (addLastUMov && UMov2 != alg::steps::NONE) aNCOLL.append(UMov2);
                            sequences[nSpin][nSeq].push_back(aNCOLL);
                            flagFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagFound) break; // Release UMov1 for loop
                    }
                    if (flagFound) break; // Release algset for loop
                }
            }
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Nautilus TNCLL search
    double method::phaseNautilusTNCLL(const collection::policies p, const bool addLastUMov) {
        const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
                const bool flagF2LPairsBuilt = cBase.isSolved(cube::groups::PAIR_dFR) && cBase.isSolved(cube::groups::PAIR_dFL) &&
                                               cBase.isSolved(cube::groups::PAIR_dBR) && cBase.isSolved(cube::groups::PAIR_dBL);  
				if (!isNautilusBlocksBuilt(cBase) || !flagF2LPairsBuilt) continue;
				bool flagFound = false;
                alg::steps st1, st2; // Steps to return cube to the start spin
                for (size_t nCase = 0u; nCase < algsTNCLL.getCasesNumber(); nCase++) {
					const alg a = flagF2LPairsBuilt ? algsNCLL.getAlg(nCase, eval, p) : algsTNCLL.getAlg(nCase, eval, p);
                    for (const auto UMov1 : alg::movs_U) { // U movement before algorithm
                        for (const auto UMov2 : alg::movs_U) { // U movement after algorithm (AUF)
                            cube c = cBase;
                            c.apply(UMov1);
                            c.apply(a);
                            const cube::spins sp1 = cBase.getSpin(), sp2 = c.getSpin();
                            if (sp1 != sp2) {
                                method::getSpinsSteps(sp2, sp1, st1, st2);
                                if (st1 != alg::steps::NONE) c.apply(st1);
                            	if (st2 != alg::steps::NONE) c.apply(st2);
                            }
                            else { st1 = st2 = alg::steps::NONE; }
                            c.apply(UMov2);
                            if (!isNautilusBlocksBuilt(c) || !c.isSolved(cube::groups::PAIR_dFR) || 
                                !c.isSolved(cube::groups::PAIR_dFL) || !c.isSolved(cube::groups::PAIR_dBR) || 
                                !c.isSolved(cube::groups::PAIR_dBL) || !c.isSolved(cube::groups::CORNERS_U) || 
                                !c.isSolved(cube::groups::CORNERS_U)) continue;
                            alg aTNCLL;
                            if (UMov1 != alg::steps::NONE) aTNCLL.append(UMov1);
                            aTNCLL.append(aTNCLL);
                            // If the algorithm changes cube orientation, add turns to recover spin
                            if (sp1 != sp2) {
                                if (st1 != alg::steps::NONE) aTNCLL.append(st1);
                                if (st2 != alg::steps::NONE) aTNCLL.append(st2);
                            }
							if (addLastUMov && UMov2 != alg::steps::NONE) aTNCLL.append(UMov2);
                            sequences[nSpin][nSeq].push_back(aTNCLL);
                            flagFound = true;
                            break; // Release UMov2 for loop
                        }
                        if (flagFound) break; // Release UMov1 for loop
                    }
                    if (flagFound) break; // Release algset for loop
                }
            }
        const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
        return elapsed_seconds.count();
	}
	
	// Solve the cube by solving the last 5 edges
    double method::phaseNautilusL5E(const collection::policies p) {
		const auto time_start = std::chrono::system_clock::now();
		for (uint nSpin = 0u; nSpin < 24u; nSpin++)
            for (size_t nSeq = 0u; nSeq < sequences[nSpin].size(); nSeq++) {
                alg a = scramble;
                for (const auto& phase : sequences[nSpin][nSeq]) a += phase;
                const cube cBase(a);
				if (!isNautilusNCLLBuilt(cBase)) continue;
				bool flagFound = false;
				for (size_t nCase = 0u; nCase < algsL5E.getCasesNumber(); nCase++) {
					const alg a = algsL5E.getAlg(nCase, eval, p);
					for (const auto U1Mov : alg::movs_U) { // U movement before algorithm
						for (const auto U2Mov : alg::movs_U) { // U movement after algorithm
							cube c = cBase;
							if (U1Mov != alg::steps::NONE) c.apply(U1Mov);
							c.apply(a);
							if (U2Mov != alg::steps::NONE) c.apply(U2Mov);
							if (c.isSolved()) {
								flagFound = true;
								alg aL5E;
								if (U1Mov != alg::steps::NONE) {
									aL5E.append(alg::steps::OPEN);
									aL5E.append(U1Mov);
									aL5E.append(alg::steps::CLOSE);
								}
								aL5E.append(a);
								if (U2Mov != alg::steps::NONE) {
									aL5E.append(alg::steps::OPEN);
									aL5E.append(U2Mov);
									aL5E.append(alg::steps::CLOSE);
								}
								sequences[nSpin][nSeq].push_back(aL5E);
								break;
							}
						}
						if (flagFound) break; // Release for loop
					}
					if (flagFound) break; // Release for loop
				}
			}
		const std::chrono::duration<double> elapsed_seconds = std::chrono::system_clock::now() - time_start;
		return elapsed_seconds.count();
	}
}
