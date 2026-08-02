#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

class bigint
{
	private:
		std::vector<int> vec; // for storing the digits of the number in reverse order
		void truncatez(); // remove leading zeros from the vector representation of the number
	public:
		bigint();
		bigint(const std::string& s); // constructs a bigint from a string representation of a number	
		bigint(unsigned long long num);  // constructs a bigint from an unsigned long long integer
		bigint(const bigint& other);
		bigint& operator=(const bigint& other);
		~bigint();

		bigint operator+(const bigint& other) const;
		bigint& operator+=(const bigint& other);

		bigint& operator++();
		bigint operator++(int);

		bigint operator<<(int i) const;
		bigint operator>>(int i) const;
		bigint& operator<<=(int i);
		bigint& operator>>=(int i);

		bigint operator<<(const bigint& other) const;
		bigint operator>>(const bigint& other) const;
		bigint& operator<<=(const bigint& other);
		bigint& operator>>=(const bigint& other);

		bool operator<(const bigint& other) const;
		bool operator>(const bigint& other) const;

		bool operator<=(const bigint& other) const;
		bool operator>=(const bigint& other) const;

		bool operator==(const bigint& other) const;
		bool operator!=(const bigint& other) const;

		friend std::ostream& operator<<(std::ostream& os, const bigint& b);
};