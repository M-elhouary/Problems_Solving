#include "vect2.hpp"

vect2::vect2() : x(0), y(0)
{}

vect2::vect2(int x, int y) : x(x), y(y)
{}

vect2::vect2(const vect2& other) : x(other.x) , y(other.y)
{}

vect2& vect2::operator=(const vect2& other)
{
	if (this != &other)
	{
		x = other.x;
		y = other.y;
	}
	return *this;
}

vect2::~vect2()
{}

int& vect2::operator[](int i)
{
	return (i == 0) ? x : y;
}

int vect2::operator[](int i) const
{
	return (i == 0) ? x : y;
}

vect2& vect2::operator+=(const vect2& other)
{
	x += other.x;
	y += other.y;
	return *this;
}

vect2& vect2::operator-=(const vect2& other)
{
	x -= other.x;
	y -= other.y;
	return *this;
}

vect2& vect2::operator*=(int s)
{
	x *= s;
	y *= s;
	return *this;
}

vect2& vect2::operator++()
{
	++x;
	++y;
	return *this;
}

vect2 vect2::operator++(int)
{
	vect2 tmp(*this);
	++(*this);
	return tmp;
}

vect2& vect2::operator--()
{
	--x;
	--y;
	return *this;
}

vect2 vect2::operator--(int)
{
	vect2 tmp(*this);
	--(*this);
	return tmp;
}

vect2 vect2::operator+(const vect2& other) const
{
	return vect2(x + other.x, y + other.y);
}

vect2 vect2::operator-(const vect2& other) const
{
	return vect2(x - other.x, y - other.y);
}

vect2 vect2::operator-() const
{
	return vect2(-x, -y);
}

vect2 vect2::operator*(int s) const
{
	return vect2(x * s, y * s);
}

vect2 operator*(int s, const vect2& v)
{
	return vect2(v.x *s, v.y *s);
}

bool vect2::operator==(const vect2& other) const
{
	return x == other.x && y == other.y;
}

bool vect2::operator!=(const vect2& other) const
{
	return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const vect2& v)
{
	os << "{" << v[0] << ", " << v[1] << "}";
	return os;
}