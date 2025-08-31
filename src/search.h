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

#include "cube.h"

#include <thread>
#include <mutex>

namespace cubeR {
	
	class search {

		public:
		
		enum class policies {
			BEST, SHORT
		};
		
		// Types of sequences for the search
		enum class sequenceTypes { 
			SINGLE, // Single step from a steps list
			DOUBLE, // Two single steps from a steps list (to generate more branches for multithreading optimization)
			TRIPLE, // Thre single steps from a steps list (to generate even more branches for multithreading optimization)
			TRIPLE_AUX, // A single step from auxiliary steps (first) and two main steps (second and third)
			TRIPLE_SEQ, // A sequence (first) and two steps from main steps (second and third)
			SEQUENCE, // Constant sequence of steps (algorithm)
			CONJUGATE_SINGLE, // Sequence with an auxiliary start step, a main step and the inverse of auxiliary start step as final step (conjugate) [length = 3 steps]
			CONJUGATE, // Sequence with an auxiliary start step, an algorithm and the inverse of auxiliary start step as final step (conjugate)
		};
		
		// Struct to store information about unit search sequences
		struct unit {
			static uint count; // Increased each time a search unit is created, used as identification
			uint id; // Unit identification
			sequenceTypes type; // Type of current sequence
			std::vector<alg::steps> mainSteps; // Steps allowed for the sequence main part
			std::vector<alg> mainAlgs; // Algorithms allowed for the sequence main part
			std::vector<alg::steps> auxSteps; // Auxiliary steps allowed for the conjugate (first and last step)	
			unit(const sequenceTypes uType) { id = ++count; type = uType; } // Constructor
			void setMainSteps(const std::vector<alg::steps>& s) { mainSteps = s; }
			void setAuxSteps(const std::vector<alg::steps>& s) { auxSteps = s; }
			void addMainAlg(const alg& a) { mainAlgs.push_back(a); } // Add algorithm for sequences
		};

		// Search level data
		struct level {
			std::vector<unit> units; // Each search level can have several search units
			bool check; // Check or no check solve
			level(const bool lcheck = true) { check = lcheck; } // Constructor (check enabled by default)
			void add(const unit& u) { units.push_back(u); } // Add a unit to the level
			void clear() { units.clear(); } // Clear level
			size_t size() const { return units.size(); } // Get number of search units in this level
		};

		search(const cube& c, policies p = policies::BEST) { cubeBase = c; policy = p; maxLevel = 0u; } // Constructor

		void clear() { branches.clear(); solves.clear(); levels.clear(); } // Clear branches, solves and levels
		void clearSolves() { solves.clear(); } // Clear solves
		void clearLevels() { levels.clear(); } // Clear search levels
		bool empty() const { return solves.empty(); } // Check if there are solves
		
		void addMandatorySolves(const cube::groups); // Add a group of slots that must be solved
		void addMandatorySolves(const cube::groups, const cube::spins);
		void addMandatoryPlaces(const cube::groups); // Add a group of slots that must be placed
		void addMandatoryPlaces(const cube::groups, const cube::spins);
		void addMandatoryOrient(const cube::groups); // Add a group of slots that must be oriented
		void addMandatoryOrient(const cube::groups, const cube::spins);
		void addOptionSolves(const cube::groups); // Add a group of slots that must be solved almost one from the list
		void addOptionSolves(const cube::groups, const cube::spins);
		void addOptionPlaces(const cube::groups); // Add a group of slots that must be placed almost one from the list
		void addOptionPlaces(const cube::groups, const cube::spins);
		void addLevel(const level& l) { levels.push_back(l); } // Add a search level
		void runPool(const int = 0); // Run search threads pool

		size_t getNumBranches() const { return branches.size(); }
		size_t getNumSolves() const { return solves.size(); }
		const alg& getBranch(const size_t n) const { return (n < branches.size() ? branches[n] : alg::emptyAlg); }
		const alg& getSolve(const size_t n) const { return (n < solves.size() ? solves[n] : alg::emptyAlg); }
		const std::vector<alg>& getSolves() const { return solves; }

		// Get the number of cores (threads) in the current system
        static uint getSystemCores() { return std::thread::hardware_concurrency(); }

		// Gets the inverted penultimate step in the given algorithm
		static alg::steps getPenultimateInverted(const alg& a) { return (a.size() < 2u) ? alg::steps::NONE : alg::getInverted(a.at(a.size() - 2u)); } 

		private:

		size_t currentBranch = 0u; // Current branch (increments every time a thread requires a branch)
		
		cube cubeBase; // Cube in the state to start the search
		
		policies policy; // Search in all levels (BEST) or only in the shortest found solves (SHORT)
		size_t maxLevel; // Maximum level for search
		
		cube::typeMasks mandatoryMaskSolves; // Masks to check mandatory solves
		std::vector<cube::typeMasks> optionMaskSolves; // Masks list to check optional solves
		u16 mandatoryEdgesMaskOrient = 0u, // Mask to check orientation for edges
			mandatoryCornersMaskOrient = 0u; // Mask to check orientation for corners
			
		std::vector<level> levels; // Levels for the search
		std::vector<alg> branches, solves; // Algorithms for root branches & search solves
		std::mutex mutexBranches, mutexSolves; // For multi-thread control

		void genBranches(); // Generate algorithms for root branches
		void runThread(); // Assigns branch searchs to threads
		void runBranch(const alg&, const cube&, size_t, const uint = 0u, size_t = 0u); // Single branch search (recursive)
		inline bool checkSolve(const cube&) const; // Check if given cube solves the pieces
		inline size_t getNextBranch(); // Gets the current chunk index and increments it
		inline void nextLevel(const alg&, const cube&, size_t); // Advances to the search next level
	};

}
