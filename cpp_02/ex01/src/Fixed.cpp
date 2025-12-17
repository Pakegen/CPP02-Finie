#include <cmath>
#include "../inc/Fixed.hpp"

Fixed::Fixed() : raw(0)
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const Fixed& other) : raw(other.raw) {
    std::cout << "Copy constructor called" << std::endl;
}

Fixed& Fixed::operator=(const Fixed& rhs) {
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &rhs) {
		this->raw = rhs.raw;
	}
	return *this;
}

Fixed::~Fixed()
{
	std::cout << "Destructor called" << std::endl;
}

Fixed::Fixed(const int value)
{
	std::cout << "Int constructor called" << std::endl;
	raw = value << fracBits;
}

Fixed::Fixed(const float value)
{
	std::cout << "Float constructor called" << std::endl;
	raw = static_cast<int>(roundf(value * (1 << fracBits)));
}

float Fixed::toFloat(void) const
{
	return static_cast<float>(raw) / static_cast<float>(1 << fracBits);
}

int Fixed::toInt(void) const
{
	return raw >> fracBits;
}

int Fixed::getRawBits(void) const
{
	return raw;
}

void Fixed::setRawBits(int const raw)
{
	this->raw = raw;
}

std::ostream& operator<<(std::ostream& os, const Fixed& f)
{
	os << f.toFloat();
	return os;
}
