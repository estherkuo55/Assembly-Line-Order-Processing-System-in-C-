#include <iostream>
#include <iomanip>
#include <string>
#include "Station.h"
#include "Utilities.h"

using namespace std;

namespace seneca {
    size_t Station::id_generator = 0;
	size_t Station::m_widthField = 0;

    // default constructor
	Station::Station() {
		m_itemName = "";
		m_description = "";
		m_nextSerialNumber = 0;
		m_stock = 0;
	}

	Station::Station(const std::string& str) {
		id = ++id_generator;
		Utilities util; 
		size_t next_pos = 0;
		bool flag = false;
		m_itemName = util.extractToken(str,next_pos,flag); // extract value
		if (flag) {
			m_nextSerialNumber = std::stoi(util.extractToken(str,next_pos,flag));
		}
		if (flag) {
			m_stock = std::stoi(util.extractToken(str, next_pos, flag));
		}
		if (util.getFieldWidth() > Station::m_widthField) {
			Station::m_widthField = util.getFieldWidth();
		}
		if (flag) {
			m_description = util.extractToken(str, next_pos, flag);

		}
	}

    const std::string& Station::getItemName() const {
		return m_itemName;
	}

	size_t Station::getNextSerialNumber() {
		return m_nextSerialNumber++;
	}

	size_t Station::getQuantity() const {
		return m_stock;
	}

    // if > 0: subtracts 1 from the available quantity
	void Station::updateQuantity() {
		if (m_stock > 0) { 
			m_stock -= 1;
		}
	}

    // if false, format: ID | NAME | SERIAL | 
    // if true, format: ID | NAME | SERIAL | QUANTITY | DESCRIPTION
	void Station::display(std::ostream& os, bool full) const {
		if (!full) {
			os << std::right << std::setfill('0') << std::setw(3) << id << " | " << std::setw(m_widthField)
                << std::left << std::setfill(' ') << m_itemName << " | " << std::right << std::setfill('0')
                << setw(6) << m_nextSerialNumber << " | "<< std::endl;
		}
		else {
			os << std::right << std::setfill('0') << std::setw(3) << id << " | " << std::setw(m_widthField)
                << std::left << std::setfill(' ') << m_itemName << " | " << std::right << std::setfill('0')
                << setw(6) << m_nextSerialNumber << " | " << std::setw(4) << std::setfill(' ') << m_stock << " | " << m_description << std::endl;
		}
	}
}