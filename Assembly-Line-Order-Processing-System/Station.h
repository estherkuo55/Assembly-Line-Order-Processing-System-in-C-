#ifndef SENECA_STATION_H
#define SENECA_STATION_H

#include <exception>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <stddef.h>
#include <algorithm>  
#include <vector>
#include <istream>
#include <utility>
#include <iostream>
#include <sstream>
#include <iomanip>

namespace seneca {
    class Station {
		size_t id; 
		std::string m_itemName{};
		std::string m_description{};
		unsigned m_nextSerialNumber{};
		unsigned m_stock{};
		static size_t m_widthField; // maximum number of characters required to print to the screen the item name for any object of type
		static size_t id_generator; // generate IDs for new instances of type

	public:
		Station();
		Station(const std::string& str);
		const std::string& getItemName() const;
		size_t getNextSerialNumber(); 
		size_t getQuantity() const; 
		void updateQuantity();
		void display(std::ostream& os, bool full) const;
	};
}
#endif