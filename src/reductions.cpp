/*  This file is part of "GR Cube"

	Copyright (C) 2022 German Ramos Rodriguez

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

#include <iostream>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <algorithm>

#include "tinyxml2.h"

#include "reductions.h"
#include "cube.h"

using namespace tinyxml2;

namespace cubeR {
	
	void reductions::reset() {
		for (auto& r : reducts8) r.clear();
		for (auto& r : reducts9) r.clear();
		for (auto& r : reducts10) r.clear();
		for (auto& r : reducts11) r.clear();
		for (auto& r : reducts12) r.clear();
		for (auto& r : reducts13) r.clear();
		for (auto& r : reducts14) r.clear();
		for (auto& r : reducts15) r.clear();
	}

	// Load algorithms for reductions from an XML file - algorithms must be sorted for each length
    bool reductions::loadXMLReductions(const std::string& xmlFileName) {
		reset();
        XMLDocument xmlReduct;
        if (xmlReduct.LoadFile(xmlFileName.c_str()) != XML_SUCCESS) return false; // Read existing file
        XMLNode* pRoot = xmlReduct.FirstChild();
        if (pRoot != nullptr) {
			XMLElement* pElementRoot = pRoot->ToElement();
			XMLElement* pElementAlg = pElementRoot->FirstChildElement("Algorithm");
			while (pElementAlg != nullptr) {
				const char* sAlgorithm = pElementAlg->GetText();
				if (sAlgorithm != nullptr) {
					alg a = alg(sAlgorithm);
					switch (a.size()) {
						case 8u: reducts8[0].push_back(a); break;
						case 9u: reducts9[0].push_back(a); break;
						case 10u: reducts10[0].push_back(a); break;
						case 11u: reducts11[0].push_back(a); break;
						case 12u: reducts12[0].push_back(a); break;
						case 13u: reducts13[0].push_back(a); break;
						case 14u: reducts14[0].push_back(a); break;
						case 15u: reducts15[0].push_back(a); break;
						default: break;
					}
				}
				pElementAlg = pElementAlg->NextSiblingElement("Algorithm");
			}
        }
		populateReducts();
        return true;
    }
	
	void reductions::populateReducts() {
		for (size_t r = 1u; r < reducts8.size(); r++)
			for (size_t n = 0u; n < reducts8[0u].size(); n++)
				reducts8[r].push_back(reducts8[0u][n].getSubAlg(0u, 8u - r));
			
		for (size_t r = 1u; r < reducts9.size(); r++)
			for (size_t n = 0u; n < reducts9[0u].size(); n++)
				reducts9[r].push_back(reducts9[0u][n].getSubAlg(0u, 9u - r));
			
		for (size_t r = 1u; r < reducts10.size(); r++)
			for (size_t n = 0u; n < reducts10[0u].size(); n++)
				reducts10[r].push_back(reducts10[0u][n].getSubAlg(0u, 10u - r));
			
		for (size_t r = 1u; r < reducts11.size(); r++)
			for (size_t n = 0u; n < reducts11[0u].size(); n++)
				reducts11[r].push_back(reducts11[0u][n].getSubAlg(0u, 11u - r));
			
		for (size_t r = 1u; r < reducts12.size(); r++)
			for (size_t n = 0u; n < reducts12[0u].size(); n++)
				reducts12[r].push_back(reducts12[0u][n].getSubAlg(0u, 12u - r));
			
		for (size_t r = 1u; r < reducts13.size(); r++)
			for (size_t n = 0u; n < reducts13[0u].size(); n++)
				reducts13[r].push_back(reducts13[0u][n].getSubAlg(0u, 13u - r));
			
		for (size_t r = 1u; r < reducts14.size(); r++)
			for (size_t n = 0u; n < reducts14[0u].size(); n++)
				reducts14[r].push_back(reducts14[0u][n].getSubAlg(0u, 14u - r));
			
		for (size_t r = 1u; r < reducts15.size(); r++)
			for (size_t n = 0u; n < reducts15[0u].size(); n++)
				reducts15[r].push_back(reducts15[0u][n].getSubAlg(0u, 15u - r));

		for (auto& r : reducts8) r.shrink_to_fit();
		for (auto& r : reducts9) r.shrink_to_fit();
		for (auto& r : reducts10) r.shrink_to_fit();
		for (auto& r : reducts11) r.shrink_to_fit();
		for (auto& r : reducts12) r.shrink_to_fit();
		for (auto& r : reducts13) r.shrink_to_fit();
		for (auto& r : reducts14) r.shrink_to_fit();
		for (auto& r : reducts15) r.shrink_to_fit();
	}

	// Save algorithms for reductions to an XML file
    bool reductions::saveXMLReductions(const std::string& xmlFileName) const {
        XMLDocument xmlReduct;
        XMLNode* pReductions = xmlReduct.NewElement("Reductions"); // Collection root node
        xmlReduct.InsertFirstChild(pReductions);
		for (const auto& r : reducts8[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts9[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts10[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts11[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts12[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts13[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts14[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
		for (const auto& r : reducts15[0u]) {
			XMLElement* pElementAlg = xmlReduct.NewElement("Algorithm");
			pElementAlg->SetText(r.toString().c_str());
			pReductions->InsertEndChild(pElementAlg);
		}
        return xmlReduct.SaveFile(xmlFileName.c_str()) == XML_SUCCESS;
    }
	
	// Add new reductions with the algorithms from a text file, returns the number of reductions added
	size_t reductions::addFromTxtFile(const std::string& fileName) {
		std::ifstream txtFile;
        txtFile.open(fileName.c_str());
        if (!txtFile.is_open()) return 0u;
		std::set<alg> setReducts8(reducts8[0].begin(), reducts8[0].end());
		std::set<alg> setReducts9(reducts9[0].begin(), reducts9[0].end());
		std::set<alg> setReducts10(reducts10[0].begin(), reducts10[0].end());
		std::set<alg> setReducts11(reducts11[0].begin(), reducts11[0].end());
		std::set<alg> setReducts12(reducts12[0].begin(), reducts12[0].end());
		std::set<alg> setReducts13(reducts13[0].begin(), reducts13[0].end());
		std::set<alg> setReducts14(reducts14[0].begin(), reducts14[0].end());
		std::set<alg> setReducts15(reducts15[0].begin(), reducts15[0].end());
		reset();
		size_t numReductsAdded = 0u;
		// Read all the new algorithms
		std::string line;
        while (std::getline(txtFile, line)) {
            if (line.empty()) continue;
			alg a = alg(line.c_str());
			if (prepareReduct(a)) {
				numReductsAdded++;
				switch (a.size()) {
					case 8u: add(setReducts8, a); break;
					case 9u: add(setReducts9, a); break;
					case 10u: add(setReducts10, a); break;
					case 11u: add(setReducts11, a); break;
					case 12u: add(setReducts12, a); break;
					case 13u: add(setReducts13, a); break;
					case 14u: add(setReducts14, a); break;
					case 15u: add(setReducts15, a); break;
					default: numReductsAdded--; break;
				}
			}
            
        }
        txtFile.close();
		std::copy(setReducts8.begin(), setReducts8.end(), std::back_inserter(reducts8[0]));
		std::copy(setReducts9.begin(), setReducts9.end(), std::back_inserter(reducts9[0]));
		std::copy(setReducts10.begin(), setReducts10.end(), std::back_inserter(reducts10[0]));
		std::copy(setReducts11.begin(), setReducts11.end(), std::back_inserter(reducts11[0]));
		std::copy(setReducts12.begin(), setReducts12.end(), std::back_inserter(reducts12[0]));
		std::copy(setReducts13.begin(), setReducts13.end(), std::back_inserter(reducts13[0]));
		std::copy(setReducts14.begin(), setReducts14.end(), std::back_inserter(reducts14[0]));
		std::copy(setReducts15.begin(), setReducts15.end(), std::back_inserter(reducts15[0]));
		populateReducts();

		return numReductsAdded;
	}
	
	// Prepare reduction algorithm adding AUF if needed
	bool reductions::prepareReduct(alg& a) {
		cube c(a);
		if (!c.isSolved()) {
			c.U();
			if (c.isSolved()) a.append(alg::steps::U);
			else {
				c.U();
				if (c.isSolved()) a.append(alg::steps::U2);
				else {
					c.U();
					if (c.isSolved()) a.append(alg::steps::Up);
					else return false;
				}
			}
		}		
		do { a = a << 1u; }	while (a.shrinkLast());
		return a.size() >= 8u && a.size() <= 15u;
	}

	// Add given reduction algorithm and his family - no checks
	void reductions::add(std::set<alg>& setReducts, const alg& a) {
		alg an;
		for (size_t n = 0u; n < a.size(); n++) {
			an = a >> n;
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
			an.x();
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
			an.x();
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
			an.x();
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
			an.x();
			an.z();
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
			an.z2();
			setReducts.insert(an);
			setReducts.insert(an.getRotated(alg::steps::y));
			setReducts.insert(an.getRotated(alg::steps::y2));
			setReducts.insert(an.getRotated(alg::steps::yp));
		}
	}

	// Checks if a subalgorithm can be reduced
	size_t reductions::check(const alg& a) const {

		size_t testReduct = 15u; // Size of the sub-algorithm to try to reduce
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[0].begin(), reducts15[0].end(), b)) return testReduct;
			}
		}
		testReduct = 14u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[1].begin(), reducts15[1].end(), b)) return testReduct;
				if (std::binary_search(reducts14[0].begin(), reducts14[0].end(), b)) return testReduct;
			}
		}
		testReduct = 13u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[2].begin(), reducts15[2].end(), b)) return testReduct;
				if (std::binary_search(reducts14[1].begin(), reducts14[1].end(), b)) return testReduct;
				if (std::binary_search(reducts13[0].begin(), reducts13[0].end(), b)) return testReduct;
			}
		}
		testReduct = 12u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[3].begin(), reducts15[3].end(), b)) return testReduct;
				if (std::binary_search(reducts14[2].begin(), reducts14[2].end(), b)) return testReduct;
				if (std::binary_search(reducts13[1].begin(), reducts13[1].end(), b)) return testReduct;
				if (std::binary_search(reducts12[0].begin(), reducts12[0].end(), b)) return testReduct;
			}
		}
		testReduct = 11u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[4].begin(), reducts15[4].end(), b)) return testReduct;
				if (std::binary_search(reducts14[3].begin(), reducts14[3].end(), b)) return testReduct;
				if (std::binary_search(reducts13[2].begin(), reducts13[2].end(), b)) return testReduct;
				if (std::binary_search(reducts12[1].begin(), reducts12[1].end(), b)) return testReduct;
				if (std::binary_search(reducts11[0].begin(), reducts11[0].end(), b)) return testReduct;
			}
		}
		testReduct = 10u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[5].begin(), reducts15[5].end(), b)) return testReduct;
				if (std::binary_search(reducts14[4].begin(), reducts14[4].end(), b)) return testReduct;
				if (std::binary_search(reducts13[3].begin(), reducts13[3].end(), b)) return testReduct;
				if (std::binary_search(reducts12[2].begin(), reducts12[2].end(), b)) return testReduct;
				if (std::binary_search(reducts11[1].begin(), reducts11[1].end(), b)) return testReduct;
				if (std::binary_search(reducts10[0].begin(), reducts10[0].end(), b)) return testReduct;
			}
		}
		testReduct = 9u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[6].begin(), reducts15[6].end(), b)) return testReduct;
				if (std::binary_search(reducts14[5].begin(), reducts14[5].end(), b)) return testReduct;
				if (std::binary_search(reducts13[4].begin(), reducts13[4].end(), b)) return testReduct;
				if (std::binary_search(reducts12[3].begin(), reducts12[3].end(), b)) return testReduct;
				if (std::binary_search(reducts11[2].begin(), reducts11[2].end(), b)) return testReduct;
				if (std::binary_search(reducts10[1].begin(), reducts10[1].end(), b)) return testReduct;
				if (std::binary_search(reducts9[0].begin(), reducts9[0].end(), b)) return testReduct;
			}
		}
		testReduct = 8u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts15[7].begin(), reducts15[7].end(), b)) return testReduct;
				if (std::binary_search(reducts14[6].begin(), reducts14[6].end(), b)) return testReduct;
				if (std::binary_search(reducts13[5].begin(), reducts13[5].end(), b)) return testReduct;
				if (std::binary_search(reducts12[4].begin(), reducts12[4].end(), b)) return testReduct;
				if (std::binary_search(reducts11[3].begin(), reducts11[3].end(), b)) return testReduct;
				if (std::binary_search(reducts10[2].begin(), reducts10[2].end(), b)) return testReduct;
				if (std::binary_search(reducts9[1].begin(), reducts9[1].end(), b)) return testReduct;
				if (std::binary_search(reducts8[0].begin(), reducts8[0].end(), b)) return testReduct;
			}
		}
		testReduct = 7u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts13[6].begin(), reducts13[6].end(), b)) return testReduct;
				if (std::binary_search(reducts12[5].begin(), reducts12[5].end(), b)) return testReduct;
				if (std::binary_search(reducts11[4].begin(), reducts11[4].end(), b)) return testReduct;
				if (std::binary_search(reducts10[3].begin(), reducts10[3].end(), b)) return testReduct;
				if (std::binary_search(reducts9[2].begin(), reducts9[2].end(), b)) return testReduct;
				if (std::binary_search(reducts8[1].begin(), reducts8[1].end(), b)) return testReduct;
			}
		}
		testReduct = 6u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts11[5].begin(), reducts11[5].end(), b)) return testReduct;
				if (std::binary_search(reducts10[4].begin(), reducts10[4].end(), b)) return testReduct;
				if (std::binary_search(reducts9[3].begin(), reducts9[3].end(), b)) return testReduct;
				if (std::binary_search(reducts8[2].begin(), reducts8[2].end(), b)) return testReduct;
			}
		}
		testReduct = 5u;
		if (a.size() >= testReduct) {
			for (size_t p = 0u; p <= a.size() - testReduct; p++) {
				const alg b = a.getSubAlg(p, testReduct);
				if (std::binary_search(reducts9[4].begin(), reducts9[4].end(), b)) return testReduct;
				if (std::binary_search(reducts8[3].begin(), reducts8[3].end(), b)) return testReduct;
			}
		}
		return 0u;
	}
	/*
	// Gets the index of the best reduction for given algorithm
	int reductions::getReductIndex(const alg& a) const {
		if (a.size() <= (sizeReducts >> 1) || a.size() > sizeReducts) return -1;
		for (size_t s = a.size(); s > (sizeReducts >> 1); s--)
			for (size_t p = 0u; p <= a.size() - s; p++) {
				const alg b = a.getSubAlg(p, s);
				std::vector<alg>::const_iterator it = std::lower_bound(reducts.begin(), reducts.end(), b);
				if (it != reducts.end() && it->getSubAlg(0u, b.size()) == b)
			}
		

		if (it != reducts.end() && it->getSubAlg(0u, a.size()) == a) {
			size_t position = std::distance(reducts.begin(), it);
			return true;
		}
		return false;
	}

	// Apply a reduction to given algorithm
	Algorithm Reductions::Apply(const Algorithm& A) const
	{
		const int reduct = BestReduction(A);

		if (reduct < 0) return A;

		const Algorithm Reduct = Reds[reduct];
		uint n_coincidences = 0u, pos_reduct = 0u;

		for (uint i = 0u; i < A.Size(); i++)
		{
			if (A.AtNV(i) != Reduct.First()) continue;
			uint current_coinc = 1u;
			const uint n_steps = (Reduct.Size() < A.Size() - i) ? Reduct.Size() : A.Size() - i;

			for (uint j = 1u; j < n_steps; j++) 
			{
				if (A.AtNV(i+j) == Reduct.AtNV(j)) current_coinc++;
				else break;
			}

			if (current_coinc > n_coincidences)
			{
				n_coincidences = current_coinc;
				pos_reduct = i;
				if (n_coincidences == Reduct.Size()) break;
			}
		}

		if (n_coincidences <= (Reduct.Size() / 2u)) return A;

		Algorithm RAlg;
		
		for (uint p = 0u; p < pos_reduct; p++) RAlg.Append(A.AtNV(p));

		Algorithm Reduced = Reduct.GetSubAlgorithm(n_coincidences, Reduct.Size() - n_coincidences);
		Reduced.TransformReverseInvert();

		RAlg.Append(Reduced);

		for (uint p = pos_reduct + n_coincidences; p < A.Size(); p++) RAlg.Append(A.AtNV(p));

		return RAlg;
	}
	*/
}
