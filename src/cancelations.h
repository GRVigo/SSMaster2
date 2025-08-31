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

	class cancellations {
	public:
		
		static alg getCanc(const alg&); // Returns the algorithm with cancellations applied
			
		// Get number of cancellations loaded
		static size_t numCancellation2() { return cancellations2.size(); }
		static size_t numCancellation3() { return cancellations3.size(); }
		
	private:
		
		const static std::vector<alg> cancellations2, cancellations3; // Cancellations

		// Load a collection of cancellation algorithms from an XML file
		static std::vector<alg> loadXMLCancellations(const std::string&);
	};
}