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

#include "search.h"
#include "evaluation.h"
#include "collection.h"

namespace cubeR {

	class method {

		public:
		
		using phases = std::vector<alg>;
		using rotPair = std::pair<alg::steps, alg::steps>;
		
		enum class methods {
			NONE,
			CFOP, CF_1LLL, CF_EO_ZBLL, CF_EO_OCLL_PLL, CF_EO_COLL_EPLL, 
			ROUX_CMLL_L6E3L, ROUX_CMLL_L6E1L, ROUX_COLL_L6E3L, ROUX_COLL_L6E1L,
			PETRUS_ZBLL, PETRUS_OCLL_PLL, PETRUS_COLL_EPLL, 
			ZZ_ZBLL, ZZ_OCLL_PLL, ZZ_COLL_EPLL,
			LEOR_A_ZBLL, LEOR_A_OCLL_PLL, LEOR_A_COLL_EPLL, LEOR_B_ZBLL, LEOR_B_OCLL_PLL, LEOR_B_COLL_EPLL,
			CEOR_YRURU_CPLINE, CEOR_YRURU_NOCPLINE,
			MEHTA_TDR_ZBLL, MEHTA_TDR_OCLL_PLL, MEHTA_TDR_COLL_EPLL, MEHTA_6CO_6CP_L5EP, MEHTA_6CO_APDR_PLL, MEHTA_DCAL_CDRLL_L5EP, MEHTA_DCAL_JTLE_PLL,
			NAUTILUS_ZBLL, NAUTILUS_OCLL_PLL, NAUTILUS_COLL_EPLL, NAUTILUS_NCLL_L5E, NAUTILUS_NCOLL_L5E, NAUTILUS_TNCLL_L5E
		};
		
		enum class collections { 
			OLL, PLL, _1LLL, COLL, CMLL, EPLL, OCLL, ZBLL, ANTIZBLL, _2GLL,
			_6CP, _6CO, APDR, CDRLL, JTLE, TDR, NCLL, NCOLL, TNCLL, EODF, DCAL, EOLE, L5EP, L5E
		};
		
		enum class policies {
			SHORT, BEST
		};
		
		method(const methods m) : currentMethod(m), eval("data/scores.xml") { }
		void reset() { scramble.clear(); for (auto& s : sequences) s.clear(); }
		methods getMethod() const { return currentMethod; }
		const alg& getScramble() const { return scramble; }
		void setScramble(const alg& s) { scramble = s; }
		alg::metrics getMetric() const { return eval.getMetric(); }
		
		const phases& getSequence(const cube::spins, const size_t) const; // Get a solve single sequence

		// Set the inspections based on the search spins and the number of inspections for each spin
    	void setInspections(const std::vector<cube::spins>&, const uint);		
		
		// Initial phase search, solve the first group of pieces for all search spins
		double phaseInitial(const cube::groups, const cube::groups, const size_t, const int = 0);
		
		// Distribute initial phase solves among sequences
		void distributeInitialPhase(const std::vector<alg>&, const policies = policies::BEST);
		
		// Search for multiple groups without defined order and number of groups to solve (0 means all groups)
		double phaseMultiple(const std::vector<cube::groups>&, const std::vector<cube::groups>&, const size_t, const policies = policies::BEST, const int = 0);
		
		// Search to complete F2L (if needed) and last layer edges orientation
		double phaseEOLL(const policies = policies::BEST, const int = 0);
		
		// Search Roux 1x2x3 second block using moves that respect the first block
		double phaseRouxSB(const size_t, const policies = policies::BEST, const int = 0);

		// Search the Roux last six edges with U & M layer movements
    	double phaseRouxL6E(const policies = policies::BEST, const int = 0);

		// Search the best Petrus expanded block solve algorithm
    	double phasePetrusExpandedBlock(const policies = policies::BEST, const int = 0);

		// Orientate the other edges outside the block and solve the edge in DR position
    	double phasePetrusEODR(const policies = policies::BEST, const int = 0);
		
		// Orient all edges while simultaneously solving DF and DB (LEOR)
		double phaseEOStripe(const size_t, const policies = policies::BEST, const int = 0);
		
		// Solve the FL pairs (LEOR-B)
		double phaseFLPair(const policies = policies::BEST, const int = 0);
		
		// F2L complete search with edges previously oriented (LEOR)
		double phaseLEORF2L(const policies = policies::BEST, const int = 0);
		
		// Search the best YruRU CP solve algorithm
		double phaseYruRUCP(const policies = policies::BEST, const int = 0);

		// Search the best YruRU pEO extension solve algorithm
		double phaseYruRUpEO(const size_t, const policies = policies::BEST, const int = 0);

		// Complete the EO-BF in two phases
		double phaseYruRUEOBF(const size_t, const policies = policies::BEST, const int = 0);

		// F2L complete search using YruRU restrictions
    	double phaseYruRUF2L(const policies = policies::BEST, const int = 0);

		// Search 3 Quarters Belt - Solve 3 E-slice edges relative to the centers (Mehta)
		double phaseMehta3QB(const size_t, const policies = policies::BEST, const int = 0);

		// Search the best Nautilus second block solve algorithm with the given search depth
		double phaseNautilusSB(const size_t, const policies = policies::BEST, const int = 0);

		// Add the pair containing the DFR corner and FR edge
		double phaseNautilusPairdFR(const bool, const policies = policies::BEST, const int = 0);
		
		double phaseOLL(const collection::policies); // Search for last layer orientation (OLL)
		double phaseOCLL(const collection::policies); // Search to orient corners of last layer
		double phaseCOLL(const collection::policies); // Search to solve the corners of last layer
		double phasePLL(const collection::policies); // Search of permutation of last layer (PLL) + AUF
		double phaseEPLL(const collection::policies); // Search of edges permutation of last layer (EPLL) + AUF
		double phaseZBLL(const collection::policies); // Search of ZBLL + AUF
		double phase1LLL(const collection::policies); // Search of 1LLL + AUF
		double phaseCMLL(const collection::policies); // Search for solving last layer corners (CMLL) - Roux blocks not affected
		double phase2GLL(const collection::policies); // Search of solve of last layer (2GLL) + AUF
		double phaseMehtaEOLE(const collection::policies); // Edge Orientation + Last Edge
		double phaseMehta6CO(const collection::policies); // Orient the 6 remaining corners
		double phaseMehta6CP(const collection::policies); // Permute the 6 remaining corners
    	double phaseMehtaL5EP(const collection::policies); // Solve the cube by permuting the last 5 edges
		double phaseMehtaAPDR(const collection::policies); // Solve the DR block
		double phaseMehtaDCAL(const collection::policies); // Solve the 2 corners of the D layer
		double phaseMehtaCDRLL(const collection::policies); // Orient and permute the U layer corners (like COLL)
		double phaseMehtaJTLE(const collection::policies); // Orient the U layer corners while inserting the DR edge
		double phaseMehtaTDR(const collection::policies); // Solve the DR 1x1x3 block
		double phaseNautilusEODF(const collection::policies); // Orient the remaining six edges while placing the DF edge
   		double phaseNautilusNCLL(const collection::policies, const bool = false); // Nautilus NCLL search
		double phaseNautilusNCOLL(const collection::policies, const bool = false); // Nautilus NCOLL search
		double phaseNautilusTNCLL(const collection::policies, const bool = false); // Nautilus TNCLL search
    	double phaseNautilusL5E(const collection::policies); // Solve the cube by solving the last 5 edges

		// Get rotation steps to go from a start spin to a final spin
		static void getSpinsSteps(const cube::spins, const cube::spins, alg::steps&, alg::steps&);

		// Get the best algorithm from evaluation
		static const alg& getBestAlg(const evaluation&, const std::vector<alg>&, const policies = policies::BEST);

		static bool isYruRUCPBuilt(const cube&); // Corners orientations for YruRU CP
		static bool isMehta3QBBuilt(const cube& c) { // Check if the Mehta 3QB is built (also first block)
			return c.isSolved(cube::groups::BLOCK123_Dl) &&
					(c.isSolved(cube::groups::BELT_E_FR) || c.isSolved(cube::groups::BELT_E_FL) || 
					 c.isSolved(cube::groups::BELT_E_BR) || c.isSolved(cube::groups::BELT_E_BL));
		}
		static bool isMehtaEOLEBuilt(const cube& c) { 
			return c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && c.isOriented(cube::groups::CROSS_U);
		}
		static bool isMehta6COBuilt(const cube& c) { return isMehtaEOLEBuilt(c) && c.isOriented(cube::groups::CORNERS); }
		static bool isMehta6CPBuilt(const cube& c) { return isMehtaEOLEBuilt(c) && c.isSolved(cube::groups::CORNERS); }
		static bool isMehtaAPDRBuilt(const cube& c) { return c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U); }
		static bool isMehtaDCALBuilt(const cube& c) {
			return isMehtaEOLEBuilt(c) && c.isSolved(cube::groups::DFR) && c.isSolved(cube::groups::DBR);
		}
		static bool isMehtaCDRLLBuilt(const cube& c) { return isMehtaDCALBuilt(c) && c.isSolved(cube::groups::CORNERS_U); }
		static bool isMehtaJTLEBuilt(const cube& c) { return isMehtaAPDRBuilt(c); } // Check if the Mehta JTLE is built (same conditions than APDR)
		static bool isMehtaTDRBuilt(const cube& c) { return c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U); }
		static bool isNautilusBlocksBuilt(const cube& c) { return c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr); } // Check if Nautilus blocks are built
		static bool isNautilusNCLLBuilt(const cube& c) { // NCLL
			return isNautilusBlocksBuilt(c) && c.isSolved(cube::groups::PAIR_dFR) && c.isSolved(cube::groups::PAIR_dFL) &&
			 	   c.isSolved(cube::groups::PAIR_dBR) && c.isSolved(cube::groups::PAIR_dBL) && c.isOriented(cube::groups::CORNERS);
		} 
		static bool isNautilusEODFBuilt(const cube& c) { // EODF
			return isNautilusBlocksBuilt(c) && c.isSolved(cube::groups::DF) && c.isOriented(cube::groups::CROSS_U);
		} 
		
		const static phases emptyPhase; // Empty phase
		
		private:
		
		const methods currentMethod;
		const evaluation eval;
		alg scramble;
		std::array<std::vector<phases>, 24u> sequences;

		const static collection algsOLL, algsPLL, algsZBLL, algs1LLL, algsOCLL, algsCOLL, algsEPLL, algsCMLL, algs2GLL,
								algsEOLE, algs6CO, algs6CP, algsL5EP, algsAPDR, algsDCAL, algsCDRLL, algsJTLE, algsTDR, // Mehta algsets
								algsEODF, algsNCLL, algsNCOLL, algsTNCLL, algsL5E; // Nautilus algsets

		static uint rateAlg(const evaluation&, const alg&, const policies); // Rate algorithm only
		static uint rateF2LPair(const cube&, const cube::groups, const policies); // Rate a single F2L pair
    	static uint rateCross(const evaluation&, const cube&, const alg&, const policies); // Rate CFOP cross
		static uint rateRouxFB(const evaluation&, const cube&, const alg&, const policies); // Rate Roux first blocks
		static uint rateRouxSB(const evaluation&, const cube&, const alg&, const policies); // Rate Roux second blocks
    	static uint ratePetrusFB(const evaluation&, const cube&, const alg&, const policies); // Rate Petrus first block
		static uint ratePetrusEB(const evaluation&, const cube&, const alg&, const policies); // Rate Petrus expanded block
		static uint ratePetrusF2L(const evaluation&, const cube&, const alg&, const policies); // Rate Petrus first two layers
    	static uint rateZZEOX(const evaluation&, const cube&, const alg&, const policies); // Rate ZZ EOX
		static uint rateLEOREOStripe(const evaluation&, const cube&, const alg&, const policies); // Rate LEOR EO stripe
		static uint rateLEORFLPair(const evaluation&, const cube&, const alg&, const policies); // Rate LEOR-B FL pair
		static uint rateCEORCPLine(const evaluation&, const cube&, const alg&, const policies); // Rate CEOR CP line
		static uint rateCEORCPLine_NoCP(const evaluation&, const cube&, const alg&, const policies); // Rate CEOR CP line, avoid CP
		static uint rateYruRUpEO(const evaluation&, const cube&, const alg&, const policies); // Rate YruRU pEO
		static uint rateYruRUEO(const evaluation&, const cube&, const alg&, const policies); // Rate YruRU EO
		static uint rateYruRUEOBF(const evaluation&, const cube&, const alg&, const policies); // Rate YruRU EO+BF
    	static uint rateMehtaFB(const evaluation&, const cube&, const alg&, const policies); // Rate Mehta first block
		static uint rateNautilusFB(const evaluation&, const cube&, const alg&, const policies); // Rate Nautilus first block
    
		// Generate rotation pairs to change between spins
		static std::array<std::array<rotPair, 24u>, 24u> genSpinsRotations();
		const static std::array<std::array<rotPair, 24u>, 24u> spinsRotations; // Rotation pairs to change between spins
	};
}
