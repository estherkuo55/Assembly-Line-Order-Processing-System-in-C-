#include <istream>
#include <cstring>
#include <string>
#include <iomanip>
#include <algorithm>
#include "Workstation.h"

using namespace std;

namespace seneca {
    std::deque<CustomerOrder> g_pending;
	std::deque<CustomerOrder> g_completed;
	std::deque<CustomerOrder> g_incomplete;

    // constructor
	Workstation::Workstation() {}
	Workstation::Workstation(const std::string& str) :Station(str) {}
	
    // fill the order at the front of queue
	void Workstation::fill(std::ostream& os) {
		if (!m_orders.empty()) {
            // get the front order and fill its items
			CustomerOrder* order = &(m_orders.front());
			order->fillItem(*this,os);
		}
	}

	// attempt to move the order at the front of the queue to the next station in the assembly line
	bool Workstation::attemptToMoveOrder() {
		if (m_orders.empty()) {
			return false;
		}
		else {
			CustomerOrder* order = &(m_orders.front()); // get front order
            // check if the item is filled or quantity < 1
			if (order->isItemFilled(this->getItemName()) || this->getQuantity() < 1) {
				if (m_pNextStation) {
					*m_pNextStation += std::move(*order); // move order to next station
				}
				else { // no next station in the assembly line
					if (order->isOrderFilled()) {
						g_completed.push_back(std::move(*order));
					}
					else {
						g_incomplete.push_back(std::move(*order));
					}
				}
				m_orders.pop_front(); // remove
				return true;
			}
		}
		return false;
	}
	
	void Workstation::setNextStation(Workstation* station) {
		m_pNextStation = station;
	}
	
	Workstation* Workstation::getNextStation() const {
		return m_pNextStation;
	}
	
	// format: ITEM_NAME --> NEXT_ITEM_NAME
	// if the current object is the last Workstation: ITEM_NAME --> End of Line
	void Workstation::display(std::ostream& os) const {
		if (m_pNextStation) {
			os << getItemName() << " --> " << m_pNextStation->getItemName() << std::endl;
		}
		else {
			os << getItemName() << " --> " << "End of Line" << std::endl;
		}
	}

    // move CustomerOrder referenced in parameter newOrder to the back of the queue
	Workstation& Workstation::operator+=(CustomerOrder&& newOrder) {
		m_orders.push_back(std::move(newOrder));
		return *this;
	}
}