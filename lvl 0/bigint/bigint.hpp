#ifndef BIGINT_HPP
 #define BIGINT_HPP

#include <iostream>
#include <string>
#include <sstream>

class bigint 
{
	public:
		bigint();
		bigint(unsigned int n); // takes an unsigned int
		bigint(const bigint& source); // copy constructor is necessary
		bigint& operator=(const bigint& other);

		std::string getStr() const; // getter to get the number stored as a string
		
		// addition
		bigint operator+(const bigint& other) const;
		bigint& operator+=(const bigint& other); // return by ref, -> why?

		// increments
		bigint& operator++(); // ++x
		bigint operator++(int); //x++

		// shift with num
		bigint operator<<(unsigned int n) const;
		bigint operator>>(unsigned int n) const;
		bigint& operator<<=(unsigned int n);
		bigint& operator>>=(unsigned int n);

		// shift with object
		bigint operator<<(const bigint& other) const;
		bigint operator>>(const bigint& other) const;
		bigint& operator<<=(const bigint& other);
		bigint& operator>>=(const bigint& other);

		// comparisons: == != >= <= > <
		bool operator==(const bigint& other) const;
		bool operator!=(const bigint& other) const;
		/*bool operator<(const bigint& other) const;
		bool operator>(const bigint& other) const;
		bool operator<(const bigint& other) const;
		bool operator>(const bigint& other) const;
		*/
		~bigint();

	private:	
		std::string str; // str to store the number

};

std::ostream& operator<<(std::ostream& out, const bigint& obj);

#endif