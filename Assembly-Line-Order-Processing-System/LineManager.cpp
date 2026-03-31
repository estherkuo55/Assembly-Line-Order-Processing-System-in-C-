#include <string>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include "LineManager.h"
#include "Utilities.h"

using namespace std;

namespace seneca {
    // constructor
    LineManager::LineManager() {
		m_cntCustomerOrder = 0;
	}

    // constructor with parameter
	LineManager::LineManager(const std::string& filename, const std::vector<Workstation*>& stations) {
		std::fstream f(filename);
		if (f.is_open()) {
			std::string record, wStation, nextWStation;
			while (std::getline(f, record)) { // looping through each line of file
				Utilities util;
				util.setDelimiter('|');
				size_t next_pos = 0;
				bool more = true;
				wStation = util.extractToken(record, next_pos, more); // extract workstation
				// find workstation in stations vector
				std::vector<Workstation*>::const_iterator currentStation=std::find_if(stations.cbegin(), stations.cend(), [wStation](const Workstation* workstation) {
					if (workstation->getItemName() == wStation) { return true; }
					else { return false; } 
                });
				if (currentStation == stations.cend()) { // if not found
					throw "Exception";
                }
				m_activeLine.push_back(*currentStation); // adding to m_activeLine
				// extract next workstation if exist
				if (more) {
					nextWStation = util.extractToken(record, next_pos, more);
					std::vector<Workstation*>::const_iterator nextStation = std::find_if(stations.cbegin(), stations.cend(), [nextWStation](const Workstation* workstation) {
						if (workstation->getItemName() == nextWStation) { return true; }
						else { return false; } 
                    });
					if (nextStation == stations.cend()) {
						throw "Exception";
					}
					(*currentStation)->setNextStation(*nextStation); // setting next workstation
				}
                // find first station in m_activeLine
				std::for_each(m_activeLine.begin(), m_activeLine.end(), [this](Workstation* curStation) {
					std::vector<Workstation*>::iterator prevStation = std::find_if(m_activeLine.begin(), m_activeLine.end(), [curStation](Workstation* workstation) {
						return workstation->getNextStation() == curStation;
					});
					if (prevStation == m_activeLine.end()) {
						m_firstStation = curStation; // if no previous station found, setting first
					}
                });

				if (!m_firstStation) {
					throw "Exception";
				}
				m_cntCustomerOrder = g_pending.size(); // count of m_cntCustomerOrder
			}
			f.close();
		}
		else {
			throw std::invalid_argument("Invalid file name!");
		}
	}
	
	void LineManager::reorderStations() {
		std::vector<Workstation*> sorted;
		Workstation* current = m_firstStation;
		while (current) {
			sorted.push_back(current); // push current station into sorted
			current = current->getNextStation(); // move to next station
		}
		m_activeLine = std::move(sorted);
	}

	bool LineManager::run(std::ostream& os) {
		static size_t count = 1;
		os << "Line Manager Iteration: " << count++ << std::endl;
		if (!g_pending.empty()) {
			*m_firstStation += std::move(g_pending.front()); // processing pending order
			g_pending.pop_front(); // remove
		}
		for (auto it = m_activeLine.begin(); it != m_activeLine.end(); it++) {
			(*it)->fill(os); // fill station with order
		}
		for (auto it = m_activeLine.begin(); it != m_activeLine.end(); it++) {
			(*it)->attemptToMoveOrder();
		}
		return g_completed.size() + g_incomplete.size() == m_cntCustomerOrder; // check if all customer orders have been filled or cannot be filled
	}

	void LineManager::display(std::ostream& os) const{
		for (size_t i = 0; i < m_activeLine.size(); i++){
			m_activeLine[i]->display(os);
		}
	}
}