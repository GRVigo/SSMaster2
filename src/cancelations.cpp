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

#include "cancelations.h"
#include "tinyxml2.h"

using namespace tinyxml2;

namespace cubeR {

	const std::vector<alg> cancellations::cancellations2 = loadXMLCancellations("data/cancel2.xml"), // Load two steps cancellations
						   cancellations::cancellations3 = loadXMLCancellations("data/cancel3.xml"); // Load three steps cancellations
	
	// Returns the algorithm with cancellations applied
	alg cancellations::getCanc(const alg& a) {
		alg aCanc, aDev = a.getDeveloped().getShrinked();

		size_t i;
		for (i = 0u; i < aDev.size() - 2u; i++) {
			const bool flagAllTurns = alg::isRotation(aDev.at(i)) && alg::isRotation(aDev.at(i + 1u)) && alg::isRotation(aDev.at(i + 2u));
			if (alg::sameAxis(aDev.at(i), aDev.at(i + 1u)) || flagAllTurns) {
				if (alg::sameAxis(aDev.at(i), aDev.at(i + 2u)) || flagAllTurns) { // Test three steps cancellations
					bool flagFound = false;
					const alg a3 = aDev.getSubAlg(i, 3u);
					for (size_t n = 0u; n < cancellations3.size(); n += 2u) {
						if (a3 == cancellations3[n]) {
							aCanc += cancellations3[n + 1u];
							i += 2u;
							flagFound = true;
							break;
						}
					}
					if (!flagFound) { // Test two steps cancellations
						const alg a2 = aDev.getSubAlg(i, 2u);
						for (size_t n = 0u; n < cancellations2.size(); n += 2u) {
							if (a2 == cancellations2[n]) {
								aCanc += cancellations2[n + 1u];
								flagFound = true;
								i++;
								break;
							}
						}
						if (!flagFound) aCanc.append(aDev.at(i));
					}
				}
				else if (!flagAllTurns) { // Test two steps cancellations
					bool flagFound = false;
					const alg a2 = aDev.getSubAlg(i, 2u);
					for (size_t n = 0u; n < cancellations2.size(); n += 2u) {
						if (a2 == cancellations2[n]) {
							aCanc += cancellations2[n + 1u];
							flagFound = true;
							i++;
							break;
						}
					}
					if (!flagFound) aCanc.append(aDev.at(i));
				}
			}
			else aCanc.append(aDev.at(i));
		}
		if (i == aDev.size() - 2u) { // Two steps left
			if (alg::sameAxis(aDev.at(aDev.size() - 2u), aDev.at(aDev.size() - 1u))) { // Test the last two steps
				bool flagFound = false;
				const alg a2 = aDev.getSubAlg(aDev.size() - 2u, 2u);
				for (size_t n = 0u; n < cancellations2.size(); n += 2u) {
					if (a2 == cancellations2[n]) {
						aCanc += cancellations2[n + 1u];
						flagFound = true;
						break;
					}
				}
				if (!flagFound) {
					aCanc.append(aDev.at(aDev.size() - 2u));
					aCanc.append(aDev.at(aDev.size() - 1u));
				}
			}
			else {
				aCanc.append(aDev.at(aDev.size() - 2u));
				aCanc.append(aDev.at(aDev.size() - 1u));
			}
		}
		else if (i == aDev.size() - 1u) { // One step left
			aCanc.append(aDev.at(aDev.size() - 1u));
		}
		return aCanc.getShrinked();
	}
	
	// Load a collection of cancellation algorithms from an XML file
	std::vector<alg> cancellations::loadXMLCancellations(const std::string& XMLFilename) {
		std::vector<alg> canc;
		XMLDocument canc_xml;
		if (canc_xml.LoadFile(XMLFilename.c_str()) != XML_SUCCESS) return canc; // Read existing file
		XMLNode* pRoot = canc_xml.FirstChild();
		if (pRoot != nullptr) {
			XMLElement* pElementCalc = pRoot->FirstChildElement("Cancellation");
			while (pElementCalc != nullptr) {
				const char* s_Source = pElementCalc->Attribute("Source");
				const char* s_Target = pElementCalc->Attribute("Target");
				if (s_Source != nullptr && s_Target != nullptr) {
					canc.push_back(alg(s_Source));
					canc.push_back(alg(s_Target));
				}
				pElementCalc = pElementCalc->NextSiblingElement("Cancellation");
			}
		}
		return canc;
	}
}
