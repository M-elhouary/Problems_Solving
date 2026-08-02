#include "bigint.hpp"

void bigint::truncatez()
{
	while (vec.size() > 1 && vec.back() == 0)
		vec.pop_back();
}



// canonical form
bigint::bigint()
{
	vec.push_back(0);
}

bigint::bigint(const std::string& s)
{
	vec.clear();
	size_t i = 0;
	while (i < s.size() && std::isspace(s[i]))
		++i;
	size_t start = i;
	while (i < s.size() && std::isdigit(s[i]))
		++i;
	if (i == start)
	{
		vec.push_back(0);
		return;
	}
	for (size_t j = i; j-- > start;)
		vec.push_back(s[j] - '0');
	truncatez();
}

bigint::bigint(unsigned long long num)
{
	if (num == 0)
		vec.push_back(0);
	while (num > 0)
	{
		vec.push_back(num % 10);
		num = num / 10;
	}
}

bigint::bigint(const bigint& other) : vec(other.vec)
{}

bigint& bigint::operator=(const bigint& other)
{
	if (*this != other)
		vec = other.vec;
	return *this;
}

bigint::~bigint()
{}


//1235
//


// Arithmetic operators + 

bigint bigint::operator+(const bigint& other) const
{
	bigint res;
	res.vec.clear();
	int c = 0;
	size_t max = std::max(vec.size(), other.vec.size());
	for (size_t i = 0; i < max || c; i++)
	{
		int sum = c;
		if (i < vec.size())
			sum += vec[i];
		if (i < other.vec.size())
			sum += other.vec[i];
		res.vec.push_back(sum % 10);	
		c = sum /10;
	}
	return res;
}

bigint& bigint::operator+=(const bigint& other)
{
	*this = *this + other;
	return *this;
}

bigint& bigint::operator++()
{
	*this += bigint(1);
	return *this;
}

bigint bigint::operator++(int)
{
	bigint tmp(*this);
	++(*this);
	return tmp;
}





// Bitwise shift operators << and >>


bigint bigint::operator<<(int i) const
{
	if (*this == bigint(0))
		return *this;
	bigint res(*this);
	res.vec.insert(res.vec.begin(), i, 0);
	return res;
}

bigint bigint::operator>>(int i) const
{
	bigint res(*this);
	if (i < 0 || static_cast<size_t>(i) >= vec.size())
	{
		res.vec.clear();
		res.vec.push_back(0);
	}
	else
		res.vec.erase(res.vec.begin(), res.vec.begin() + i);
	res.truncatez();
	return res;
}

bigint& bigint::operator<<=(int i)
{
	if (*this == bigint(0))
		return *this;
	vec.insert(vec.begin(), i, 0);
	return *this;
}

bigint& bigint::operator>>=(int i)
{
	if (i < 0 || static_cast<size_t>(i) >= vec.size())
	{
		vec.clear();
		vec.push_back(0);
	}
	else
		vec.erase(vec.begin(), vec.begin() + i);
	truncatez();
	return *this;
}
// 124 >> 421 
bigint bigint::operator<<(const bigint& other) const
{
	unsigned int num = 0;
	for (size_t i = 0; i < other.vec.size();i++)
		num += other.vec[i] * std::pow(10, i);
	return *this << num;
}

bigint bigint::operator>>(const bigint& other) const
{
	unsigned int num = 0;
	for (size_t i = 0; i < other.vec.size();i++)
		num += other.vec[i] * std::pow(10, i);
	return *this >> num;
}

bigint& bigint::operator<<=(const bigint& other)
{
	unsigned int num = 0;
	for (size_t i = 0; i < other.vec.size();i++)
		num += other.vec[i] * std::pow(10, i);
	return *this <<= num;
}

bigint& bigint::operator>>=(const bigint& other)
{
	unsigned int num = 0;
	for (size_t i = 0; i < other.vec.size();i++)
		num += other.vec[i] * std::pow(10, i);
	return *this >>= num;
}


// Comparison operators <, >, <=, >=, ==, !=

bool bigint::operator<(const bigint& other) const
{
	if (vec.size() != other.vec.size())
		return vec.size() < other.vec.size();
	for (size_t i = vec.size(); i-- > 0;)
	{
		if (vec[i] != other.vec[i])
			return vec[i] < other.vec[i];
	}
	return false;
}

bool bigint::operator>(const bigint& other) const
{
	return other < *this;
}

bool bigint::operator<=(const bigint& other) const
{
	return !(*this > other);
}

bool bigint::operator>=(const bigint& other) const
{
	return !(*this < other);
}

bool bigint::operator==(const bigint& other) const
{
	return vec == other.vec;
}

bool bigint::operator!=(const bigint& other) const
{
	return vec != other.vec;
}




// Stream output operator <<
std::ostream& operator<<(std::ostream& os, const bigint& b)
{
	for (size_t i = b.vec.size(); i-- > 0;)
		os << static_cast<char>('0' + b.vec[i]);
	return os;
}
