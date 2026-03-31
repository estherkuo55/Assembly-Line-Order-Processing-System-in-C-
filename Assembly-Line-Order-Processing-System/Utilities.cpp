#include <string>
#include "Utilities.h"

using namespace std;

namespace seneca {
    char Utilities::m_delimiter ='\0';

    // default
	Utilities::Utilities() {}

	size_t Utilities::getFieldWidth() const {
		return m_widthField;
	}
	
    void Utilities::setFieldWidth(size_t newWidth) {
		m_widthField = newWidth;
	}
	
	std::string Utilities::extractToken(const std::string& str, size_t& next_pos, bool& more) {
		std::string word;
		size_t deli_Pos = str.find_first_of(m_delimiter, next_pos);
		// check if next_pos is at the end of the string and 'more' flag is true
		if (next_pos == std::string::npos && more) {
			more = false;
			throw "Exception";
		}
        // check if the delimiter is found at next_pos and 'more' flag is true
		if (str.at(next_pos) == m_delimiter && more) {
			more = false;
			throw "Delimiter is found at next_pos";

		}
        // if no delimiter found, extract word from next_pos to the end of string
		if (deli_Pos == std::string::npos) {
			word = str.substr(next_pos);
			Trim_Space(word);
			next_pos = std::string::npos;
			more = false;
		}
        // extract the word between next_pos and deli_Pos
		else {	
            word = str.substr(next_pos, deli_Pos-next_pos);
			Trim_Space(word);
			next_pos = deli_Pos + 1;
			more = true;
			
		}

		if (m_widthField < word.length()) {
			m_widthField = word.length();
		}
		return word;
	}

	char Utilities::getDelimiter() {
		return m_delimiter;
	}

    void Utilities::setDelimiter(char newDelimiter) {
		m_delimiter = newDelimiter;
	}

	void Utilities::Trim_Space(std::string& word) {
		while (word.find(" ") == 0) {
			word.erase(0, 1);
		}
		word.erase(std::find_if(word.rbegin(), word.rend(), [](unsigned char ch) {
			return !std::isspace(ch);
		}).base(), word.end());
	}
}