#include "bigint.hpp"

bigint::bigint() 
{
	this->str = "0"; // add this to refer to the object
};

bigint::bigint(unsigned int n) 
{
	std::stringstream ss; // create a string stream
	ss << n; // feed the number into the stream
	this->str = ss.str(); // convert stream into string again.
}

bigint::bigint(const bigint& source) 
{
	*this = source;
}

bigint& bigint::operator=(const bigint& other)
{
	if (this != &other)
	{
		this->str = other.str;
	}
	return (*this);

}

bigint::~bigint() {}

std::string bigint::getStr() const
{
	return (this->str);
}

// output
std::ostream& operator<<(std::ostream& out, const bigint& n) // not a member function
{
	out << n.getStr(); // feed object content to outstream
	return (out); // return outstream
}

// helpers
std::string reverse(const std::string& str)
{
	std::string revStr;
	for (size_t i = str.length(); i > 0; i--) // start at the end
	{
		revStr.push_back(str[i - 1]); // check index-1
	}
	return (revStr);
}

std::string addition(const bigint& obj1, const bigint& obj2)
{
	std::string str1 = reverse(obj1. getStr()); // reverse strings to add char in order
	std::string str2 = reverse(obj2.getStr());
	std::string result;
	size_t len1 = str1.length(); 
	size_t len2 = str2.length();

	if (len1 > len2) // compare len1 with len2 (and inversely), pad the smallest one with 0
	{
		int diff = len1 - len2;
		while (diff > 0)
		{
			str2.push_back('0');
			diff--;
		}
	}
	else if (len2 > len1)
	{
		int diff = len2 - len1;
		while (diff > 0)
		{
			str1.push_back('0');
			diff--;
		}
	}

	int carry = 0;
	int digit1;
	int digit2;
	size_t len = str1.length();
	for (size_t i =0; i < len; i++)
	{
		digit1 = str1[i] - '0'; // transform each character into a digit
		digit2 = str2[i] - '0';
		int res = digit1 + digit2 + carry; // add each digit + carry
		if (res > 9) // if value > 9, carry gets division by 10 and you push_back the last digit
		{
			carry = res/10;
			result.push_back((res % 10) + '0');
		}
		else 
		{
			carry = 0; // set carry back to 0
			result.push_back(res + '0');
		}
	}
	if (carry != 0) // add remaining carry if needed
		result.push_back(carry + '0');
	return (reverse(result));
}

// addition
bigint bigint::operator+(const bigint& other) const
{
	bigint temp(other);
	temp.str.clear();
	std::string result = addition(*this, other);
	temp.str = result;
	return (temp);
}

bigint& bigint::operator+=(const bigint& other)
{
	(*this) = (*this) + other; // add other to the object
	return (*this);
}

//increments
bigint& bigint::operator++()  //++x
{
	(*this) = (*this) + bigint(1); // to be able to use the addition operator, add another bigint object of value 1
	return (*this);
}

bigint bigint::operator++(int)     //x++
{
	bigint temp = *this;
	(*this) = (*this) + bigint(1); // increment value in the copy
	return temp; // return the original
}

bigint bigint::operator<<(unsigned int n) const
{
	bigint temp = *this; // create a temp object with copy assignment operator= of *this
	temp.str.insert(temp.str.end(), n, '0'); // insert n number of 0 at the end
	std::cout << "temp after num shift: " << temp << std::endl;
	return (temp);
}

bigint bigint::operator>>(unsigned int n) const
{
	bigint temp = *this;
	size_t len = temp.str.length();
	if (n >= len)
	{
		temp.str = "0"; // if n >= len, str is 0
	}
	else
	{
		temp.str.erase(temp.str.length() - n, n);// erase the n first chars
	}// param: erase(starting pos, ie. length - n, count to erase, ie. n, )
	return (temp);
}

bigint& bigint::operator<<= (unsigned int n)
{
	(*this) = (*this) << n;
	return (*this);
}

bigint& bigint::operator>>= (unsigned int n) 
{
	(*this) = (*this) >> n;
	return (*this);
}

unsigned int stringToUINT(std::string str)
{
	std::stringstream ss(str); // create a string stream
	unsigned int res; // initiate an unsigned int res
	ss >> res; // feed stream to res
	return (res);
}

bigint bigint::operator<< (const bigint& other) const
{
	bigint temp;
	temp = (*this) << stringToUINT(other.str);
	return (temp);
}

bigint bigint::operator>>(const bigint& other) const
{
	bigint temp;
	temp = (*this) >> stringToUINT(other.str);
	return (temp);
}

bigint& bigint::operator<<=(const bigint& other)
{
	(*this) = (*this) << stringToUINT(other.str);
	return (*this);
}

bigint& bigint::operator>>=(const bigint& other)
{
	(*this) = (*this) >> stringToUINT(other.str);
	return (*this);
}

bool bigint::operator==(const bigint& other) const
{
	return ((this->str) == (other.str));
}

bool bigint::operator!=(const bigint& other) const
{
	return (!((*this) == (other)));
}

bool bigint::operator<(const bigint& other) const
{
	std::string str1 = this->str;
	std::string str2 = other.str;
	size_t len1 = str1.length();
	size_t len2 = str2.length();
	
	if (len1 != len2)
		return (len1 < len2); // check lengths, if one is smaller then str1 is smaller
	return (str1 < str2); // if len are the same, then ascii are compared
}

bool bigint::operator>(const bigint& other) const
{
	if (*this != other) // check if there are not equal
		return (!(*this < other));
	return false; // otherwise return false
}

bool bigint::operator<=(const bigint& other) const
{
	return ((*this < other) || (*this == other));
}

bool bigint::operator>=(const bigint& other) const
{
	return (*this > other) || (*this == other);
}