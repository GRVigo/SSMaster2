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

#include "evaluation.h"

namespace cubeR {

    class collection {
    
    private:

        struct _case {
            std::string name; // Case name
            alg setup; // Setup movements
            std::vector<alg> a; // Algorithms that solve the case
            void clear() { name.clear(); setup.clear(); a.clear(); }
        };

        std::string name; // Algorithms collection name
        std::string description; // Algorithms collection description
        std::vector<_case> cases; // Algorithms collection cases

	public:

        enum class policies {
            FIRST, SHORT, BEST, RANDOM
        };

        collection(const std::string& filename) { loadXML(filename); }
        collection(const char* filename) : collection(std::string(filename)) {}
        void clear() { name.clear(); description.clear(); cases.clear(); }
        bool empty(const size_t cn) const { return cn < getCasesNumber() ? cases[cn].a.empty() : true; }
        void setName(const std::string& n) { name = n; }
		void setDescription(const std::string& d) { description = d; }
        const std::string& getName() const { return name; }
        const std::string& getDescription() const { return description; }

		size_t getCasesNumber() const { return cases.size(); }
		const std::string getCaseName(const size_t nCase) const { return nCase < getCasesNumber() ? cases[nCase].name : "Invalid case number"; }
		const alg& getCaseSetup(const size_t nCase) const { return nCase < getCasesNumber() ? cases[nCase].setup : alg::emptyAlg; }
        void setCaseSetup(const alg& s, const size_t nCase) { cases[nCase].setup = s; } // No check

		size_t getAlgorithmsNumber(const size_t cn) const { return cn < getCasesNumber() ? cases[cn].a.size() : 0u; }
		size_t getAlgorithmsNumber() const { size_t n = 0u; for (size_t nc = 0u; nc < getCasesNumber(); nc++) n += getAlgorithmsNumber(nc); return n; }

        bool loadXML(const std::string&); // Load a collection of algorithms (algset) from an XML file
        bool saveXML(const std::string&) const; // Save a collection of algorithms to an XML file

        // Gets an algorithm from the given case number
        const alg& getAlg(const size_t, const size_t) const;
        const alg& getAlg(const size_t, const evaluation&, const policies = policies::FIRST) const;

        void addAlg(const alg&, const size_t);

        // Check all algorithms for given case an replace case setup if a best algorithm is found
	    void updateSetup(const size_t, const evaluation&);

    };
}
