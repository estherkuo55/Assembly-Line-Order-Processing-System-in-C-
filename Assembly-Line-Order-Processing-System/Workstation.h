#ifndef SENECA_WORKSTATION_H
#define SENECA_WORKSTATION_H

#include <string>
#include <deque>
#include "Station.h"
#include "CustomerOrder.h"

namespace seneca {
    extern std::deque<CustomerOrder> g_pending;
	extern std::deque<CustomerOrder> g_completed;
	extern std::deque<CustomerOrder> g_incomplete;

	class Workstation:public Station {
		std::deque<CustomerOrder> m_orders;
		Workstation* m_pNextStation{ nullptr }; // pointer to the next Workstation on the assembly line
		
	public:
		Workstation();
		Workstation(const std::string& str);
		Workstation(Workstation&) = delete;
		Workstation& operator=(Workstation&) = delete;
		Workstation(Workstation&&) = delete;
		Workstation& operator=(Workstation&&) = delete;

		void fill(std::ostream& os); 
		bool attemptToMoveOrder(); 
		void setNextStation(Workstation* = nullptr); 
		Workstation* getNextStation() const;
		void display(std::ostream& os) const;
		Workstation& operator+=(CustomerOrder&& newOrder);

	};
}
#endif