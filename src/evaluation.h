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

    class evaluation {

        public:
            evaluation() {}
            evaluation(const std::string& filename) { loadXML(filename); }
            evaluation(const char* filename) : evaluation(std::string(filename)) {}
            bool loadXML(const std::string&); // Load scoring parameters from an XML file
            bool saveXML(const std::string&); // Save scoring parameters to an XML file
            void setMetric(const alg::metrics m) { metric = m; }
            alg::metrics getMetric() const { return metric; }
            void setKs(const float ks) { Ks = ks; }
            void setKl(const float kl) { Kl = kl; }
            void setKt(const float kt) { Kt = kt; }
            void setSpinPenalty(const float p) { spinPenalty = p > 0.0f ? p < 100.0f ? p : 100.0f : 0.0f; }
            float getKs() const { return Ks; }
            float getKl() const { return Kl; }
            float getKt() const { return Kt; }
            float getSpinPenalty() const { return spinPenalty; }
            void setScore(const alg::steps s, const float v) { if (alg::isMov(s)) scores[static_cast<int>(s)] = v; }
            float getScore(const alg::steps s) const { return alg::isMov(s) ? scores[static_cast<int>(s)] : 0.0f; }
            void clearTriggers() { triggers.clear(); }
            void addTrigger(const alg t, const float s) { triggers.push_back(std::pair<alg, float> {t, s}); }
	        float getEvaluation(const alg&) const; // Gets an algorithm evaluation (higher value, worst algorithm)
            size_t getTriggersNumber() const { return triggers.size(); }
            alg getTrigger(const size_t n) const { return n < getTriggersNumber() ? triggers[n].first : alg::emptyAlg; }
            float getBonus(const size_t n) const { return n < getTriggersNumber() ? triggers[n].second : 0.0f; }
            alg getAlgTriggerMarks(const alg&) const; // Gets the given algorithm with triggers surrounded by parentheses marks

            static std::string to_string_with_point(const float);
            static bool from_string_with_point(const std::string&, float &);
            static bool normalizeAlgorithm(alg&);

        private:
            alg::metrics metric = alg::metrics::STM; // Metric for algorithms length scores
            float Ks = 1.0f, Kl = 1.0f, Kt = 1.0f, spinPenalty = 0.0f;

            // Array with default scores for each movement 
            // (0 = No influence, 1 = very pleasant movement, ..., 9 = very annoying movement)
            std::array<float, 256u> scores { 
            //          CW		CCW		DOUB			CW		CCW		DOUB
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	1.0f, 	1.0f, 	3.0f, //   U
                0.0f,	2.0f, 	2.0f, 	4.0f, 	0.0f,	1.0f, 	1.0f, 	2.0f, // F R
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	5.0f, 	4.0f, 	7.0f, //   D
                0.0f,	5.0f,	4.0f,	7.0f,	0.0f,	5.0f,	5.0f,	6.0f, // B L
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	4.0f, 	4.0f, 	7.0f, //   u
                0.0f,	6.0f, 	6.0f, 	8.0f, 	0.0f,	3.0f, 	4.0f, 	5.0f, // f r
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	7.0f, 	7.0f, 	8.0f, //   d
                0.0f,	7.0f,	8.0f,	8.0f,	0.0f,	7.0f,	7.0f,	8.0f, // b l
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	9.0f,	9.0f,	9.0f, //   E
                0.0f,	7.0f, 	8.0f, 	9.0f, 	0.0f,	8.0f,	2.0f,	4.0f, // S M
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	0.0f,	0.0f,	0.0f, 
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	7.0f,	7.0f,	8.0f, //   y
                0.0f,	8.0f, 	8.0f, 	9.0f, 	0.0f,	5.0f,	6.0f,	7.0f, // z x
                0.0f,	0.0f, 	0.0f, 	0.0f, 	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f, // Marks
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,
                0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f,	0.0f
            };

            // Vector with default triggers and his scores
            std::vector<std::pair<alg, float>> triggers {
                std::pair<alg, float> { alg("R U R' U'"), 4.0f }, // Sexy move
                std::pair<alg, float> { alg("R' F R F'"), 3.0f }, // Sledge hammer
                std::pair<alg, float> { alg("R U R' U"), 3.0f },
                std::pair<alg, float> { alg("R' U R U'"), 2.0f },
                std::pair<alg, float> { alg("U' R' U R"), 2.0f },
                std::pair<alg, float> { alg("R' D' R D"), 1.0f }
            };


    };
}
