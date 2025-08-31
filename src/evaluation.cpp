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

#include "evaluation.h"
#include "cube.h"
#include "tinyxml2.h"
#include <map>
#include <iostream>
#include <string>
#include <locale>
#include <sstream>
#include <iomanip>

using namespace tinyxml2;

namespace cubeR {

    std::string evaluation::to_string_with_point(const float number) {
        std::ostringstream oss;
        oss.imbue(std::locale("C")); // Configurar el local a "C" para usar punto como separador decimal
        oss << std::fixed << std::setprecision(6) << number;
        return oss.str();
    }

    bool evaluation::from_string_with_point(const std::string& str, float &result) {
        std::stringstream ss(str);
        ss >> result;
        return !ss.fail();
    }

    // Base algorithms must start by <F> movement
    bool evaluation::normalizeAlgorithm(alg& a) {
        if (a.empty()) return false;
        if (alg::isBMov(a.first())) a.y2();
        if (alg::isRMov(a.first())) a.y();
        if (alg::isLMov(a.first())) a.yp();
        return alg::isFMov(a.first());
    }

    // Load scoring parameters from an XML file
	bool evaluation::loadXML(const std::string& XMLfilename) {

        static const std::map<std::string, alg::metrics> metricMap = {
            { "HTM", alg::metrics::HTM },
            { "QTM", alg::metrics::QTM },
            { "STM", alg::metrics::STM },
            { "ETM", alg::metrics::ETM },
            { "ATM", alg::metrics::ATM }
        };

		XMLDocument score_xml;
        if (score_xml.LoadFile(XMLfilename.c_str()) != XML_SUCCESS) return false; // Read existing file

        XMLNode* pRoot = score_xml.FirstChild();
        if (pRoot != nullptr) {
			XMLElement* pElementRoot = pRoot->ToElement();
			// Read metric
			const std::string metric = pElementRoot->Attribute("Metric");
            switch(metricMap.at(metric)) {
                case alg::metrics::HTM: setMetric(alg::metrics::HTM); break;
                case alg::metrics::QTM: setMetric(alg::metrics::QTM); break;
                case alg::metrics::STM: setMetric(alg::metrics::STM); break;
                case alg::metrics::ETM: setMetric(alg::metrics::ETM); break;
                case alg::metrics::ATM: setMetric(alg::metrics::ATM); break;
                default: setMetric(alg::metrics::STM); break;
            }

            float result;

			// Read ratios

            if (from_string_with_point(pElementRoot->Attribute("Ks"), result)) setKs(result);
            if (from_string_with_point(pElementRoot->Attribute("Kl"), result)) setKl(result);
            if (from_string_with_point(pElementRoot->Attribute("Kt"), result)) setKt(result);

			// Spin penalty (%)
            if (from_string_with_point(pElementRoot->Attribute("SpinPenalty"), result)) setSpinPenalty(result);
			
			// Read movements scores
            XMLElement* pElementStep = pElementRoot->FirstChildElement("Step");
            while (pElementStep != nullptr) {
				const alg a(pElementStep->GetText());
                if (from_string_with_point(pElementStep->Attribute("Score"), result)) setScore(a.first(), result);
				pElementStep = pElementStep->NextSiblingElement("Step");
			}
			// Read triggers
			clearTriggers();
			XMLElement* pElementTrigger = pElementRoot->FirstChildElement("Trigger");
            while (pElementTrigger != nullptr) {
				const alg Trigger(pElementTrigger->GetText());
                if (from_string_with_point(pElementTrigger->Attribute("Bonus"), result)) addTrigger(Trigger, result);
				pElementTrigger = pElementTrigger->NextSiblingElement("Trigger");
			}
		}
		return true;
	}

    // Save scoring parameters to an XML file
    bool evaluation::saveXML(const std::string& XMLfilename) {

        std::locale::global(std::locale("en_US.UTF-8"));

        XMLDocument score_xml;

        XMLNode* pScore = score_xml.NewElement("ScoreParam"); // Collection root node
        XMLElement* pElementRoot = pScore->ToElement();
        pElementRoot->SetAttribute("Metric", alg::getMetricText(metric));
        pElementRoot->SetAttribute("Kl", to_string_with_point(getKl()).c_str());
        pElementRoot->SetAttribute("Ks", to_string_with_point(getKs()).c_str());
        pElementRoot->SetAttribute("Kt", to_string_with_point(getKt()).c_str());
        pElementRoot->SetAttribute("SpinPenalty", to_string_with_point(getSpinPenalty()).c_str());
        score_xml.InsertFirstChild(pScore);

        XMLElement *pMov, *pTrigger;

        for (const auto s : alg::movsAll) {
            pMov = score_xml.NewElement("Step");
            pMov->SetText(alg::getStepText(s));
            pMov->SetAttribute("Score", to_string_with_point(getScore(s)).c_str());
            pElementRoot->InsertEndChild(pMov);
        }

        for (size_t n = 0u; n < getTriggersNumber(); n++) {
            pTrigger = score_xml.NewElement("Trigger");
            pTrigger->SetText(getTrigger(n).toString().c_str());
            pTrigger->SetAttribute("Bonus", to_string_with_point(getBonus(n)).c_str());
            pElementRoot->InsertEndChild(pTrigger);
        }

        return score_xml.SaveFile(XMLfilename.c_str()) == XML_SUCCESS;
    }

    // Gets an algorithm evaluation (higher value, worst algorithm)
	float evaluation::getEvaluation(const alg& a) const { 
		float evalScore = 0.0f, evalFinal; 
		for (size_t n = 0u; n < a.size(); n++) {
            const alg::steps s = a.at(n);
            if (alg::isMultiClose(s)) return getEvaluation(a.getDeveloped());
            evalScore += getScore(s);
        }
		evalFinal = Ks * evalScore + Kl * static_cast<float>(a.metric(metric)); // Algorithm evaluation by movements and length

		float evalTrigger = 0.0f; // Triggers score
		if (Kt != 0.0f) {
			std::vector<size_t> pos;
			alg a2 = a;
			for (const auto& t : triggers) {
				if (a2.find(t.first)) {
					a2.find(pos, t.first);
					for (size_t i = 0u; i < pos.size(); i++)
						for (size_t n = 0u; n < t.first.size(); n++) a2[pos[i] + n] = alg::steps::NONE;
					evalTrigger += t.second * pos.size();
				}
			}
			evalFinal -= Kt * evalTrigger;
		}
		if (spinPenalty != 0.0f && !cube::sameUpFace(a)) evalFinal *= 1.0f + spinPenalty / 100.0f;

		return evalFinal;
	}

    // Gets the given algorithm with triggers surrounded by parentheses marks
	alg evaluation::getAlgTriggerMarks(const alg& a) const {
		alg b = a;
		for (const auto& t : triggers) {
			if (a.find(t.first)) {
				alg subst = t.first;
				subst.insertParentheses();
				b = b.replaceOutOfMarks(t.first, subst);
			}
		}
		return b;
	}
}
