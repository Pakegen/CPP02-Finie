#include "Fixed.hpp"

const int Fixed::fract_bits = 8;

Fixed::Fixed() : fp_value(0)
{
}

Fixed::Fixed(const int input)
{
	this->fp_value = input << this->fract_bits;
}

Fixed::Fixed(const float input)
{
	this->fp_value = static_cast<int>(roundf(input * (1 << this->fract_bits)));
}

Fixed::Fixed(const Fixed &copy)
{
	*this = copy;
}

Fixed::~Fixed()
{
}

Fixed &Fixed::operator=(const Fixed &src)
{
	if (this != &src)
		this->fp_value = src.fp_value;
	return *this;
}

bool Fixed::operator>(const Fixed &fixed) const
{
	return (this->fp_value > fixed.fp_value);
}

bool Fixed::operator<(const Fixed &fixed) const
{
	return (this->fp_value < fixed.fp_value);
}

bool Fixed::operator>=(const Fixed &fixed) const
{
	return (this->fp_value >= fixed.fp_value);
}

bool Fixed::operator<=(const Fixed &fixed) const
{
	return (this->fp_value <= fixed.fp_value);
}

bool Fixed::operator==(const Fixed &fixed) const
{
	return (this->fp_value == fixed.fp_value);
}

bool Fixed::operator!=(const Fixed &fixed) const
{
	return (this->fp_value != fixed.fp_value);
}

Fixed Fixed::operator+(const Fixed &fixed) const
{
	Fixed result;
	result.fp_value = this->fp_value + fixed.fp_value;
	return result;
}

Fixed Fixed::operator-(const Fixed &fixed) const
{
	Fixed result;
	result.fp_value = this->fp_value - fixed.fp_value;
	return result;
}

Fixed Fixed::operator*(const Fixed &fixed) const
{
	float f = this->toFloat() * fixed.toFloat();
	return Fixed(f);
}

Fixed Fixed::operator/(const Fixed &fixed) const
{
	if (fixed.getRawBits() == 0)
	{
		std::cerr << "Error: division by zero" << std::endl;
		return Fixed(0);
	}
	float f = this->toFloat() / fixed.toFloat();
	return Fixed(f);
}

Fixed &Fixed::operator++()
{
	this->fp_value++;
	return (*this);
}

Fixed &Fixed::operator--()
{
	this->fp_value--;
	return (*this);
}

Fixed Fixed::operator++(int)
{
	Fixed tmp(*this);
	this->fp_value++;
	return (tmp);
}

Fixed Fixed::operator--(int)
{
	Fixed tmp(*this);
	this->fp_value--;
	return (tmp);
}

float Fixed::toFloat(void) const
{
	return static_cast<float>(this->fp_value)
		/ static_cast<float>(1 << this->fract_bits);
}

int Fixed::toInt(void) const
{
	return (this->fp_value >> this->fract_bits);
}

Fixed &Fixed::min(Fixed &first, Fixed &second)
{
	return (first <= second) ? first : second;
}

const Fixed &Fixed::min(Fixed const &first, Fixed const &second)
{
	return (first <= second) ? first : second;
}

Fixed &Fixed::max(Fixed &first, Fixed &second)
{
	return (first >= second) ? first : second;
}

const Fixed &Fixed::max(Fixed const &first, Fixed const &second)
{
	return (first >= second) ? first : second;
}

int Fixed::getRawBits(void) const
{
	return (this->fp_value);
}

void Fixed::setRawBits(int const raw)
{
	this->fp_value = raw;
}

std::ostream &operator<<(std::ostream &o, Fixed const &fixed)
{
	o << fixed.toFloat();
	return (o);
}
