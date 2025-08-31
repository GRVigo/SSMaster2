/*  This file is part of "GR Cube"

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
	grvigo@hotmail.com
*/

#pragma once

#include <string>
#include <vector>
#include <set>

#include "alg.h"

namespace cubeR {
    class reductions { // Algorithms reductions class

	public:
		reductions() { }
        reductions(const std::string& s) { loadXMLReductions(s); } // Initialize reductions algorithms
        ~reductions() { } // Destructor

		void reset();
		
    	bool loadXMLReductions(const std::string&); // Load algorithms for reductions from an XML file
		bool saveXMLReductions(const std::string&) const; // Save algorithms for reductions to an XML file

		// Add given reduction algorithm and his family (AUF is added if needed) only if it has the correct size
		void add(std::set<alg>&, const alg&);
		
		bool prepareReduct(alg&);
		void populateReducts();

		// Add new reductions with the algorithms from a text file, returns teh number of reductions added
		size_t addFromTxtFile(const std::string&); 

		size_t check(const alg&) const; // Checks if a subalgorithm can be reduced

		// Gets the index of the best reduction for given algorithm
		// int getReductIndex(const alg&) const;

		// Apply a reduction to given algorithm
		// alg apply(const alg&) const;

	private:
        std::array<std::vector<alg>, 4u> reducts8; // 8 movements reduction algorithms
		std::array<std::vector<alg>, 5u> reducts9, reducts10; // 9 & 10 movements reduction algorithms
		std::array<std::vector<alg>, 6u> reducts11, reducts12; // 11 & 12 movements reduction algorithms
		std::array<std::vector<alg>, 7u> reducts13, reducts14; // 13 & 14 movements reduction algorithms
		std::array<std::vector<alg>, 8u> reducts15; // 15 movements reduction algorithms
	};
}
