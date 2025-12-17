#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>
#include <string>

class	Fixed
{
private:
	int	num;
	static const int	frac = 8;
public:
	Fixed(void);
	Fixed(Fixed const &src);
	~Fixed(void);
	Fixed	&operator = (Fixed const &src);

	int		getRawBits(void) const;
	void	setRawBits(const int raw);
};

#endif
