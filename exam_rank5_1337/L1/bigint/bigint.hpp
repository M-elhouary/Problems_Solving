#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

class bigint
{
	private:
		std::vector<int> vec;
		void truncatez();
	public:
		bigint();
		bigint(const std::string& s);
		bigint(unsigned long long num);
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