#ifndef SENECA_LINEMANAGER_H
#define SENECA_LINEMANAGER_H

#include <string>
#include "Station.h"
#include "CustomerOrder.h"
#include "Workstation.h"

namespace seneca {
    class LineManager {
		std::vector<Workstation*> m_activeLine; // collection of workstations for the current assembly line
		size_t m_cntCustomerOrder = 0;
		Workstation* m_firstStation{ nullptr }; // point to the first active station on the current line
	public:
		LineManager();
		LineManager(const std::string& file, const std::vector<Workstation*>& stations);
		void reorderStations();
		bool run(std::ostream& os);
		void display(std::ostream& os) const;

	};
}
#endif