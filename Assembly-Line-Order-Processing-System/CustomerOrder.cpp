#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include "CustomerOrder.h"
#include "Utilities.h"

using namespace std;

namespace seneca {
    size_t CustomerOrder::m_widthField{};

    // default constructor
    CustomerOrder::CustomerOrder() {
		m_name = "";
		m_product = "";
	}

    // constructor with parameter
	CustomerOrder::CustomerOrder(const std::string& str) {
		Utilities util; 
		size_t next_pos = 0;
		bool more = false;
		int i = 0;
		delete[] m_lstItem; // delete previous
		m_name = util.extractToken(str, next_pos, more); // extract name from string
		if (more) {
			m_product = util.extractToken(str, next_pos, more);
		}
		std::string remain = "";
		if (more) {
			remain = str.substr(next_pos); // extract remaining part of string
		}
        // count number of delimiters in remaining string
		size_t count_delim = std::count(remain.begin(), remain.end(), util.getDelimiter());
		count_delim += 1; 
		m_cntItem = count_delim;
		m_lstItem = new Item * [m_cntItem];

		next_pos = 0;
		while (more) {
			std::string item_name = util.extractToken(remain, next_pos, more);
			Item* item = new Item(item_name);
			m_lstItem[i] = item;
			i++;
	
		}
		if (util.getFieldWidth() > CustomerOrder::m_widthField) {
			CustomerOrder::m_widthField = util.getFieldWidth(); // update m_widthField
		}

	}

    // throw exception if called
	CustomerOrder::CustomerOrder(CustomerOrder& CO) {
		throw "Exception";
	}

    // move assignment operator
	CustomerOrder& CustomerOrder::operator=(CustomerOrder&& CO)noexcept {
		if (this != &CO) {
			for (size_t i = 0; i < m_cntItem; i++) {
				delete m_lstItem[i];
			}
			delete[] m_lstItem;
			m_lstItem = nullptr;

			m_name = CO.m_name;
			m_product = CO.m_product;
			m_cntItem = CO.m_cntItem;
			m_lstItem = CO.m_lstItem;
            
			CO.m_name = "";
			CO.m_product = "";
			CO.m_cntItem = 0;
			CO.m_lstItem = nullptr;
		}
		return *this;
	}
    
    // move constructor
    CustomerOrder::CustomerOrder(CustomerOrder&& CO)noexcept {
		if (this != &CO) {
			*this = std::move(CO); // call move assignment operator
		}
	}

    // destructor
	CustomerOrder::~CustomerOrder() {
		for (size_t i = 0; i < m_cntItem; i++) {
			delete m_lstItem[i];
		}
		delete[] m_lstItem;
		m_lstItem=nullptr;
	}

    // return: true-> order filled; false-> otherwise
	bool CustomerOrder::isOrderFilled() const {
		bool flag = true;
        // loop order list
		for (size_t i = 0; i < m_cntItem; i++) {
            // check if any item is not filled
			if (m_lstItem[i]->m_isFilled != true) {
				flag = false;
				break;
			}
		}
		return flag;
	}

    // true: 1. all items specified by itemName have been filled
    //       2. item doesn't exist in the order
	bool CustomerOrder::isItemFilled(const std::string& itemName) const {
		bool flag = true;
		for (size_t i = 0; i < m_cntItem; i++) {
            // check if specified item is not filled
			if (m_lstItem[i]->m_itemName == itemName && m_lstItem[i]->m_isFilled == false) {
				flag = false;
			}		
		}
		return flag;
	}

    // fill one item in the current order that the Station specified in the first parameter handles
	void CustomerOrder::fillItem(Station& station, std::ostream& os) {
		for (size_t i = 0; i < m_cntItem; i++) {
			Item* currentItem = m_lstItem[i]; 
            // check if station has the current item and it's not filled
			if (station.getItemName() == currentItem->m_itemName && !currentItem->m_isFilled) {
				if (station.getQuantity() > 0) {
					station.updateQuantity();
					currentItem->m_serialNumber = station.getNextSerialNumber(); // assign to currentItem's m_serialNumber
					currentItem->m_isFilled = true; // filled
					os << "    Filled " << m_name << ", " << m_product << " [" << currentItem->m_itemName << "]" << endl;
					break;
				}
				else {
					os << "    Unable to fill " << m_name << ", " << m_product << " [" << currentItem->m_itemName << "]" << endl;
				}
			}
		}
	}
    
    // display function
	void CustomerOrder::display(std::ostream& os) const {
		os << m_name << " - " << m_product  << std::endl;
		for (size_t i = 0; i < m_cntItem; i++) {
			os << std::right << "[" << std::setfill('0')<<std::setw(6) << m_lstItem[i]->m_serialNumber << "] "
			    << std::left << setfill(' ') << setw(CustomerOrder::m_widthField) << m_lstItem[i]->m_itemName << " - ";
			if (m_lstItem[i]->m_isFilled == true) {
				os << "FILLED" << std::endl;
			}
			else {
				os << "TO BE FILLED" << std::endl;

			}
		}
	}
}