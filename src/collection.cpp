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

#include "collection.h"
#include "tinyxml2.h"

#include <random>
#include <algorithm>

using namespace tinyxml2;

namespace cubeR {

    // Load a collection of algorithms (algset) from an XML file
    bool collection::loadXML(const std::string& XMLfilename) {
        clear(); // Clear current collection
        XMLDocument col_xml;
        if (col_xml.LoadFile(XMLfilename.c_str()) != XML_SUCCESS) return false; // Read existing file
        XMLNode* pRoot = col_xml.FirstChild();
        if (pRoot != nullptr) {   
			XMLElement* pElementRoot = pRoot->ToElement();
			
			// Read algset name
            const char* sName = pElementRoot->Attribute("Name");
            name = sName;

			// Read algset description
            const char* sDescription = pElementRoot->Attribute("Description");
            description = sDescription;

			// Read cases
            XMLElement* pElementCase = pRoot->FirstChildElement("Case");
            _case auxCase;
            while (pElementCase != nullptr) {
                auxCase.clear();
                const char* sCaseName = pElementCase->GetText();
                auxCase.name = sCaseName == nullptr ? "No case name" : sCaseName;
				XMLElement* pElementSetup = pElementCase->FirstChildElement("Setup");
				while (pElementSetup != nullptr) {
					const char* sSetup = pElementSetup->GetText();
                    if (sSetup != nullptr) auxCase.setup = alg(sSetup);
					// There should be only one setup algorithm, if there is more than one, only the last one will be used
					pElementSetup = pElementSetup->NextSiblingElement("Setup"); 
				}
                XMLElement* pElementAlg = pElementCase->FirstChildElement("Algorithm");
                while (pElementAlg != nullptr) {
                    const char* sAlgorithm = pElementAlg->GetText();
                    if (sAlgorithm != nullptr) auxCase.a.push_back(alg(sAlgorithm));
					pElementAlg = pElementAlg->NextSiblingElement("Algorithm");
                }
				cases.push_back(auxCase);
                pElementCase = pElementCase->NextSiblingElement("Case");
            }
        }
        return cases.empty() ? false : true;
    }

	// Save a collection of algorithms to an XML file
    bool collection::saveXML(const std::string& XMLFilename) const {
        XMLDocument col_xml;

        XMLNode* pCollection = col_xml.NewElement("Collection"); // Collection root node
        XMLElement* pElementRoot = pCollection->ToElement();
        pElementRoot->SetAttribute("Name", name.c_str());
        pElementRoot->SetAttribute("Description", description.c_str());
        pElementRoot->SetAttribute("CasesNumber", std::to_string(cases.size()).c_str());
        col_xml.InsertFirstChild(pCollection);

        size_t nCase = 0u;
        for (const auto& c : cases) {
            XMLElement* pElementCase = col_xml.NewElement("Case");
            pElementCase->SetText(c.name.c_str());
            pElementCase->SetAttribute("Index", std::to_string(nCase).c_str());

			XMLElement* pElementSetup = col_xml.NewElement("Setup");
            pElementSetup->SetText(c.setup.toString().c_str());
            pElementCase->InsertEndChild(pElementSetup);
				
            for (const auto& a : c.a) {
                XMLElement* pElementAlg = col_xml.NewElement("Algorithm");
                pElementAlg->SetText(a.toString().c_str());
                pElementCase->InsertEndChild(pElementAlg);
            }

            pCollection->InsertEndChild(pElementCase);
            nCase++;
        }

        return col_xml.SaveFile(XMLFilename.c_str()) == XML_SUCCESS;
    }

    // Gets an algorithm from the given case number
    const alg& collection::getAlg(const size_t nCase, const size_t nAlg) const {
        return nAlg < getAlgorithmsNumber(nCase) ? cases[nCase].a[nAlg] : alg::emptyAlg;
    }

    // Get algorithm from collection in base a policy
    const alg& collection::getAlg(const size_t cn, const evaluation& ev, const policies p) const {
		size_t pos = 0u;
        // If there is only one algorithm or first demanded, nothing to choose
		if (p == policies::FIRST || getAlgorithmsNumber(cn) <= 1u) pos = 0u;
		else if (p == policies::SHORT) { // Shortest algorithm for current case
            size_t min_metric = 0u, n = 0u;
			for (const auto& a : cases[cn].a) {
                const size_t met = a.metric(ev.getMetric());
				if (n == 0u || met < min_metric) {
					min_metric = met;
					pos = n;
				}
				n++;
			}
			std::vector<size_t> pAux;
            pos = 0u;
			for (const auto& a : cases[cn].a) {
                if (a.metric(ev.getMetric()) == min_metric) pAux.push_back(pos);
                pos++;
            }
			if (!pAux.empty()) {
				float min_score = 0.0f, score;
				size_t n = 0u;
				for (const auto b : pAux) {
					score = ev.getEvaluation(cases[cn].a[b]);
					if (n == 0u || score < min_score) {
						min_score = score;
						pos = n;
					}
					n++;
				}
			}
		}
		else if (p == policies::BEST) { // Algorithm with best (lower) score
			float min_score = 0.0f, score;
			size_t n = 0u;
			for (const auto& a : cases[cn].a) {
				score = ev.getEvaluation(a);
				if (n == 0u || score < min_score) {
					min_score = score;
					pos = n;
				}
				n++;
			}
		}
		else if (p == policies::RANDOM) { // Random algorithm from current case
			std::random_device dev;
			std::mt19937 rng(dev());
			std::uniform_int_distribution<std::mt19937::result_type> distribution(0u, getAlgorithmsNumber(cn) - 1u);
			pos = distribution(rng);
		}
		return getAlg(cn, pos);
    }

	void collection::addAlg(const alg& a, const size_t nCase) {
		if (nCase < getCasesNumber()) cases[nCase].a.push_back(a);
	}

    // Check all algorithms for given case an replace case setup if a best algorithm is found
	void collection::updateSetup(const size_t nCase, const evaluation& eval) {
        const size_t setupLength = cases[nCase].setup.size();
        std::vector<alg> candidates;
        candidates.push_back(cases[nCase].setup.getSameAxisSorted());
        for (const auto& a : cases[nCase].a) {
            alg s = a.getDeveloped().getSimplified().getWithoutRotations();
            if (s.size() <= setupLength) candidates.push_back(s.getInverted().getSameAxisSorted());
        }
        std::sort(candidates.begin(), candidates.end(), [](auto a1, auto a2) { return a1 < a2; });
        candidates.erase(std::unique(candidates.begin(), candidates.end()), candidates.end());

        std::sort(candidates.begin(), candidates.end(), [](auto a1, auto a2) { return a1.size() < a2.size(); });

        const size_t bestLength = candidates.front().size();
        size_t bestSetupIndex = 0u;
        float bestEval = 0.0f;
        for (size_t n = 0u; n < candidates.size(); n++) {
            const float newEval = eval.getEvaluation(candidates[n]);
            if (n == 0u || (candidates[n].size() == bestLength && newEval < bestEval)) {
                bestEval = newEval;
                bestSetupIndex = n;
            }
        }
        cases[nCase].setup = candidates[bestSetupIndex];
	}
}
