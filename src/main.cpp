#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <chrono> 
#include <cstdlib>
#include <algorithm>

#include "method.h"
#include "cancelations.h"

using namespace cubeR;

enum class commands {
	NONE, TEST, CFOP, ROUX, PETRUS, ZZ, LEOR_A, LEOR_B, CEOR, MEHTA, NAUTILUS
};

enum class subcommands {
	NONE, OLL, PLL, ZBLL, OCLL, COLL, EPLL, _1LLL, CMLL,
	TDR, TDROCLL, TDRCOLL, _6CP, APDR, CDRLL, JTLE, // Mehta
	NCLL, NCOLL, TNCLL // Nautilus
};

enum class symmetries {
	NONE, SINGLE, DOUBLE
};

enum class orientations { 
	WGR, WBO, YGO, YBR, RGY, RBW, OGW, OBY,
	WRB, WOG, YRG, YOB, GRW, GOY, BRY, BOW,
	GWO, GYR, BWR, BYO, RWG, RYB, OWB, OYG,
	ALL,
	Wx, Yx, Gx, Bx, Rx, Ox,
	WY, GB, RO
};

static const std::string orientationStrings[] = {
	"WGR", "WBO", "YGO", "YBR", "RGY", "RBW", "OGW", "OBY",
	"WRB", "WOG", "YRG", "YOB", "GRW", "GOY", "BRY", "BOW",
	"GWO", "GYR", "BWR", "BYO", "RWG", "RYB", "OWB", "OYG",
	"All",
	"White layer up", "Yellow layer up", "Green layer up", "Blue layer up", "Red layer up", "Orange layer up",
	"White & Yellow layers up", "Green & Blue layers up", "Red & Orange layers up"
};

// Command line parameters
using parameters = struct _par {
	commands command = commands::NONE;
	subcommands subcommand = subcommands::NONE;
	orientations orientation = orientations::ALL;
	collection::policies policy = collection::policies::FIRST;
	int threads = 0; // Number of threads to use in the search (0 = all system cores, -1 = no threads)
	uint depth = 6u, length = 21u, inspections = 1u;
	bool debug = false, log = false, rouxL6E1L = false, noCP = false;
};

void processParameters(parameters&, int, char* []); // Process command line parameters
std::string getParametersSummary(const parameters&); // Gets current parameters information
void processOrientations(std::vector<cube::spins>&, const orientations, const symmetries);
method::methods getMethod(const commands, const subcommands, const bool = false, const bool = false);
symmetries getSymmetry(const method::methods);
std::string displaySolve(const method::methods, const alg&, const method::phases&);
void runCFOP(method &, const parameters&);
void runCF_1LLL(method &, const parameters&);
void runCF_EO_ZBLL(method &, const parameters&);
void runCF_EO_OCLL_PLL(method &, const parameters&);
void runCF_EO_COLL_EPLL(method &, const parameters&);
void runROUX_CMLL(method &, const parameters&);
void runROUX_COLL(method &, const parameters&);
void runPETRUS_ZBLL(method &, const parameters&);
void runPETRUS_OCLL_PLL(method &, const parameters&);
void runPETRUS_COLL_EPLL(method &, const parameters&);
void runZZ_ZBLL(method &, const parameters&);
void runZZ_OCLL_PLL(method &, const parameters&);
void runZZ_COLL_EPLL(method &, const parameters&);
void runLEOR_A_ZBLL(method &, const parameters&);
void runLEOR_A_OCLL_PLL(method &, const parameters&);
void runLEOR_A_COLL_EPLL(method &, const parameters&);
void runLEOR_B_ZBLL(method &, const parameters&);
void runLEOR_B_OCLL_PLL(method &, const parameters&);
void runLEOR_B_COLL_EPLL(method &, const parameters&);
void runCEOR_YruRU(method &, const parameters&);
void runMEHTA_TDR_ZBLL(method &, const parameters&);
void runMEHTA_TDR_OCLL_PLL(method &, const parameters&);
void runMEHTA_TDR_COLL_EPLL(method &, const parameters&);
void runMEHTA_6CO_6CP_L5EP(method &, const parameters&);
void runMEHTA_6CO_APDR_PLL(method &, const parameters&);
void runMEHTA_DCAL_CDRLL_L5EP(method &, const parameters&);
void runMEHTA_DCAL_JTLE_PLL(method &, const parameters&);
void runNAUTILUS_ZBLL(method &, const parameters&);
void runNAUTILUS_OCLL_PLL(method &, const parameters&);
void runNAUTILUS_COLL_EPLL(method &, const parameters&);
void runNAUTILUS_NCLL_L5E(method &, const parameters&);
void runNAUTILUS_NCOLL_L5E(method &, const parameters&);
void runNAUTILUS_TNCLL_L5E(method &, const parameters&);
void runTest(const parameters&);

// Main function with parameters
int main(int argc, char* argv[]) {
	
	parameters par;
	processParameters(par, argc, argv);
	std::cout << getParametersSummary(par);

	if (par.command == commands::NONE) {
		std::cout << "Nothing to do!" << std::endl;
		exit(EXIT_SUCCESS);
	}
	
	if (par.command == commands::TEST) {
		runTest(par);
		exit(EXIT_SUCCESS);
	}

	std::vector<alg> scrambles;

	std::ifstream infile("scrambles.txt");

	if (infile) {
		std::cout << "Scrambles file detected..." << std::flush;
		std::string line;
		while (std::getline(infile, line)) scrambles.push_back(alg(line));
		infile.close();
		std::cout << scrambles.size() << " scramble(s) read." << std::endl;
	}
	else {
		std::cout << "Generating random scramble..." << std::flush;
		scrambles.push_back(alg(par.length));
		std::cout << "Done!" << std::endl;
	}

	method met(getMethod(par.command, par.subcommand, par.rouxL6E1L, par.noCP)); // Select the method

	// Select the search spins
	std::vector<cube::spins> searchSpins;
	processOrientations(searchSpins, par.orientation, getSymmetry(met.getMethod()));
	
	size_t nScramble = 0u;
	for (const auto& scramble : scrambles) {
		std::cout << "\nScramble " << (++nScramble) << "/" << scrambles.size() << " [" << scramble.toString() << "]\n\n";

		met.reset();
		met.setScramble(scramble);
		met.setInspections(searchSpins, par.inspections);
		switch (met.getMethod()) {
			case method::methods::CFOP: runCFOP(met, par); break;
			case method::methods::CF_1LLL: runCF_1LLL(met, par); break;
			case method::methods::CF_EO_ZBLL: runCF_EO_ZBLL(met, par); break;
			case method::methods::CF_EO_OCLL_PLL: runCF_EO_OCLL_PLL(met, par); break;
			case method::methods::CF_EO_COLL_EPLL: runCF_EO_COLL_EPLL(met, par); break;
			
			case method::methods::ROUX_CMLL_L6E1L:
			case method::methods::ROUX_CMLL_L6E3L: runROUX_CMLL(met, par); break;
			case method::methods::ROUX_COLL_L6E1L:
			case method::methods::ROUX_COLL_L6E3L: runROUX_COLL(met, par); break;

			case method::methods::PETRUS_ZBLL: runPETRUS_ZBLL(met, par); break;
			case method::methods::PETRUS_OCLL_PLL: runPETRUS_OCLL_PLL(met, par); break;
			case method::methods::PETRUS_COLL_EPLL: runPETRUS_COLL_EPLL(met, par); break;

			case method::methods::ZZ_ZBLL: runZZ_ZBLL(met, par); break;
			case method::methods::ZZ_OCLL_PLL: runZZ_OCLL_PLL(met, par); break;
			case method::methods::ZZ_COLL_EPLL: runZZ_COLL_EPLL(met, par); break;
			
			case method::methods::LEOR_A_ZBLL: runLEOR_A_ZBLL(met, par); break;
			case method::methods::LEOR_A_OCLL_PLL: runLEOR_A_OCLL_PLL(met, par); break;
			case method::methods::LEOR_A_COLL_EPLL: runLEOR_A_COLL_EPLL(met, par); break;
			
			case method::methods::LEOR_B_ZBLL: runLEOR_B_ZBLL(met, par); break;
			case method::methods::LEOR_B_OCLL_PLL: runLEOR_B_OCLL_PLL(met, par); break;
			case method::methods::LEOR_B_COLL_EPLL: runLEOR_B_COLL_EPLL(met, par); break;
			
			case method::methods::CEOR_YRURU_CPLINE:
			case method::methods::CEOR_YRURU_NOCPLINE: runCEOR_YruRU(met, par); break;

			case method::methods::MEHTA_TDR_ZBLL: runMEHTA_TDR_ZBLL(met, par); break;
			case method::methods::MEHTA_TDR_OCLL_PLL: runMEHTA_TDR_OCLL_PLL(met, par); break;
			case method::methods::MEHTA_TDR_COLL_EPLL: runMEHTA_TDR_COLL_EPLL(met, par); break;
			case method::methods::MEHTA_6CO_6CP_L5EP: runMEHTA_6CO_6CP_L5EP(met, par); break;
			case method::methods::MEHTA_6CO_APDR_PLL: runMEHTA_6CO_APDR_PLL(met, par); break;
			case method::methods::MEHTA_DCAL_CDRLL_L5EP: runMEHTA_DCAL_CDRLL_L5EP(met, par); break;
			case method::methods::MEHTA_DCAL_JTLE_PLL: runMEHTA_DCAL_JTLE_PLL(met, par); break;

			case method::methods::NAUTILUS_ZBLL: runNAUTILUS_ZBLL(met, par); break;
			case method::methods::NAUTILUS_OCLL_PLL: runNAUTILUS_OCLL_PLL(met, par); break;
			case method::methods::NAUTILUS_COLL_EPLL: runNAUTILUS_COLL_EPLL(met, par); break;
			case method::methods::NAUTILUS_NCLL_L5E: runNAUTILUS_NCLL_L5E(met, par); break;
			case method::methods::NAUTILUS_NCOLL_L5E: runNAUTILUS_NCOLL_L5E(met, par); break;
			case method::methods::NAUTILUS_TNCLL_L5E: runNAUTILUS_TNCLL_L5E(met, par); break;

			default: break;
		}

		std::cout << "\n";

		method::phases solve;
		std::string outlines, line;
		alg a;
		uint aMetric, bestMetric = 0u;
		size_t bestSeq = 0u;;
		cube::spins bestSpin = cube::spins::WGR;

		for (const auto spin : cube::spinsAll) {
			size_t nSeq = 0u;
			do {
				solve = met.getSequence(spin, nSeq);
				if (solve.empty()) break;
				line.clear();
				a.clear();
				cube c(scramble);
				for (const auto& phase : solve) if (!phase.empty()) {
					line += "(" + phase.toString() + ") ";
					a.append(phase);
					c.apply(phase);
				}
				aMetric = a.metric(met.getMetric());
				if (c.isSolved() && (bestMetric == 0u || aMetric < bestMetric)) {
					bestMetric = aMetric;
					bestSpin = spin;
					bestSeq = nSeq;
				}
				if (c.isSolved() || par.debug) {
					outlines += "[" + std::string(cube::getSpinText(spin)) + " " + std::to_string(aMetric) + 
								" " + alg::getMetricText(met.getMetric()) + "] " + line;
					if (par.debug) outlines += c.isSolved() ? "[OK]" : "[Not OK]"; 
					outlines += "\n"; 
				}
				nSeq++;
			} while (true);
		}
		// Show best solve
		if (bestMetric) {
			const method::phases bestSolve = met.getSequence(bestSpin, bestSeq);
			outlines += "\nBest solve " + std::to_string(bestMetric) + " " + 
						alg::getMetricText(met.getMetric()) + " [" + cube::getSpinText(bestSpin) + "]\n";
			outlines += displaySolve(met.getMethod(), scramble, bestSolve);
			alg ac;
			for (const auto& phase : bestSolve) ac.append(phase);
			ac = cancellations::getCanc(ac);
			outlines += "\nCancellations (" + std::to_string(ac.metric(met.getMetric())) + "): " + ac.toString() + "\n";
		}
		std::cout << outlines << std::endl;
	}
	exit(EXIT_SUCCESS);
}

// Process command line parameters
void processParameters(parameters& param, int argc, char* argv[]) {
	for (int p = 1; p < argc; p++) { // Check first debug option
		std::string par = argv[p], parLC = argv[p];
		for (auto& c : parLC) { c = std::tolower(c); } // Parameters in lower case
		if (parLC.find("debug") != std::string::npos) {
			param.debug = true;
			std::cout << "Debug enabled (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		if (parLC.find("help") != std::string::npos) {
			std::cout << "Example: ./ssmaster2 -l20 -d6 -t0 -i2 -oY best CFOP" << std::endl;
			param.command = commands::NONE;
			return;
		}
	}
	
	for (int p = 1; p < argc; p++) { // Check all parameters
		std::string par = argv[p], parLC = par, subPar;
		for (auto& c : parLC) { c = std::tolower(c); } // Parameter in lower case

		// Check one word parameters
		if (parLC.find("debug") != std::string::npos) continue;

		if (parLC.find("log") != std::string::npos) {
			param.log = true;
			if (param.debug) std::cout << "Logging enabled (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("test") != std::string::npos) {
			param.command = commands::TEST;
			if (param.debug) std::cout << "Test selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("cfop") != std::string::npos) {
			param.command = commands::CFOP;
			if (param.debug) std::cout << "CFOP method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("roux") != std::string::npos) {
			param.command = commands::ROUX;
			if (param.debug) std::cout << "Roux method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("l6e1") != std::string::npos) {
			param.rouxL6E1L = true;
			if (param.debug) std::cout << "Roux last six edges in one look (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("l6e3") != std::string::npos) {
			param.rouxL6E1L = false;
			if (param.debug) std::cout << "Roux last six edges in three looks (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("petrus") != std::string::npos) {
			param.command = commands::PETRUS;
			if (param.debug) std::cout << "Petrus method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("zz") != std::string::npos) {
			param.command = commands::ZZ;
			if (param.debug) std::cout << "ZZ method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("leorb") != std::string::npos) {
			param.command = commands::LEOR_B;
			if (param.debug) std::cout << "LEOR B method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("leor") != std::string::npos) {
			param.command = commands::LEOR_A;
			if (param.debug) std::cout << "LEOR A method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("ceor") != std::string::npos || parLC.find("yruru") != std::string::npos) {
			param.command = commands::CEOR;
			if (param.debug) std::cout << "CEOR/YruRU method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("nocp") != std::string::npos) {
			param.noCP = true;
			if (param.debug) std::cout << "No YruRU CP in first line phase (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("mehta") != std::string::npos) {
			param.command = commands::MEHTA;
			if (param.debug) std::cout << "Mehta method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("tdro") != std::string::npos) {
			param.subcommand = subcommands::TDROCLL;
			if (param.debug) std::cout << "TDR+OCLL+PLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("tdrc") != std::string::npos) {
			param.subcommand = subcommands::TDRCOLL;
			if (param.debug) std::cout << "TDR+COLL+EPLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("tdr") != std::string::npos) {
			param.subcommand = subcommands::TDR;
			if (param.debug) std::cout << "TDR+ZBLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("6cp") != std::string::npos) {
			param.subcommand = subcommands::_6CP;
			if (param.debug) std::cout << "6CO+6CP+L5EP submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("apdr") != std::string::npos) {
			param.subcommand = subcommands::APDR;
			if (param.debug) std::cout << "6CO+APDR+PLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("cdrll") != std::string::npos) {
			param.subcommand = subcommands::CDRLL;
			if (param.debug) std::cout << "DCAL+CDRLL+L5EP submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("jtle") != std::string::npos) {
			param.subcommand = subcommands::JTLE;
			if (param.debug) std::cout << "DCAL+JTLE+PLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("naut") != std::string::npos) {
			param.command = commands::NAUTILUS;
			if (param.debug) std::cout << "Nautilus method selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("ncll") != std::string::npos) {
			param.subcommand = subcommands::NCLL;
			if (param.debug) std::cout << "NCLL+L5E submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("ncoll") != std::string::npos) {
			param.subcommand = subcommands::NCOLL;
			if (param.debug) std::cout << "NCOLL+L5E submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("tncll") != std::string::npos) {
			param.subcommand = subcommands::TNCLL;
			if (param.debug) std::cout << "TNCLL+L5E submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("ocll") != std::string::npos) {
			param.subcommand = subcommands::OCLL;
			if (param.debug) std::cout << "OCLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("coll") != std::string::npos) {
			param.subcommand = subcommands::COLL;
			if (param.debug) std::cout << "COLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("cmll") != std::string::npos) {
			param.subcommand = subcommands::CMLL;
			if (param.debug) std::cout << "CMLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("oll") != std::string::npos) {
			param.subcommand = subcommands::OLL;
			if (param.debug) std::cout << "OLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("epll") != std::string::npos) {
			param.subcommand = subcommands::EPLL;
			if (param.debug) std::cout << "EPLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("pll") != std::string::npos) {
			param.subcommand = subcommands::PLL;
			if (param.debug) std::cout << "PLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("zbll") != std::string::npos) {
			param.subcommand = subcommands::ZBLL;
			if (param.debug) std::cout << "ZBLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}
		
		if (parLC.find("1lll") != std::string::npos) {
			param.subcommand = subcommands::_1LLL;
			if (param.debug) std::cout << "1LLL submethod selected (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("first") != std::string::npos) {
			param.policy = collection::policies::FIRST;
			if (param.debug) std::cout << "Select first algorithm from collection (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("short") != std::string::npos) {
			param.policy = collection::policies::SHORT;
			if (param.debug) std::cout << "Select shortest algorithm from collection (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("best") != std::string::npos) {
			param.policy = collection::policies::BEST;
			if (param.debug) std::cout << "Select best algorithm from collection (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		if (parLC.find("random") != std::string::npos) {
			param.policy = collection::policies::RANDOM;
			if (param.debug) std::cout << "Select random algorithm from collection (parameter \'" << par << "\')" << std::endl;
			continue;
		}

		// Check slash parameters
		if (par.size() < 3u || (par.front() != '-' && par.front() != '/')) {
			if (param.debug) std::cout << "Unknown parameter \'" << par << "\'" << std::endl;
			continue;
		}
		switch (par[1]) {
		case 't': case 'T': // Number of threads
			subPar = par.substr(2);
			param.threads = std::stoi(subPar);
			if (param.debug) {
				if (param.threads < 0) std::cout << "No threads (parameter '" << par << "')" << std::endl;
				else if (param.threads == 0) std::cout << "All avaliable cores (parameter '" << par << "')" << std::endl;
				else std::cout << "Number of threads set to " << param.threads << " (parameter '" << par << "')" << std::endl;
			}
			break;
		case 'd': case 'D': // Search depth
			subPar = par.substr(2);
			param.depth = std::stoi(subPar);
			if (param.debug) {
				std::cout << "Search depth set to " << param.depth << " (parameter '" << par << "')" << std::endl;
			}
			break;
		case 'l': case 'L': // Scramble length
			subPar = par.substr(2);
			param.length = std::stoi(subPar);
			if (param.debug) {
				std::cout << "Scramble depth set to " << param.length << " (parameter '" << par << "')" << std::endl;
			}
			break;
		case 'i': case 'I': // Inspections per orientation
			subPar = par.substr(2);
			param.inspections = std::stoi(subPar);
			if (param.debug) {
				std::cout << "Number of inspections for each orientation: " << param.inspections << " (parameter '" << par << "')" << std::endl;
			}
			break;
		case 'o': case 'O': // Orientationss to search
			subPar = par.substr(2);
			if (subPar.length() < 1u && param.debug) std::cout << "Unknown orientation '" << par << "'" << std::endl;
			else if (subPar.length() < 2u) {
				switch (subPar[0]) {
					case 'W': param.orientation = orientations::Wx; break;
					case 'Y': param.orientation = orientations::Yx; break;
					case 'G': param.orientation = orientations::Gx; break;
					case 'B': param.orientation = orientations::Bx; break;
					case 'R': param.orientation = orientations::Rx; break;
					case 'O': param.orientation = orientations::Ox; break;
					default: if (param.debug) std::cout << "Unknown orientation '" << par << "'" << std::endl; break;
				}
				if (param.debug) std::cout << "Orientation search defined (parameter '" << par << "')" << std::endl;
			}
			else {
				switch (subPar[0]) {
				case 'W': case'w':
					switch (subPar[1]) {
						case 'G': case 'g': param.orientation = orientations::WGR; break;
						case 'B': case 'b': param.orientation = orientations::WBO; break;
						case 'R': case 'r': param.orientation = orientations::WRB; break;
						case 'O': case 'o': param.orientation = orientations::WOG; break;
						case 'Y': case 'y': param.orientation = orientations::WY; break;
						default: param.orientation = orientations::Wx; break;
					}
					break;

				case 'Y': case 'y':
					switch (subPar[1]) {
						case 'G': case 'g': param.orientation = orientations::YGO; break;
						case 'B': case 'b': param.orientation = orientations::YBR; break;
						case 'R': case 'r': param.orientation = orientations::YRG; break;
						case 'O': case 'o': param.orientation = orientations::YOB; break;
						default: param.orientation = orientations::Yx; break;
					}
					break;

				case 'G': case 'g':
					switch (subPar[1]) {
						case 'W': case 'w': param.orientation = orientations::GWO; break;
						case 'Y': case 'y': param.orientation = orientations::GYR; break;
						case 'R': case 'r': param.orientation = orientations::GRW; break;
						case 'O': case 'o': param.orientation = orientations::GOY; break;
						case 'B': case 'b': param.orientation = orientations::GB; break;
						default: param.orientation = orientations::Gx; break;
					}
					break;

				case 'B': case 'b':
					switch (subPar[1]) {
					case 'W': case 'w': param.orientation = orientations::BWR; break;
					case 'Y': case 'y': param.orientation = orientations::BYO; break;
					case 'R': case 'r': param.orientation = orientations::BRY; break;
					case 'O': case 'o': param.orientation = orientations::BOW; break;
					default: param.orientation = orientations::Bx; break;
					}
					break;

				case 'R': case 'r':
					switch (subPar[1]) {
						case 'W': case 'w': param.orientation = orientations::RWG; break;
						case 'Y': case 'y': param.orientation = orientations::RYB; break;
						case 'G': case 'g': param.orientation = orientations::RGY; break;
						case 'B': case 'b': param.orientation = orientations::RBW; break;
						case 'O': case 'o': param.orientation = orientations::RO; break;
						default: param.orientation = orientations::Rx; break;
					}
					break;

				case 'O': case 'o':
					switch (subPar[1]) {
					case 'W': case 'w': param.orientation = orientations::OWB; break;
					case 'Y': case 'y': param.orientation = orientations::OYG; break;
					case 'G': case 'g': param.orientation = orientations::OGW; break;
					case 'B': case 'b': param.orientation = orientations::OBY; break;
					default: param.orientation = orientations::Ox; break;
					}
					break;

				default: param.orientation = orientations::ALL; break;
				}
				if (param.debug) std::cout << "Orientation search defined (parameter '" << par << "')" << std::endl;
			}
			break;
		default:
			if (param.debug) std::cout << "Unknown parameter '" << par << "'" << std::endl;
			break;
		}
	}
}

// Gets information about current parameters
std::string getParametersSummary(const parameters& param) {
	std::ostringstream oss;
	oss << "Speed Solving Master 2 alpha - Selected parameters:\n";
	switch (getMethod(param.command, param.subcommand, param.rouxL6E1L, param.noCP)) {
		case method::methods::CFOP: oss << "\tCFOP method selected\n"; break;
		case method::methods::CF_1LLL: oss << "\tCross, F2L and 1LLL algorithm\n"; break;
		case method::methods::CF_EO_ZBLL : oss << "\tCross, F2L, edges orientation and ZBLL algorithm\n"; break;
		case method::methods::CF_EO_OCLL_PLL : oss << "\tCross, F2L, edges orientation and OCLL+PLL algorithms\n"; break;
		case method::methods::CF_EO_COLL_EPLL: oss << "\tCross, F2L, edges orientation and COLL+EPLL algorithms\n"; break;

		case method::methods::ROUX_CMLL_L6E1L: oss << "\tRoux method, CMLL and last six edges in one look\n"; break;
		case method::methods::ROUX_CMLL_L6E3L: oss << "\tRoux method, CMLL and last six edges in three looks\n"; break;
		case method::methods::ROUX_COLL_L6E1L: oss << "\tRoux method, COLL and last six edges in one look\n"; break;
		case method::methods::ROUX_COLL_L6E3L: oss << "\tRoux method, COLL and last six edges in three looks\n"; break;

		case method::methods::PETRUS_ZBLL: oss << "\tPetrus method, ZBLL\n"; break;
		case method::methods::PETRUS_OCLL_PLL: oss << "\tPetrus method, OCLL+PLL\n"; break;
		case method::methods::PETRUS_COLL_EPLL: oss << "\tPetrus method, COLL+EPLL\n"; break;

		case method::methods::ZZ_ZBLL: oss << "\tZZ method, ZBLL\n"; break;
		case method::methods::ZZ_OCLL_PLL: oss << "\tZZ method, OCLL+PLL\n"; break;
		case method::methods::ZZ_COLL_EPLL: oss << "\tZZ method, COLL+EPLL\n"; break;
		
		case method::methods::LEOR_A_ZBLL: oss << "\tLEOR A method, ZBLL\n"; break;
		case method::methods::LEOR_A_OCLL_PLL: oss << "\tLEOR A method, OCLL+PLL\n"; break;
		case method::methods::LEOR_A_COLL_EPLL: oss << "\tLEOR A method, COLL+EPLL\n"; break;
		
		case method::methods::LEOR_B_ZBLL: oss << "\tLEOR B method, ZBLL\n"; break;
		case method::methods::LEOR_B_OCLL_PLL: oss << "\tLEOR B method, OCLL+PLL\n"; break;
		case method::methods::LEOR_B_COLL_EPLL: oss << "\tLEOR B method, COLL+EPLL\n"; break;
		
		case method::methods::CEOR_YRURU_CPLINE: oss << "\tCEOR YruRU method\n"; break;
		case method::methods::CEOR_YRURU_NOCPLINE: oss << "\tCEOR YruRU method, no CP in first line phase\n"; break;

		case method::methods::MEHTA_TDR_ZBLL: oss << "\tMehta TDR+ZBLL method\n"; break;
		case method::methods::MEHTA_TDR_OCLL_PLL: oss << "\tMehta TDR+OCLL+PLL method\n"; break;
		case method::methods::MEHTA_TDR_COLL_EPLL: oss << "\tMehta TDR+COLL+EPLL method\n"; break;
		case method::methods::MEHTA_6CO_6CP_L5EP: oss << "\tMehta 6CO+6CP+L5EP method\n"; break;
		case method::methods::MEHTA_6CO_APDR_PLL: oss << "\tMehta 6CO+APDR+PLL method\n"; break;
		case method::methods::MEHTA_DCAL_CDRLL_L5EP: oss << "\tMehta DCAL+CDRLL+L5EP method\n"; break;
		case method::methods::MEHTA_DCAL_JTLE_PLL: oss << "\tMehta DCAL+JTLE+PLL method\n"; break;

		case method::methods::NAUTILUS_ZBLL: oss << "\tNautilus ZBLL method\n"; break;
		case method::methods::NAUTILUS_OCLL_PLL: oss << "\tNautilus OCLL+PLL method\n"; break;
		case method::methods::NAUTILUS_COLL_EPLL: oss << "\tNautilus COLL+EPLL method\n"; break;
		case method::methods::NAUTILUS_NCLL_L5E: oss << "\tNautilus NCLL+L5E method\n"; break;
		case method::methods::NAUTILUS_NCOLL_L5E: oss << "\tNautilus NCOLL+L5E method\n"; break;
		case method::methods::NAUTILUS_TNCLL_L5E: oss << "\tNautilus TNCLL+L5E method\n"; break;

		default: oss << "\tNot valid method selected!!!\n"; break;
	}
	oss << "\tScramble length set to " << param.length << "\n";
	oss << "\tSearch depth set to " << param.depth << "\n";
	oss << "\tNumber of inspections for each orientation set to " << param.inspections << "\n";
	oss << "\tOrientations to search: " << orientationStrings[static_cast<uint>(param.orientation)] << "\n";
	oss << ((param.threads < 0) ? "\tNo multi-threading\n" : param.threads ? ("\tUsing " + std::to_string(param.threads) + " threads\n") : "\tUsing all system cores\n");
	switch (param.policy) {
		case collection::policies::FIRST: oss << "\tSelect first algorithm from collection\n"; break;
		case collection::policies::SHORT: oss << "\tSelect shortest algorithm from collection\n"; break;
		case collection::policies::BEST: oss << "\tSelect best algorithm from collection\n"; break;
		case collection::policies::RANDOM: oss << "\tSelect random algorithm from collection\n"; break;
		default: oss << "Error in policiy!!!\n"; break;
	}
	if (param.debug) {
		oss << "\tDebug " << (param.debug ? "enabled\n" : "disabled\n");
		oss << "\tLogging " << (param.log ? "enabled\n" : "disabled\n");
	}
	return oss.str();
}

// Get search spins from selected orientations, remove spins 
void processOrientations(std::vector<cube::spins>& searchSpins, const orientations orientation, const symmetries symmetry) {
	searchSpins.clear();
	switch (orientation) {
	case orientations::ALL:
		if (symmetry == symmetries::DOUBLE) {
			searchSpins.push_back(cube::spins::WGR);
			searchSpins.push_back(cube::spins::YGO);
			searchSpins.push_back(cube::spins::GWO);
			searchSpins.push_back(cube::spins::BWR);
			searchSpins.push_back(cube::spins::RWG);
			searchSpins.push_back(cube::spins::OWB);
			break;
		}
		if (symmetry == symmetries::SINGLE) {
			searchSpins.push_back(cube::spins::WGR); searchSpins.push_back(cube::spins::WRB);
			searchSpins.push_back(cube::spins::YGO); searchSpins.push_back(cube::spins::YRG);
			searchSpins.push_back(cube::spins::GWO); searchSpins.push_back(cube::spins::GRW);
			searchSpins.push_back(cube::spins::BWR); searchSpins.push_back(cube::spins::BRY);
			searchSpins.push_back(cube::spins::RWG); searchSpins.push_back(cube::spins::RGY);
			searchSpins.push_back(cube::spins::OWB); searchSpins.push_back(cube::spins::OGW);
			break;
		}
		for (uint s = 0u; s < 24u; s++) searchSpins.push_back(static_cast<cube::spins>(s)); 
		break;

	case orientations::Wx: 
		searchSpins.push_back(cube::spins::WGR);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::WRB);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::WBO); 
		searchSpins.push_back(cube::spins::WOG); break;
	case orientations::Yx: 
		searchSpins.push_back(cube::spins::YGO);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::YRG);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::YBR); 
		searchSpins.push_back(cube::spins::YOB); break;
	case orientations::Gx: 
		searchSpins.push_back(cube::spins::GWO);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::GRW);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::GYR); 
		searchSpins.push_back(cube::spins::GOY); break;
	case orientations::Bx: 
		searchSpins.push_back(cube::spins::BWR);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::BRY);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::BYO); 
		searchSpins.push_back(cube::spins::BOW); break;
	case orientations::Rx: 
		searchSpins.push_back(cube::spins::RWG);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::RGY);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::RYB); 
		searchSpins.push_back(cube::spins::RBW); break;
	case orientations::Ox: 
		searchSpins.push_back(cube::spins::OWB);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::OGW);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::OYG); 
		searchSpins.push_back(cube::spins::OBY); break;

	case orientations::WY: 
		searchSpins.push_back(cube::spins::WGR); searchSpins.push_back(cube::spins::YGO);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::WRB); searchSpins.push_back(cube::spins::YRG);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::WBO); searchSpins.push_back(cube::spins::WOG); 
		searchSpins.push_back(cube::spins::YBR); searchSpins.push_back(cube::spins::YOB); break;
	case orientations::GB: 
		searchSpins.push_back(cube::spins::GWO); searchSpins.push_back(cube::spins::BWR);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::GRW); searchSpins.push_back(cube::spins::BRY);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::GYR); searchSpins.push_back(cube::spins::GOY);
		searchSpins.push_back(cube::spins::BYO); searchSpins.push_back(cube::spins::BOW); break;
	case orientations::RO: 
		searchSpins.push_back(cube::spins::RWG); searchSpins.push_back(cube::spins::OWB);
		if (symmetry == symmetries::DOUBLE) break;
		searchSpins.push_back(cube::spins::RGY); searchSpins.push_back(cube::spins::OGW);
		if (symmetry == symmetries::SINGLE) break;
		searchSpins.push_back(cube::spins::RYB); searchSpins.push_back(cube::spins::RBW);
		searchSpins.push_back(cube::spins::OYG); searchSpins.push_back(cube::spins::OBY); break;

	default: searchSpins.push_back(static_cast<cube::spins>(orientation)); break;
	}
}

method::methods getMethod(const commands c, const subcommands s, const bool rouxL6E1L, const bool noCP) {
	switch (c) {
		case commands::CFOP:
			switch(s) {
				case subcommands::_1LLL: return method::methods::CF_1LLL;
				case subcommands::ZBLL: return method::methods::CF_EO_ZBLL;
				case subcommands::OCLL: return method::methods::CF_EO_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::CF_EO_COLL_EPLL;
				default: return method::methods::CFOP; 
			}
		case commands::ROUX:
			switch (s) {
				case subcommands::COLL: return rouxL6E1L ? method::methods::ROUX_COLL_L6E1L : method::methods::ROUX_COLL_L6E3L;
				case subcommands::CMLL: return rouxL6E1L ? method::methods::ROUX_CMLL_L6E1L : method::methods::ROUX_CMLL_L6E3L;
				default: return method::methods::ROUX_CMLL_L6E3L;
			}
		case commands::PETRUS:
			switch(s) {
				case subcommands::OCLL: case subcommands::PLL: return method::methods::PETRUS_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::PETRUS_COLL_EPLL;
				default: return method::methods::PETRUS_ZBLL; 
			}
		case commands::ZZ:
			switch(s) {
				case subcommands::OCLL: case subcommands::PLL: return method::methods::ZZ_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::ZZ_COLL_EPLL;
				default: return method::methods::ZZ_ZBLL; 
			}
		case commands::LEOR_A:
			switch(s) {
				case subcommands::OCLL: case subcommands::PLL: return method::methods::LEOR_A_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::LEOR_A_COLL_EPLL;
				default: return method::methods::LEOR_A_ZBLL; 
			}
		case commands::LEOR_B:
			switch(s) {
				case subcommands::OCLL: case subcommands::PLL: return method::methods::LEOR_B_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::LEOR_B_COLL_EPLL;
				default: return method::methods::LEOR_B_ZBLL; 
			}
		case commands::CEOR: return noCP ? method::methods::CEOR_YRURU_NOCPLINE : method::methods::CEOR_YRURU_CPLINE;
		case commands::MEHTA:
			switch(s) {
				case subcommands::TDROCLL: return method::methods::MEHTA_TDR_OCLL_PLL;
				case subcommands::TDRCOLL: return method::methods::MEHTA_TDR_COLL_EPLL;
				case subcommands::_6CP: return method::methods::MEHTA_6CO_6CP_L5EP;
				case subcommands::APDR: return method::methods::MEHTA_6CO_APDR_PLL;
				case subcommands::CDRLL: return method::methods::MEHTA_DCAL_CDRLL_L5EP;
				case subcommands::JTLE: return method::methods::MEHTA_DCAL_JTLE_PLL;
				default: return method::methods::MEHTA_TDR_ZBLL;
			}
		case commands::NAUTILUS:
			switch(s) {
				case subcommands::OCLL: case subcommands::PLL: return method::methods::NAUTILUS_OCLL_PLL;
				case subcommands::COLL: case subcommands::EPLL: return method::methods::NAUTILUS_COLL_EPLL;
				case subcommands::NCLL: return method::methods::NAUTILUS_NCLL_L5E;
				case subcommands::NCOLL: return method::methods::NAUTILUS_NCOLL_L5E;
				case subcommands::TNCLL: return method::methods::NAUTILUS_TNCLL_L5E;
				default: return method::methods::NAUTILUS_ZBLL;
			}
		default: return method::methods::NONE;
	}
}

symmetries getSymmetry(const method::methods m) {
	switch (m) {
		case method::methods::CFOP:
		case method::methods::CF_1LLL:
		case method::methods::CF_EO_ZBLL:
		case method::methods::CF_EO_OCLL_PLL:
		case method::methods::CF_EO_COLL_EPLL: return symmetries::DOUBLE;
		 
		default: return symmetries::NONE;
	}
}

void runCFOP(method &m, const parameters& p) {
	std::cout << "Crosses..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::CROSS_D, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	const std::vector<cube::groups> pairs = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	const std::vector<cube::groups> cross = { cube::groups::CROSS_D }; // Mandatory groups

	std::cout << "F2L..." << std::flush;
	const double timeMultiple = m.phaseMultiple(pairs, cross, 0u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeMultiple << " s..." << std::flush;

	std::cout << "OLL..." << std::flush;
	const double timeOLL = m.phaseOLL(p.policy);
	std::cout << std::setprecision(3) << timeOLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runCF_1LLL(method &m, const parameters& p) {
	std::cout << "Crosses..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::CROSS_D, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	const std::vector<cube::groups> pairs = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	const std::vector<cube::groups> cross = { cube::groups::CROSS_D }; // Mandatory groups

	std::cout << "F2L..." << std::flush;
	const double timeMultiple = m.phaseMultiple(pairs, cross, 0u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeMultiple << " s..." << std::flush;

	std::cout << "1LLL..." << std::flush;
	const double time1LLL = m.phase1LLL(p.policy);
	std::cout << std::setprecision(3) << time1LLL << " s...Done!" << std::endl;
}

void runCF_EO_ZBLL(method &m, const parameters& p) {
	std::cout << "Crosses..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::CROSS_D, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	const std::vector<cube::groups> pairs = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	const std::vector<cube::groups> cross = { cube::groups::CROSS_D }; // Mandatory groups

	std::cout << "F2L..." << std::flush;
	const double timeMultiple = m.phaseMultiple(pairs, cross, 3u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeMultiple << " s..." << std::flush;

	std::cout << "EO..." << std::flush;
	const double timeEO = m.phaseEOLL(method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeEO << " s..." << std::flush;
	
	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runCF_EO_OCLL_PLL(method &m, const parameters& p) {
	std::cout << "Crosses..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::CROSS_D, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	const std::vector<cube::groups> pairs = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	const std::vector<cube::groups> cross = { cube::groups::CROSS_D }; // Mandatory groups

	std::cout << "F2L..." << std::flush;
	const double timeMultiple = m.phaseMultiple(pairs, cross, 3u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeMultiple << " s..." << std::flush;

	std::cout << "EO..." << std::flush;
	const double timeEO = m.phaseEOLL(method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeEO << " s..." << std::flush;
	
	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runCF_EO_COLL_EPLL(method &m, const parameters& p) {
	std::cout << "Crosses..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::CROSS_D, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	const std::vector<cube::groups> pairs = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	const std::vector<cube::groups> cross = { cube::groups::CROSS_D }; // Mandatory groups

	std::cout << "F2L..." << std::flush;
	const double timeMultiple = m.phaseMultiple(pairs, cross, 3u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeMultiple << " s..." << std::flush;

	std::cout << "EO..." << std::flush;
	const double timeEO = m.phaseEOLL(method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeEO << " s..." << std::flush;
	
	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runROUX_CMLL(method &m, const parameters& p) {
	std::cout << "First blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "Second blocks..." << std::flush;
	const double timeSB = m.phaseRouxSB(p.depth - 2u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;
	
	std::cout << "CMLL..." << std::flush;
	const double timeCMLL = m.phaseCMLL(p.policy);
	std::cout << std::setprecision(3) << timeCMLL << " s..." << std::flush;

	std::cout << "L6E..." << std::flush;
	const double timeL6E = m.phaseRouxL6E(method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeL6E << " s...Done!" << std::endl;
}

void runROUX_COLL(method &m, const parameters& p) {
	std::cout << "First blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
	
	std::cout << "Second blocks..." << std::flush;
	const double timeSB = m.phaseRouxSB(p.depth - 2u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;
	
	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "L6E..." << std::flush;
	const double timeL6E = m.phaseRouxL6E(method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeL6E << " s...Done!" << std::endl;
}

void runPETRUS_ZBLL(method &m, const parameters& p) {
	std::cout << "\nFirst blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "Expanding blocks..." << std::flush;
	const double timeEB = m.phasePetrusExpandedBlock(method::policies::SHORT);
	std::cout << "[" << timeEB << " s]...";

	std::cout << "EO+DR..." << std::flush;
	const double timeEO = m.phasePetrusEODR(method::policies::SHORT);
	std::cout << "[" << timeEO << " s]...";

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> pairsF2L = { cube::groups::PAIR_dFR, cube::groups::PAIR_dBR };
	const std::vector<cube::groups> groupsMandatory = { cube::groups::BLOCK223_dl, cube::groups::DR };
	const double timeF2L = m.phaseMultiple(pairsF2L, groupsMandatory, 0u, method::policies::SHORT, p.threads); // F2L pairs
	std::cout << "[" << timeF2L << " s]...";

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runPETRUS_OCLL_PLL(method &m, const parameters& p) {
	std::cout << "\nFirst blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "Expanding blocks..." << std::flush;
	const double timeEB = m.phasePetrusExpandedBlock(method::policies::SHORT);
	std::cout << "[" << timeEB << " s]...";

	std::cout << "EO+DR..." << std::flush;
	const double timeEO = m.phasePetrusEODR(method::policies::SHORT);
	std::cout << "[" << timeEO << " s]...";

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> pairsF2L = { cube::groups::PAIR_dFR, cube::groups::PAIR_dBR };
	const std::vector<cube::groups> groupsMandatory = { cube::groups::BLOCK223_dl, cube::groups::DR };
	const double timeF2L = m.phaseMultiple(pairsF2L, groupsMandatory, 0u, method::policies::SHORT, p.threads); // F2L pairs
	std::cout << "[" << timeF2L << " s]...";

	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runPETRUS_COLL_EPLL(method &m, const parameters& p) {
	std::cout << "\nFirst blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "Expanding blocks..." << std::flush;
	const double timeEB = m.phasePetrusExpandedBlock(method::policies::SHORT);
	std::cout << "[" << timeEB << " s]...";

	std::cout << "EO+DR..." << std::flush;
	const double timeEO = m.phasePetrusEODR(method::policies::SHORT);
	std::cout << "[" << timeEO << " s]...";

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> pairsF2L = { cube::groups::PAIR_dFR, cube::groups::PAIR_dBR };
	const std::vector<cube::groups> groupsMandatory = { cube::groups::BLOCK223_dl, cube::groups::DR };
	const double timeF2L = m.phaseMultiple(pairsF2L, groupsMandatory, 0u, method::policies::SHORT, p.threads); // F2L pairs
	std::cout << "[" << timeF2L << " s]...";

	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runZZ_ZBLL(method &m, const parameters& p) {
	std::cout << "\nZZ EOX..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::LINE_DM, cube::groups::EDGES, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> gNONE = { }; // Groups selection inside function
	const double timeF2L = m.phaseMultiple(gNONE, gNONE, 0u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runZZ_OCLL_PLL(method &m, const parameters& p) {
	std::cout << "\nZZ EOX..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::LINE_DM, cube::groups::EDGES, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> NONE = { }; // Groups selection inside function
	const double timeF2L = m.phaseMultiple(NONE, NONE, 4u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runZZ_COLL_EPLL(method &m, const parameters& p) {
	std::cout << "\nZZ EOX..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::LINE_DM, cube::groups::EDGES, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const std::vector<cube::groups> NONE = { }; // Groups selection inside function
	const double timeF2L = m.phaseMultiple(NONE, NONE, 4u, method::policies::SHORT, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runLEOR_A_ZBLL(method &m, const parameters& p) {
	std::cout << "LEOR-A first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "EO stripe..." << std::flush;
	const double timeEOStripe = m.phaseEOStripe(p.depth + 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEOStripe << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runLEOR_A_OCLL_PLL(method &m, const parameters& p) {
	std::cout << "LEOR-A first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "EO stripe..." << std::flush;
	const double timeEOStripe = m.phaseEOStripe(p.depth + 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEOStripe << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;
	
	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runLEOR_A_COLL_EPLL(method &m, const parameters& p) {
	std::cout << "LEOR-A first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "EO stripe..." << std::flush;
	const double timeEOStripe = m.phaseEOStripe(p.depth + 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEOStripe << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;
	
	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runLEOR_B_ZBLL(method &m, const parameters& p) {
	std::cout << "LEOR-B first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "FL Pair..." << std::flush;
	const double timeFLPair = m.phaseFLPair(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeFLPair << " s..." << std::flush;
	
	std::cout << "EO+DF..." << std::flush;
	const double timeEODF = m.phaseEOStripe(p.depth, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runLEOR_B_OCLL_PLL(method &m, const parameters& p) {
	std::cout << "LEOR-B first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "FL Pair..." << std::flush;
	const double timeFLPair = m.phaseFLPair(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeFLPair << " s..." << std::flush;
	
	std::cout << "EO+DF..." << std::flush;
	const double timeEODF = m.phaseEOStripe(p.depth, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;
	
	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runLEOR_B_COLL_EPLL(method &m, const parameters& p) {
	std::cout << "LEOR-B first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "FL Pair..." << std::flush;
	const double timeFLPair = m.phaseFLPair(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeFLPair << " s..." << std::flush;
	
	std::cout << "EO+DF..." << std::flush;
	const double timeEODF = m.phaseEOStripe(p.depth, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;
	
	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseLEORF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;
	
	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runCEOR_YruRU(method &m, const parameters& p) {
	if (p.noCP) std::cout << "Searching Lines + CP..." << std::flush;
	else std::cout << "\nSearching CP-Lines..." << std::flush;
	double timeCPLine = m.phaseInitial(cube::groups::LINE_DL, cube::groups::NONE, p.depth < 8u ? 6u : 7u, p.threads);
	if (p.noCP) timeCPLine += m.phaseYruRUCP(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeCPLine << " s..." << std::flush;
	
	std::cout << "pEO extension..." << std::flush;
	const double timepEO = m.phaseYruRUpEO(p.depth, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timepEO << " s..." << std::flush;

	std::cout << "EO+BF..." << std::flush;
	const double timeEOBF = m.phaseYruRUEOBF(p.depth, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeEOBF << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseYruRUF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "2GLL..." << std::flush;
	const double time2GLL = m.phase2GLL(p.policy);
	std::cout << std::setprecision(3) << time2GLL << " s...Done!" << std::endl;
}

void runMEHTA_TDR_ZBLL(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "EOLE..." << std::flush;
	const double timeEOLE = m.phaseMehtaEOLE(p.policy);
	std::cout << std::setprecision(3) << timeEOLE << " s..." << std::flush;

	std::cout << "TDR..." << std::flush;
	const double timeTDR = m.phaseMehtaTDR(p.policy);
	std::cout << std::setprecision(3) << timeTDR << " s..." << std::flush;

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runMEHTA_TDR_OCLL_PLL(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "EOLE..." << std::flush;
	const double timeEOLE = m.phaseMehtaEOLE(p.policy);
	std::cout << std::setprecision(3) << timeEOLE << " s..." << std::flush;

	std::cout << "TDR..." << std::flush;
	const double timeTDR = m.phaseMehtaTDR(p.policy);
	std::cout << std::setprecision(3) << timeTDR << " s..." << std::flush;

	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runMEHTA_TDR_COLL_EPLL(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "EOLE..." << std::flush;
	const double timeEOLE = m.phaseMehtaEOLE(p.policy);
	std::cout << std::setprecision(3) << timeEOLE << " s..." << std::flush;

	std::cout << "TDR..." << std::flush;
	const double timeTDR = m.phaseMehtaTDR(p.policy);
	std::cout << std::setprecision(3) << timeTDR << " s..." << std::flush;

	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runMEHTA_6CO_6CP_L5EP(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "6CO..." << std::flush;
	const double time6CO = m.phaseMehta6CO(p.policy);
	std::cout << std::setprecision(3) << time6CO << " s..." << std::flush;

	std::cout << "6CP..." << std::flush;
	const double time6CP = m.phaseMehta6CP(p.policy);
	std::cout << std::setprecision(3) << time6CP << " s..." << std::flush;

	std::cout << "L5EP..." << std::flush;
	const double timeL5EP = m.phaseMehtaL5EP(p.policy);
	std::cout << std::setprecision(3) << timeL5EP << " s...Done!" << std::endl;
}

void runMEHTA_6CO_APDR_PLL(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "6CO..." << std::flush;
	const double time6CO = m.phaseMehta6CO(p.policy);
	std::cout << std::setprecision(3) << time6CO << " s..." << std::flush;

	std::cout << "APDR..." << std::flush;
	const double timeAPDR = m.phaseMehtaAPDR(p.policy);
	std::cout << std::setprecision(3) << timeAPDR << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runMEHTA_DCAL_CDRLL_L5EP(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "DCAL..." << std::flush;
	const double timeDCAL = m.phaseMehtaDCAL(p.policy);
	std::cout << std::setprecision(3) << timeDCAL << " s..." << std::flush;

	std::cout << "CDRLL..." << std::flush;
	const double timeCDRLL = m.phaseMehtaDCAL(p.policy);
	std::cout << std::setprecision(3) << timeCDRLL << " s..." << std::flush;

	std::cout << "L5EP..." << std::flush;
	const double timeL5EP = m.phaseMehtaL5EP(p.policy);
	std::cout << std::setprecision(3) << timeL5EP << " s...Done!" << std::endl;
}

void runMEHTA_DCAL_JTLE_PLL(method& m, const parameters& p) {
	std::cout << "Mehta first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK222_dbl, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;
		
	std::cout << "3QB..." << std::flush;
	const double time3QB = m.phaseMehta3QB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << time3QB << " s..." << std::flush;

	std::cout << "DCAL..." << std::flush;
	const double timeDCAL = m.phaseMehtaDCAL(p.policy);
	std::cout << std::setprecision(3) << timeDCAL << " s..." << std::flush;

	std::cout << "JTLE..." << std::flush;
	const double timeJTLE = m.phaseMehtaJTLE(p.policy);
	std::cout << std::setprecision(3) << timeJTLE << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runNAUTILUS_ZBLL(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "EODF..." << std::flush;
	const double timeEODF = m.phaseNautilusEODF(p.policy);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseYruRUF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "ZBLL..." << std::flush;
	const double timeZBLL = m.phaseZBLL(p.policy);
	std::cout << std::setprecision(3) << timeZBLL << " s...Done!" << std::endl;
}

void runNAUTILUS_OCLL_PLL(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "EODF..." << std::flush;
	const double timeEODF = m.phaseNautilusEODF(p.policy);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseYruRUF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "OCLL..." << std::flush;
	const double timeOCLL = m.phaseOCLL(p.policy);
	std::cout << std::setprecision(3) << timeOCLL << " s..." << std::flush;

	std::cout << "PLL..." << std::flush;
	const double timePLL = m.phasePLL(p.policy);
	std::cout << std::setprecision(3) << timePLL << " s...Done!" << std::endl;
}

void runNAUTILUS_COLL_EPLL(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "EODF..." << std::flush;
	const double timeEODF = m.phaseNautilusEODF(p.policy);
	std::cout << std::setprecision(3) << timeEODF << " s..." << std::flush;

	std::cout << "F2L..." << std::flush;
	const double timeF2L = m.phaseYruRUF2L(method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeF2L << " s..." << std::flush;

	std::cout << "COLL..." << std::flush;
	const double timeCOLL = m.phaseCOLL(p.policy);
	std::cout << std::setprecision(3) << timeCOLL << " s..." << std::flush;

	std::cout << "EPLL..." << std::flush;
	const double timeEPLL = m.phaseEPLL(p.policy);
	std::cout << std::setprecision(3) << timeEPLL << " s...Done!" << std::endl;
}

void runNAUTILUS_NCLL_L5E(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "dFR pairs..." << std::flush;
	const double timedFR = m.phaseNautilusPairdFR(false, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timedFR << " s..." << std::flush;

	std::cout << "NCLL..." << std::flush;
	const double timeNCLL = m.phaseNautilusNCLL(p.policy);
	std::cout << std::setprecision(3) << timeNCLL << " s..." << std::flush;

	std::cout << "L5E..." << std::flush;
	const double timeL5E = m.phaseNautilusL5E(p.policy);
	std::cout << std::setprecision(3) << timeL5E << " s...Done!" << std::endl;
}

void runNAUTILUS_NCOLL_L5E(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "dFR pairs..." << std::flush;
	const double timedFR = m.phaseNautilusPairdFR(false, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timedFR << " s..." << std::flush;

	std::cout << "NCOLL..." << std::flush;
	const double timeNCOLL = m.phaseNautilusNCOLL(p.policy);
	std::cout << std::setprecision(3) << timeNCOLL << " s..." << std::flush;

	std::cout << "L5E..." << std::flush;
	const double timeL5E = m.phaseNautilusL5E(p.policy);
	std::cout << std::setprecision(3) << timeL5E << " s...Done!" << std::endl;
}

void runNAUTILUS_TNCLL_L5E(method& m, const parameters& p) {
	std::cout << "Nautilus first blocks..." << std::flush;
	const double timeInitial = m.phaseInitial(cube::groups::BLOCK123_dL, cube::groups::NONE, p.depth, p.threads);
	std::cout << std::setprecision(3) << timeInitial << " s..." << std::flush;

	std::cout << "second blocks..." << std::flush;
	const double timeSB = m.phaseNautilusSB(p.depth - 1u, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timeSB << " s..." << std::flush;

	std::cout << "dFR pairs..." << std::flush;
	const double timedFR = m.phaseNautilusPairdFR(true, method::policies::BEST, p.threads);
	std::cout << std::setprecision(3) << timedFR << " s..." << std::flush;

	std::cout << "TNCLL..." << std::flush;
	const double timeTNCLL = m.phaseNautilusTNCLL(p.policy);
	std::cout << std::setprecision(3) << timeTNCLL << " s..." << std::flush;

	std::cout << "L5E..." << std::flush;
	const double timeL5E = m.phaseNautilusL5E(p.policy);
	std::cout << std::setprecision(3) << timeL5E << " s...Done!" << std::endl;
}

void runTest(const parameters& par) {
	std::cout << "Test selected" << std::endl;
	alg a(par.depth);
	std::cout << a.toString() << "\n";
	a.insertParentheses(2, 6, 2);
	std::cout << a.toString() << "\n";
	std::cout << a.getDeveloped(true).toString() << "\n";
	std::cout << "Done!" << std::endl;
}

std::string displaySolve(const method::methods met, const alg& scramble, const method::phases& solve) {
	const static std::vector<cube::groups> pairsF2L = { cube::groups::PAIR_dFR, cube::groups::PAIR_dFL, 
											    		cube::groups::PAIR_dBR, cube::groups::PAIR_dBL };
	if (solve.empty()) return "// No phases!\n";
	if (scramble.empty()) return "// No scramble!\n";
	
	std::string text; // Solve text
	cube c(scramble);
	
	// Inspection common to all methods
	if (!solve[0].empty()) {
		text = "\t" + solve[0].toString() + " // Inspection\n";
		c.apply(solve[0]);
	}
	
	if (met == method::methods::CFOP || met == method::methods::CF_1LLL || met == method::methods::CF_EO_ZBLL ||
		met == method::methods::CF_EO_OCLL_PLL || met == method::methods::CF_EO_COLL_EPLL) {
		// Phases flags
		bool flagCross = false, flagXCross = false, flagXXCross = false, flagXXXCross = false,
			 flagF2L1 = false, flagF2L2 = false, flagF2L3 = false, flagF2L = false, flagF2LEO = false,
			 flagOLL = false, flagPLL = false, flagSOLVE_PLL = false, flag1LLL = false, flagSOLVE_1LLL = false, flagAUF = false,
			 flagOCLL = false, flagCOLL = false, flagEPLL = false, flagSOLVE_EPLL = false, flagZBLL = false, flagSOLVE_ZBLL = false;

		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::CFOP) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOLL ? " // PLL\n" : " // OLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOLL ? " // PLL\n" : " // OLL + PLL Skip\n";
					continue;
				}
				flagOLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOLL) {
					text += flagF2L ? " // OLL\n" : " // Last F2L pair + OLL Skip\n";
					continue;
				}
				flagF2L = c.isSolved(cube::groups::F2L_d);
				if (flagF2L) {
					text += " // Last F2L pair\n";
					continue;
				}
			}
			else if (met == method::methods::CF_1LLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_1LLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_1LLL) {
					text += flagF2L ? " // 1LLL\n" : " // Last F2L pair + 1LLL Skip\n";
					return text;
				}
				flag1LLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flag1LLL) {
					text += flagF2L ? " // 1LLL\n" : " // Last F2L pair + 1LLL Skip\n";
					continue;
				}
				flagF2L = c.isSolved(cube::groups::F2L_d);
				if (flagF2L) {
					text += " // Last F2L pair\n";
					continue;
				}
			}
			else if (met == method::methods::CF_EO_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagF2LEO ? " // ZBLL\n" : " // Last F2L pair + EO + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagF2LEO ? " // ZBLL\n" : " // Last F2L pair + EO + ZBLL Skip\n";
					continue;
				}
				flagF2LEO = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagF2LEO) {
					text += " // Last F2L pair + EO\n";
					continue;
				}
			}
			else if (met == method::methods::CF_EO_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagF2LEO ? " // OCLL\n" : " // Last F2L pair + EO + OCLL Skip\n";
					continue;
				}
				flagF2LEO = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagF2LEO) {
					text += " // Last F2L pair + EO\n";
					continue;
				}
			}
			else if (met == method::methods::CF_EO_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagF2LEO ? " // COLL\n" : " // Last F2L pair + EO + COLL Skip\n";
					continue;
				}
				flagF2LEO = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagF2LEO) {
					text += " // Last F2L pair + EO\n";
					continue;
				}
			}
			// Common phases to all CFOP variants
			flagF2L3 = (nPhase > 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 3u);
			if (flagF2L3) {
				text += " // Third F2L pair\n";
				continue;
			}
			flagF2L2 = (nPhase > 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 2u);
			if (flagF2L2) {
				text += " // Second F2L pair\n";
				continue;
			}
			flagF2L1 = (nPhase > 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 1u);
			if (flagF2L1) {
				text += " // First F2L pair\n";
				continue;
			}
			flagXXXCross = (nPhase == 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 3u);
			if (flagXXXCross) {
				text += " // XXXCross\n";
				continue;
			}
			flagXXCross = (nPhase == 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 2u);
			if (flagXXCross) {
				text += " // XXCross\n";
				continue;
			}
			flagXCross = (nPhase == 1u) && c.isSolved(cube::groups::CROSS_D) && (c.numSolved(pairsF2L) == 1u);
			if (flagXCross) {
				text += " // XCross\n";
				continue;
			}
			flagCross = (nPhase == 1u) && c.isSolved(cube::groups::CROSS_D);
			if (flagCross) {
				text += " // Cross\n";
				continue;
			}
			text += " // CFOP parse error!";
			return text;
		}
	}
	
	else if (met == method::methods::ROUX_CMLL_L6E3L || met == method::methods::ROUX_CMLL_L6E1L || 
			 met == method::methods::ROUX_COLL_L6E3L || met == method::methods::ROUX_COLL_L6E1L) {
		// Phases flags
		bool flagFB = false, flagSBFS = false, flagSB = false, flagCxLL = false,
			 flagL6E = false, flagL6E1 = false, flagL6E2 = false, flagL6E3 = false;
		
		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::ROUX_CMLL_L6E1L || met == method::methods::ROUX_COLL_L6E1L) {
				flagL6E = c.isSolved();
				if (flagL6E) {
					if (met == method::methods::ROUX_CMLL_L6E1L) {
						text += flagCxLL ? " // Last six edges\n" : " // CMLL + Last six edges";
					}
					else {
						text += flagCxLL ? " // Last six edges\n" : " // COLL + Last six edges";
					} 
					return text; 
				}
			}
			else {
				flagL6E3 = c.isSolved();
				if (flagL6E3) {
					text += flagL6E2 ? " // Last four edges permutation\n" : flagL6E1 ? " // Last six edges permutation\n" : " // Last six edges\n";
					return text; 
				}
				flagL6E2 = c.isSolved(cube::groups::LAYER_L) && c.isSolved(cube::groups::LAYER_R) && c.isOriented(cube::groups::LAYER_M);
				if (flagL6E2) {
					text += flagL6E1 ? " // UR/UL edges\n" : " // Last six edges orientation + UR/UL edges\n";
					continue;
				}
				flagL6E1 = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK123_dR) &&
						   c.isSolvedWithUMov(cube::groups::CORNERS_U) && c.isOriented(cube::groups::ROUX_L6E);
				if (flagL6E1) {
					if (met == method::methods::ROUX_CMLL_L6E3L)
						text += flagCxLL ? " // Last six edges orientation\n" : " // CMLL + Last six edges orientation\n";
					else
						text += flagCxLL ? " // Last six edges orientation\n" : " // COLL + Last six edges orientation\n";
					continue;
				}
			}
			flagCxLL = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK123_dR) && 
					   c.isSolvedWithUMov(cube::groups::CORNERS_U);
			if (flagCxLL) {
				if (met == method::methods::ROUX_CMLL_L6E1L || met == method::methods::ROUX_CMLL_L6E3L)
					text += flagSB ? " // CMLL\n" : " // Second block + CMLL\n";
				else
					text += flagSB ? " // COLL\n" : " // Second block + COLL\n";
				continue;
			}
			flagSB = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK123_dR);
			if (flagSB)	{
				text += flagSBFS ? " // Complete second block\n" : " // Second block\n";
				continue;
			}
			flagSBFS = c.isSolved(cube::groups::BLOCK123_dL) && 
					   (c.isSolved(cube::groups::BLOCK122_dfR) || c.isSolved(cube::groups::BLOCK122_dbR));
			if (flagSBFS) {
				text += " // Second block first square\n";
				continue;
			}
			flagFB = c.isSolved(cube::groups::BLOCK123_dL);
			if (flagFB) {
				text += " // First block\n";
				continue;
			}
			text += " // Error!";
			return text;
		}
	}
	
	else if (met == method::methods::PETRUS_ZBLL || met == method::methods::PETRUS_OCLL_PLL || 
			 met == method::methods::PETRUS_COLL_EPLL) {
		// Phases flags
		bool flagFB = false, flagEB = false, flagEODR = false, flagF2L1 = false, flagF2L = false, 
			 flagZBLL = false, flagSOLVE_ZBLL = false, flagOCLL = false, flagCOLL = false, 
			 flagPLL = false, flagSOLVE_PLL = false, flagEPLL = false, flagSOLVE_EPLL = false, flagAUF = false;
		
		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::PETRUS_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::PETRUS_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagF2L ? " // OCLL\n" : " // F2L + OCLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::PETRUS_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagF2L ? " // COLL\n" : " // F2L + COLL Skip\n";
					continue;
				}
			}
			// Common phases to all Petrus variants
			flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
			if (flagF2L) {
				text += flagF2L1 ? " // Last F2L pair\n" : " // F2L\n";
				continue;
			}
			flagF2L1 = c.isSolved(cube::groups::BLOCK223_dl) && (c.isSolved(cube::groups::BLOCK122_dfR) || 
					   c.isSolved(cube::groups::BLOCK122_dbR)) && c.isOriented(cube::groups::CROSS_U);
			if (flagF2L1) {
				text += flagEODR ? " // First F2L pair\n" : " // EO + DR edge + First F2L Pair\n";
				continue;
			}
			flagEODR = c.isSolved(cube::groups::BLOCK223_dl) && c.isSolved(cube::groups::DR) && c.isOriented(cube::groups::EDGES);
			if (flagEODR) {
				text += flagEB ? " // EO + DR edge\n" : " // Expanded block + EO + DR edge\n";
				continue;
			}
			flagEB = c.isSolved(cube::groups::BLOCK223_dl);
			if (flagEB) {
				text += flagFB ? " // Expanded block\n" : " // First block (expanded)\n";
				continue;
			}
			flagFB = c.isSolved(cube::groups::BLOCK222_dbl);
			if (flagFB) {
				text += " // First block\n";
				continue;
			}
			text += " // Error Petrus parse!";
			return text;
		}
	}
	
	else if (met == method::methods::ZZ_ZBLL || met == method::methods::ZZ_OCLL_PLL || met == method::methods::ZZ_COLL_EPLL) {
		// Phases flags
		bool flagEOLine = false, flagEOArrow = false, flagEOCross = false, flagXEOLine = false, flagXEOCross = false, flagEO223 = false,
		     flagF2L1 = false, flagF2L2 = false, flagF2L3 = false, flagF2L = false, flagZBLL = false, flagSOLVE_ZBLL = false, 
			 flagOCLL = false, flagCOLL = false, flagPLL = false, flagSOLVE_PLL = false, flagEPLL = false, flagSOLVE_EPLL = false, 
			 flagAUF = false;
			 
		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::ZZ_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // Last F2L pair + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // Last F2L pair + ZBLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::ZZ_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagF2L ? " // OCLL\n" : " // Last F2L pair + OCLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::ZZ_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagF2L ? " // COLL\n" : " // Last F2L pair + COLL Skip\n";
					continue;
				}
			}
			// Common phases to all ZZ variants
			flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
			if (flagF2L) {
				text += " // Last F2L pair\n";
				continue;
			}
			const bool P1 = c.isSolved(cube::groups::PAIR_dFR), 
					   P2 = c.isSolved(cube::groups::PAIR_dFL), 
					   P3 = c.isSolved(cube::groups::PAIR_dBR), 
					   P4 = c.isSolved(cube::groups::PAIR_dBL);
			flagF2L3 = (nPhase > 1u) && ((P1 && P2 && P3) || (P1 && P2 && P4) || (P1 && P3 && P4) || (P2 && P3 && P4)) && 
					   c.isOriented(cube::groups::CROSS_U);
			if (flagF2L3) {
				text += " // Third F2L pair\n";
				continue;
			}
			flagF2L2 = (nPhase > 1u) && ((P1 && P2) || (P1 && P3) || (P1 && P4) || (P2 && P3) || (P2 && P4) || (P3 && P4)) && 
					   c.isOriented(cube::groups::CROSS_U);
			if (flagF2L2) {
				text += " // Second F2L pair\n";
				continue;
			}
			flagF2L1 = (nPhase > 1u) && (P1 || P2 || P3 || P4) && c.isOriented(cube::groups::CROSS_U);
			if (flagF2L1) {
				text += " // First F2L pair\n";
				continue;
			}
			flagEO223 = (nPhase == 1u) && c.isSolved(cube::groups::BLOCK223_dl) && c.isOriented(cube::groups::EDGES);
			if (flagEO223) {
				text += " // Block 2x2x3 + EO\n";
				continue;
			}
			flagXEOCross = (nPhase == 1u) && c.isSolved(cube::groups::BLOCK222_dbl) && c.isSolved(cube::groups::CROSS_D) && 
						   c.isOriented(cube::groups::EDGES);
			if (flagXEOCross) {
				text += " // XEOCross\n";
				continue;
			}
			flagXEOLine = (nPhase == 1u) && c.isSolved(cube::groups::BLOCK222_dbl) && c.isSolved(cube::groups::LINE_DM) && 
						  c.isOriented(cube::groups::EDGES);
			if (flagXEOLine) {
				text += " // XEOLine\n";
				continue;
			}
			flagEOCross = (nPhase == 1u) && c.isSolved(cube::groups::CROSS_D) && c.isOriented(cube::groups::EDGES);
			if (flagEOCross) {
				text += " // EOCross\n";
				continue;
			}
			flagEOArrow = (nPhase == 1u) && c.isSolved(cube::groups::ARROW_Dl) && c.isOriented(cube::groups::EDGES);
			if (flagEOArrow) {
				text += " // EOArrow\n";
				continue;
			}
			flagEOLine = (nPhase == 1u) && c.isSolved(cube::groups::LINE_DM) && c.isOriented(cube::groups::EDGES);;
			if (flagEOLine) {
				text += " // EOLine\n";
				continue;
			}
			text += " // Error ZZ parse!";
			return text;
		}
	}
	else if (met == method::methods::LEOR_A_ZBLL || met == method::methods::LEOR_A_OCLL_PLL || met == method::methods::LEOR_A_COLL_EPLL ||
			 met == method::methods::LEOR_B_ZBLL || met == method::methods::LEOR_B_OCLL_PLL || met == method::methods::LEOR_B_COLL_EPLL) {
		// Phases flags
		bool flagFBA = false, flagEOStripe = false, flagFBB = false, flagFLPair = false, flagEODF = false, flagF2L = false, flagZBLL = false, flagSOLVE_ZBLL = false, 
		     flagOCLL = false, flagCOLL = false, flagPLL = false, flagSOLVE_PLL = false, flagEPLL = false, flagSOLVE_EPLL = false, flagAUF = false;

		const bool flagLEORA = met == method::methods::LEOR_A_ZBLL || met == method::methods::LEOR_A_OCLL_PLL || met == method::methods::LEOR_A_COLL_EPLL,
		           flagLEORB = met == method::methods::LEOR_B_ZBLL || met == method::methods::LEOR_B_OCLL_PLL || met == method::methods::LEOR_B_COLL_EPLL;

		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::LEOR_A_ZBLL || met == method::methods::LEOR_B_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::LEOR_A_OCLL_PLL || met == method::methods::LEOR_B_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagF2L ? " // OCLL\n" : " // F2L + OCLL Skip\n";
					continue;
				}
			}
			else if (met == method::methods::LEOR_A_COLL_EPLL || met == method::methods::LEOR_B_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagF2L ? " // COLL\n" : " // F2L + COLL Skip\n";
					continue;
				}
			}
			flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
			if (flagLEORA) {
				if (flagF2L) {
					text += flagEOStripe ? " // F2L\n" : " // EO Stripe + F2L\n";
					continue;
				}
				flagEOStripe = c.isSolved(cube::groups::BLOCK223_dl) && c.isOriented(cube::groups::EDGES);
				if (flagEOStripe) {
					text += flagFBA ? " // EO Stripe\n" : " // First block + EO Stripe\n";
					continue;
				}
				flagFBA = c.isSolved(cube::groups::BLOCK123_dL);
				if (flagFBA) {
					text += " // First block\n";
					continue;
				}
			}
			if (flagLEORB) {
				if (flagF2L) {
					text += flagEODF ? " // F2L\n" : " // EO + DF edge + F2L\n";
					continue;
				}
				flagEODF = c.isSolved(cube::groups::BLOCK223_dl) && c.isOriented(cube::groups::EDGES);
				if (flagEODF) {
					text += flagFLPair ? " // EO + DF edge\n" : " // FL pair + EO + DF edge\n";
					continue;
				}
				flagFLPair = c.isSolved(cube::groups::BLOCK222_dbl) && c.isSolved(cube::groups::PAIR_dFL);
				if (flagFLPair) {
					text += flagFBB ? " // FL pair\n" : " // First block + FL pair\n";
					continue;
				}
				flagFBB = c.isSolved(cube::groups::BLOCK222_dbl);
				if (flagFBB) {
					text += " // First block\n";
					continue;
				}
			}
			text += " // Error LEOR parse!";
			return text;
		}
	}
	else if (met == method::methods::CEOR_YRURU_CPLINE || met == method::methods::CEOR_YRURU_NOCPLINE) {
		// Phases flags
		bool flagLine = false, flagCPLine = false, flagpEO = false, flagEO = false, flagBF = false, flagF2L = false, 
		     flag2GLL = false, flagSOLVE_2GLL = false, flagAUF = false;

		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();

			flagAUF = c.isSolved() && phase.size() == 1u;
			if (flagAUF) {
				text += " // AUF\n"; 
				return text; 
			}
			flagSOLVE_2GLL = c.isSolved() && phase.size() > 1u;
			if (flagSOLVE_2GLL) {
				text += flagF2L ? " // 2GLL\n" : " // F2L + 2GLL Skip\n";
				return text;
			}
			flag2GLL = c.isSolvedWithUMov() && !c.isSolved();
			if (flag2GLL) {
				text += flagF2L ? " // 2GLL\n" : " // F2L + 2GLL Skip\n";
				continue;
			}
			flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::EDGES) && method::isYruRUCPBuilt(c);
			if (flagF2L) {
				text += flagBF ? " // F2L\n" : " // DB/DF edges + F2L\n";
				continue;
			}
			flagBF = c.isSolved(cube::groups::BLOCK223_dl) && c.isOriented(cube::groups::EDGES) && method::isYruRUCPBuilt(c);
			if (flagBF) {
				text += flagEO ? " // DB/DF edges\n" : " // EO + DB/DF edges\n";
				continue;
			}
			flagEO = c.isSolved(cube::groups::BLOCK123_dL) && c.isOriented(cube::groups::EDGES) && method::isYruRUCPBuilt(c);
			if (flagEO) {
				text += flagpEO ? " // EO\n" : " // pEO + EO\n";
				continue;
			}
			flagpEO = c.isSolved(cube::groups::BLOCK123_dL) && c.isOriented(cube::groups::DB) && method::isYruRUCPBuilt(c);
			if (flagpEO) {
				text += (flagCPLine || flagLine) ? " // pEO\n" : " // CP-Line + pEO\n";
				continue;
			}
			flagCPLine = method::isYruRUCPBuilt(c);
			if (flagCPLine) {
				text += " // CP-Line\n";
				continue;
			}
			flagLine = c.isSolved(cube::groups::LINE_DL);
			if (flagLine) {
				text += " // Line\n";
				continue;
			}
			text += " // Error YruRU parse!";
			return text;
		}
	}
	else if (met == method::methods::MEHTA_TDR_ZBLL || met == method::methods::MEHTA_TDR_OCLL_PLL || 
			 met == method::methods::MEHTA_TDR_COLL_EPLL || met == method::methods::MEHTA_6CO_6CP_L5EP || 
			 met == method::methods::MEHTA_6CO_APDR_PLL || met == method::methods::MEHTA_DCAL_CDRLL_L5EP ||
			 met == method::methods::MEHTA_DCAL_JTLE_PLL) {
		// Phases flags
		bool flagFB = false, flag3QB = false, flagEOLE = false, flagTDR = false, flag6CO = false, flag6CP = false, 
			 flagL5EP = false, flagAPDR = false, flagDCAL = false, flagCDRLL = false, flagJTLE = false, flagZBLL = false,
			 flagSOLVE_ZBLL = false, flagOCLL = false, flagCOLL = false, flagPLL = false, flagSOLVE_PLL = false, 
			 flagEPLL = false, flagSOLVE_EPLL = false, flagAUF = false;
		
		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::MEHTA_TDR_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagTDR ? " // ZBLL\n" : " // TDR + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagTDR ? " // ZBLL\n" : " // TDR + ZBLL Skip\n";
					continue;
				}
				flagTDR = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagTDR) {
					text += flagEOLE ? " // TDR\n" : " // EOLE + TDR Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_TDR_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagTDR ? " // OCLL\n" : " // TDR + OCLL Skip\n";
					continue;
				}
				flagTDR = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagTDR) {
					text += flagEOLE ? " // TDR\n" : " // EOLE + TDR Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_TDR_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagTDR ? " // COLL\n" : " // TDR + COLL Skip\n";
					continue;
				}
				flagTDR = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagTDR) {
					text += flagEOLE ? " // TDR\n" : " // EOLE + TDR Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_6CO_6CP_L5EP) {
				flagL5EP = c.isSolved();
				if (flagL5EP) {
					text += flag6CP ? " // L5EP\n" : " // 6CP + L5EP Skip\n";
					return text;
				}
				flag6CP = c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && 
						  c.isOriented(cube::groups::EDGES) && c.isSolved(cube::groups::CORNERS);
				if (flag6CP) {
					text += flag6CO ? " // 6CP\n" : " // 6CO + 6CP Skip\n";
					continue;
				}
				
				flag6CO = c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && 
						  c.isOriented(cube::groups::EDGES) && c.isOriented(cube::groups::CORNERS);
				if (flag6CO) {
					text += flagEOLE ? " // 6CO\n" : " // EOLE + 6CO Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_6CO_APDR_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagAPDR ? " // PLL\n" : " // APDR + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagAPDR ? " // PLL\n" : " // APDR + PLL Skip\n";
					continue;
				}
				flagAPDR = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagAPDR) {
					text += flag6CO ? " // APDR\n" : " // 6CO + APDR Skip\n";
					continue;
				}
				flag6CO = c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && 
						  c.isOriented(cube::groups::EDGES) && c.isOriented(cube::groups::CORNERS);
				if (flag6CO) {
					text += flagEOLE ? " // 6CO\n" : " // EOLE + 6CO Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_DCAL_CDRLL_L5EP) {
				flagL5EP = c.isSolved();
				if (flagL5EP) {
					text += flagCDRLL ? " // L5EP\n" : " // CDRLL + L5EP Skip\n";
					return text;
				}
				flagCDRLL = c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && 
							c.isOriented(cube::groups::EDGES) && c.isSolved(cube::groups::CORNERS);
				if (flagCDRLL) {
					text += flagDCAL ? " // CDRLL\n" : " // DCAL + CDRLL Skip\n";
					continue;
				}
				flagDCAL = c.isSolved(cube::groups::LAYER_E) && c.isOriented(cube::groups::EDGES) && 
						   c.isSolved(cube::groups::DFR) && c.isSolved(cube::groups::DBR);
				if (flagDCAL) {
					text += flagEOLE ? " // DCAL\n" : " // EOLE + DCAL Skip\n";
					continue;
				}
			}
			if (met == method::methods::MEHTA_DCAL_JTLE_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagJTLE ? " // PLL\n" : " // JTLE + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagJTLE ? " // PLL\n" : " // JTLE + PLL Skip\n";
					continue;
				}
				flagJTLE = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagJTLE) {
					text += flagDCAL ? " // JTLE\n" : " // DCAL + JTLE Skip\n";
					continue;
				}
				flagDCAL = c.isSolved(cube::groups::LAYER_E) && c.isOriented(cube::groups::EDGES) && 
						   c.isSolved(cube::groups::DFR) && c.isSolved(cube::groups::DBR);
				if (flagDCAL) {
					text += flagEOLE ? " // DCAL\n" : " // EOLE + DCAL Skip\n";
					continue;
				}
			}
			// Common phases to all Mehta variants
			flagEOLE = c.isSolved(cube::groups::BLOCK123_Dl) && c.isSolved(cube::groups::LAYER_E) && c.isOriented(cube::groups::EDGES);
			if (flagEOLE) {
				text += flag3QB ? " // EOLE\n" : " // 3QB + EOLE\n";
				continue;
			}
			flag3QB = c.isSolved(cube::groups::BLOCK123_Dl) && (c.isSolved(cube::groups::BELT_E_FR) || c.isSolved(cube::groups::BELT_E_FL) || 
			          c.isSolved(cube::groups::BELT_E_BR) || c.isSolved(cube::groups::BELT_E_BL));
			if (flag3QB) {
				text += flagFB ? " // 3QB\n" : " // First block + 3QB\n";
				continue;
			}
			flagFB = c.isSolved(cube::groups::BLOCK123_Dl);
			if (flagFB) {
				text += " // First block\n";
				continue;
			}
			text += " // Error Mehta parse!";
			return text;
		}
	}
	else if (met == method::methods::NAUTILUS_ZBLL || met == method::methods::NAUTILUS_OCLL_PLL || 
			 met == method::methods::NAUTILUS_COLL_EPLL || met == method::methods::NAUTILUS_NCLL_L5E || 
			 met == method::methods::NAUTILUS_NCOLL_L5E || met == method::methods::NAUTILUS_TNCLL_L5E) {
		// Phases flags
		bool flagFB = false, flagSB = false, flagEODF = false, flagF2L = false, flagdFR = false, flagNCLL = false, flagNCOLL = false,
		     flagTNCLL = false, flagL5E = false, flagZBLL = false, flagSOLVE_ZBLL = false, flagOCLL = false, flagCOLL = false,
			 flagPLL = false, flagSOLVE_PLL = false, flagEPLL = false, flagSOLVE_EPLL = false, flagAUF = false;
		
		for (size_t nPhase = 1u; nPhase < solve.size(); nPhase++) {
			const alg& phase = solve[nPhase];
			if (phase.empty()) continue;
			c.apply(phase);
			text += "\t" + phase.toString();
			
			if (met == method::methods::NAUTILUS_ZBLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_ZBLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_ZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					return text;
				}
				flagZBLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagZBLL) {
					text += flagF2L ? " // ZBLL\n" : " // F2L + ZBLL Skip\n";
					continue;
				}
				flagF2L = c.isSolvedWithUMov() && c.isOriented(cube::groups::CROSS_U);
				if (flagF2L) {
					text += flagEODF ? " // F2L\n" : " // EODF + F2L\n";
					continue;
				}
				flagEODF = flagSB && c.isSolved(cube::groups::DF) && c.isOriented(cube::groups::EDGES);
				if (flagEODF) {
					text += flagSB ? " // EODF\n" : " // Second block + EODF\n";
					continue;
				}
			}
			if (met == method::methods::NAUTILUS_OCLL_PLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_PLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_PLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					return text;
				}
				flagPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagPLL) {
					text += flagOCLL ? " // PLL\n" : " // OCLL + PLL Skip\n";
					continue;
				}
				flagOCLL = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::LAYER_U);
				if (flagOCLL) {
					text += flagF2L ? " // OCLL\n" : " // F2L + OCLL Skip\n";
					continue;
				}
				flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagF2L) {
					text += flagEODF ? " // F2L\n" : " // EODF + F2L\n";
					continue;
				}
				flagEODF = flagSB && c.isSolved(cube::groups::DF) && c.isOriented(cube::groups::EDGES);
				if (flagEODF) {
					text += flagSB ? " // EODF\n" : " // Second block + EODF\n";
					continue;
				}
			}
			if (met == method::methods::NAUTILUS_COLL_EPLL) {
				flagAUF = c.isSolved() && phase.size() == 1u;
				if (flagAUF) {
					text += " // AUF\n"; 
					return text; 
				}
				flagSOLVE_EPLL = c.isSolved() && phase.size() > 1u;
				if (flagSOLVE_EPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					return text;
				}
				flagEPLL = c.isSolvedWithUMov() && !c.isSolved();
				if (flagEPLL) {
					text += flagCOLL ? " // EPLL\n" : " // COLL + EPLL Skip\n";
					continue;
				}
				flagCOLL = c.isSolved(cube::groups::F2L_d) && c.isSolved(cube::groups::CORNERS_U) && c.isOriented(cube::groups::CROSS_U);
				if (flagCOLL) {
					text += flagF2L ? " // COLL\n" : " // F2L + COLL Skip\n";
					continue;
				}
				flagF2L = c.isSolved(cube::groups::F2L_d) && c.isOriented(cube::groups::CROSS_U);
				if (flagF2L) {
					text += flagEODF ? " // F2L\n" : " // EODF + F2L\n";
					continue;
				}
				flagEODF = flagSB && c.isSolved(cube::groups::DF) && c.isOriented(cube::groups::EDGES);
				if (flagEODF) {
					text += flagSB ? " // EODF\n" : " // Second block + EODF\n";
					continue;
				}
			}
			if (met == method::methods::NAUTILUS_NCLL_L5E) {
				flagL5E = c.isSolved();
				if (flagL5E) {
					text += flagNCLL ? " // L5E\n" : " // NCLL + L5E Skip\n";
					return text;
				}
				flagNCLL = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
						   c.isSolved(cube::groups::PAIR_dFR) && c.isSolvedWithUMov(cube::groups::CORNERS_U);
				if (flagNCLL) {
					text += flagdFR ? " // NCLL\n" : " // dFR + NCLL Skip\n";
					continue;
				}
				flagdFR = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
						  c.isSolved(cube::groups::PAIR_dFR);
				if (flagdFR) {
					text += flagSB ? " // dFR\n" : " // Second block + dFR Skip\n";
					continue;
				}
			}
			if (met == method::methods::NAUTILUS_NCOLL_L5E) {
				flagL5E = c.isSolved();
				if (flagL5E) {
					text += flagNCOLL ? " // L5E\n" : " // NCOLL + L5E Skip\n";
					return text;
				}
				flagNCOLL = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
							c.isSolved(cube::groups::PAIR_dFR) && c.isSolvedWithUMov(cube::groups::CORNERS_U);
				if (flagNCOLL) {
					text += flagdFR ? " // NCOLL\n" : " // dFR + NCOLL Skip\n";
					continue;
				}
				flagdFR = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
						  c.isSolved(cube::groups::PAIR_dFR);
				if (flagdFR) {
					text += flagSB ? " // dFR\n" : " // Second block + dFR Skip\n";
					continue;
				}				
			}
			if (met == method::methods::NAUTILUS_TNCLL_L5E) {
				flagL5E = c.isSolved();
				if (flagL5E) {
					text += flagTNCLL ? " // L5E\n" : " // TNCLL + L5E Skip\n";
					return text;
				}
				flagTNCLL = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
							c.isSolved(cube::groups::DFR) && c.isPlaced(cube::groups::FR) && c.isSolvedWithUMov(cube::groups::CORNERS_U);
				if (flagTNCLL) {
					text += flagdFR ? " // TNCLL\n" : " // dFR + TNCLL Skip\n";
					continue;
				}
				flagdFR = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr) && 
						  c.isSolved(cube::groups::DFR) && c.isPlaced(cube::groups::FR);
				if (flagdFR) {
					text += flagSB ? " // dFR\n" : " // Second block + dFR Skip\n";
					continue;
				}
			}
			// Common phases to all Nautilus variants
			flagSB = c.isSolved(cube::groups::BLOCK123_dL) && c.isSolved(cube::groups::BLOCK222_dbr);
			if (flagSB) {
				text += flagFB ? " // Second block\n" : " // First block + Second block\n";
				continue;
			}
			flagFB = c.isSolved(cube::groups::BLOCK123_dL);
			if (flagFB) {
				text += " // First block\n";
				continue;
			}
			text += " // Error Nautilus parse!";
			return text;
		}
	}
	return "Error: Invalid method to parse!\n";
}
