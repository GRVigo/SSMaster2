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

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.

	German Ramos Rodriguez
	Vigo, Spain
	<mailto:grvigo@hotmail.com>
*/

#include "search.h"

#include <algorithm>

namespace cubeR {

	uint search::unit::count = 0u; // Initialize units counter
	
	// Add a group of slots that must be solved
	void search::addMandatorySolves(const cube::groups g) {
		mandatoryMaskSolves.join(cubeBase.getGroupMasks(g));
	}
	
	void search::addMandatorySolves(const cube::groups g, const cube::spins s) {
		mandatoryMaskSolves.join(cubeBase.getGroupMasks(g, s));
	}
	
	// Add a group of slots that must be placed but not necessary oriented
	void search::addMandatoryPlaces(const cube::groups g) {
		const cube::typeMasks m = cubeBase.getGroupMasks(g);
		mandatoryMaskSolves.cp |= m.cp;
		mandatoryMaskSolves.ep |= m.ep;
	}
	
	void search::addMandatoryPlaces(const cube::groups g, const cube::spins s) {
		const cube::typeMasks m = cubeBase.getGroupMasks(g, s);
		mandatoryMaskSolves.cp |= m.cp;
		mandatoryMaskSolves.ep |= m.ep;
	}
	
	// Add a group of slots that must be oriented
	void search::addMandatoryOrient(const cube::groups g) {
		const cube::typeMasks m = cubeBase.getGroupMasks(g);
		mandatoryEdgesMaskOrient |= m.ed;
		mandatoryCornersMaskOrient |= m.cd;
	}
	
	void search::addMandatoryOrient(const cube::groups g, const cube::spins s) {
		const cube::typeMasks m = cubeBase.getGroupMasks(g, s);
		mandatoryEdgesMaskOrient |= m.ed;
		mandatoryCornersMaskOrient |= m.cd;
	}
	
	// Add a group of slots that must be solved almost one from the list
	void search::addOptionSolves(const cube::groups g) {
		cube::typeMasks m = cubeBase.getGroupMasks(g);
		if (std::find(optionMaskSolves.begin(), optionMaskSolves.end(), m) == optionMaskSolves.end()) {
			optionMaskSolves.push_back(m);
		}
	}
	
	void search::addOptionSolves(const cube::groups g, const cube::spins s) {
		cube::typeMasks m = cubeBase.getGroupMasks(g, s);
		if (std::find(optionMaskSolves.begin(), optionMaskSolves.end(), m) == optionMaskSolves.end()) {
			optionMaskSolves.push_back(m);
		}
	}
	
	// Add a group of slots that must be placed almost one from the list
	void search::addOptionPlaces(const cube::groups g) {
		cube::typeMasks m = cubeBase.getGroupMasks(g);
		m.cd = m.ed = 0u;
		optionMaskSolves.push_back(m);
	}
	
	void search::addOptionPlaces(const cube::groups g, const cube::spins s) {
		cube::typeMasks m = cubeBase.getGroupMasks(g, s);
		m.cd = m.ed = 0u;
		if (std::find(optionMaskSolves.begin(), optionMaskSolves.end(), m) == optionMaskSolves.end()) {
			optionMaskSolves.push_back(m);
		}
	}
		
	// Assigns branch searchs to threads
	void search::runThread() {
		for (size_t n = getNextBranch(); n < branches.size(); n = getNextBranch()) {
			const alg currentBranch = getBranch(n);
			cube c = cubeBase;
			c.apply(currentBranch);
			runBranch(currentBranch, c, 0u);
		}
	}
	
	// Run search threads pool
	void search::runPool(const int concurrency) {
		genBranches();
		maxLevel = levels.size();
		if (concurrency < 0) { // Run search without multi-threading - for debug
			for (size_t n = 0u; n < branches.size(); n++) {
				const alg currentBranch = getBranch(n);
				cube c = cubeBase;
				c.apply(currentBranch);
				runBranch(currentBranch, c, 0u);
			}
		}
		else { // Run search with specified number of threads ( > 0) or with system number of cores ( == 0)
			const uint numThreads = concurrency ? static_cast<uint>(concurrency) : getSystemCores();
			std::vector<std::thread> pool; // Threads pool
			for (uint n = 0u; n < numThreads; n++) pool.push_back(std::thread(&search::runThread, this));
			for (auto& t : pool) t.join(); // Wait for all threads
		}
	}
	
	// Generate root branches algorithms from first level units
	void search::genBranches() {
		branches.clear();
		if (levels.empty()) return;
        for (const auto& u : levels[0].units) {
			switch (u.type) {
				case sequenceTypes::SINGLE:
					for (const auto s : u.mainSteps) {
						alg a;
						a.append(s);
						branches.push_back(a);
					}
					break;
				case sequenceTypes::DOUBLE:
					for (const auto s1 : u.mainSteps) {
						for (const auto s2 : u.mainSteps) {
							if (alg::sameAxis(s1, s2) && (s1 >= s2)) continue;
							alg a;
							a.append(s1);
							a.append(s2);
							a.shrink();
							if (a.size() == 2u) branches.push_back(a);
						}
					}
					break;
				case sequenceTypes::TRIPLE:
					for (const auto s1 : u.mainSteps) {
						for (const auto s2 : u.mainSteps) {
							for (const auto s3 : u.mainSteps) {
								if ((alg::sameAxis(s1, s2) && (s1 >= s2)) || (alg::sameAxis(s2, s3) && (s2 >= s3))) continue;
								alg a;
								a.append(s1);
								a.append(s2);
								a.append(s3);
								a.shrink();
								if (a.size() == 3u) branches.push_back(a);
							}
						}
					}
					break;
				case sequenceTypes::TRIPLE_AUX:
					for (const auto s1 : u.auxSteps) {
						for (const auto s2 : u.mainSteps) {
							for (const auto s3 : u.mainSteps) {
								if ((alg::sameAxis(s1, s2) && (s1 >= s2)) || (alg::sameAxis(s2, s3) && (s2 >= s3))) continue;
								alg a;
								a.append(s1);
								a.append(s2);
								a.append(s3);
								a.shrink();
								if (a.size() == 3u) branches.push_back(a);
							}
						}
					}
					break;
				case sequenceTypes::SEQUENCE:
					for (const auto& a : u.mainAlgs) branches.push_back(a);
					break;
				case sequenceTypes::TRIPLE_SEQ:
					for (const auto& seq1 : u.mainAlgs) {
						for (const auto s2 : u.mainSteps) {
							for (const auto s3 : u.mainSteps) {
								if (alg::sameAxis(s2, s3) && (s2 >= s3)) continue; // "D U" is the same than "U D"
								alg a = seq1;
								a.append(s2);
								if (a.shrinkLast()) continue;
								a.append(s3);
								if (a.shrinkLast()) continue;
								branches.push_back(a);
							}
						}
					}
					break;
				case sequenceTypes::CONJUGATE_SINGLE:
					for (const auto as : u.auxSteps) {
						for (const auto ms : u.mainSteps) {
							alg a;
							a.append(as);
							a.append(ms);
							a.append(alg::getInverted(as));
							branches.push_back(a);
						}
					}
					break;
				case sequenceTypes::CONJUGATE:
					for (const auto as : u.auxSteps) {
						for (const auto& seq1 : u.mainAlgs) {
							alg a;
							a.append(as);
							a.append(seq1);
							a.append(alg::getInverted(as));
							branches.push_back(a);
						}
					}
					break;
				default: break;
			}
		}
	}

	// Single branch search (recursive)
    void search::runBranch(const alg& a, const cube& c, size_t currentLevel, const uint seqId, size_t seqSize) {
        if (seqId) {
			for (const auto& u : levels[currentLevel].units) {
				if (u.id == seqId) {
					switch (u.type) {
					case sequenceTypes::CONJUGATE_SINGLE:
						if (seqSize >= 3u) { // Check if sequence is completed
							if (levels[currentLevel].check && checkSolve(c)) {
								std::lock_guard<std::mutex> guard(mutexSolves); // Thread safe code
								solves.push_back(a);
								if (policy == policies::SHORT) maxLevel = currentLevel;
								return;
							}
							nextLevel(a, c, currentLevel); // Prepare the branches for the next level of the search
						}
						else { // Sequence is not completed
							if (++seqSize == 2u) {
								for (const auto s : u.mainSteps) {
									alg a2 = a;
									a2.append(s);
									if (a2.shrinkLast()) continue;
									cube c2 = c;
									c2.apply(s);
									runBranch(a2, c2, currentLevel, seqId, seqSize);
								}
							}
							else { // Sequence size == 3u -> Add the last step
								alg a2 = a;
								const alg::steps s = getPenultimateInverted(a);
								a2.append(s);
								cube c2 = c;
								c2.apply(s);
								runBranch(a2, c2, currentLevel, seqId, seqSize);
							}
						}
						break;
						
					case sequenceTypes::CONJUGATE:
						if (seqSize >= 3u) { // Check if sequence is completed
							if (levels[currentLevel].check && checkSolve(c)) {
								std::lock_guard<std::mutex> guard(mutexSolves); // Thread safe code
								solves.push_back(a);
								if (policy == policies::SHORT) maxLevel = currentLevel;
								return;
							}
							nextLevel(a, c, currentLevel); // Prepare the branches for the next level of the search
						}
						else { // Sequence is not completed
							if (++seqSize == 2u) {
								for (const auto& ma : u.mainAlgs) {
									alg a2 = a;
									a2.append(ma);
									cube c2 = c;
									c2.apply(ma);
									runBranch(a2, c2, currentLevel, seqId, seqSize);
								}
							}
							else { // Sequence size == 3u -> Add the last step
								alg a2 = a;
								const alg::steps s = getPenultimateInverted(a);
								a2.append(s);
								cube c2 = c;
								c2.apply(s);
								runBranch(a2, c2, currentLevel, seqId, seqSize);
							}
						}
						break;
					
					default: // Not into a sequence
						if (levels[currentLevel].check && checkSolve(c)) { // Check if current algorithm solves the pieces
							std::lock_guard<std::mutex> guard(mutexSolves); // Thread safe code
							solves.push_back(a);
							if (policy == policies::SHORT) maxLevel = currentLevel;
							return;
						}
						nextLevel(a, c, currentLevel); // Prepare the branches for the next level of the search
						break;
					}
				}
			}
		}
		else { // Root or not in a sequence
			if (levels[currentLevel].check && checkSolve(c)) { // Check if current algorithm solves the pieces
				std::lock_guard<std::mutex> guard(mutexSolves); // Thread safe code
				solves.push_back(a);
				if (policy == policies::SHORT) maxLevel = currentLevel;
				return;
			}
			nextLevel(a, c, currentLevel); // Prepare the branches for the next level of the search
		}
    }

	// Check if given cube solves the pieces
	inline bool search::checkSolve(const cube& c) const {
		// Check mandatory solves
		if (!c.isSolved(mandatoryMaskSolves)) return false;
		// Check mandatory orientations
		if (mandatoryEdgesMaskOrient && !c.isSolvedEO(mandatoryEdgesMaskOrient)) return false;
		if (mandatoryCornersMaskOrient && !c.isSolvedCO(mandatoryCornersMaskOrient)) return false;
		// Check optional solves
		if (optionMaskSolves.empty()) return true;
		for (const auto& m : optionMaskSolves) if (c.isSolved(m)) return true;
		return false;
	}
	// Gets the current chunk index and increments it
	inline size_t search::getNextBranch() { 
		std::lock_guard<std::mutex> guard(mutexBranches); // Thread safe code
		return currentBranch++;
	}
	// Prepare the branches for the search next level
	// DOUBLE and TRIPLE sequence types are for first levels only and shouldn't promote to next levels
    inline void search::nextLevel(const alg& a, const cube& c, size_t currentLevel) {
		if (++currentLevel >= maxLevel) return;
		const alg::steps lastStep = a.last();
		for (const auto& u : levels[currentLevel].units) {
			switch (u.type) {
            case sequenceTypes::SINGLE:
				for (const auto s : u.mainSteps) {
					if (alg::sameAxis(lastStep, s) && lastStep >= s) continue;
					alg a2 = a;
					a2.append(s);
					if (a2.shrinkLast()) continue;
					cube c2 = c;
					c2.apply(s);
					runBranch(a2, c2, currentLevel, u.id); // Recursive
				}
				break;
            case sequenceTypes::SEQUENCE:
                for (const auto& ma : u.mainAlgs) {
					alg a2 = a;
					a2.append(ma);
					cube c2 = c;
					c2.apply(ma);
					runBranch(a2, c2, currentLevel); // Recursive
				}
				break;
			case sequenceTypes::CONJUGATE:
            case sequenceTypes::CONJUGATE_SINGLE:
				for (const auto s : u.auxSteps) {
					if (alg::sameAxis(lastStep, s) && lastStep >= s) continue;
					alg a2 = a;
					a2.append(s);
					if (a2.shrinkLast()) continue;
					cube c2 = c;
					c2.apply(s);
					runBranch(a2, c2, currentLevel, u.id, 1u); // Recursive
				}
				break;
			default: break;
			}
		}
	}
}
