#ifndef SENECA_UTILITIES_H
#define SENECA_UTILITIES_H

#include <string>
#include <algorithm> 

namespace seneca {
    class Utilities {
		size_t m_widthField = 1; 
		static char m_delimiter;
		void Trim_Space(std::string& word); 

	public:
		Utilities();
		size_t getFieldWidth() const;
		void setFieldWidth(size_t newWidth);
		std::string extractToken(const std::string& str, size_t& next_pos, bool& more);
		static char getDelimiter(); 
        static void setDelimiter(char newDelimiter);

	};
}
#endif