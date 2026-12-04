#include "tester.h"

static void	test_isalpha(void)
{
	int	c;

	test_begin("ft_isalpha");
	c = 0;
	while (c <= UCHAR_MAX)
	{
		CHECK(!!ft_isalpha(c) == !!isalpha(c));
		c++;
	}
	test_end();
}

static void	test_isalnum(void)
{
	int	c;

	test_begin("ft_isalnum");
	c = 0;
	while (c <= UCHAR_MAX)
	{
		CHECK(!!ft_isalnum(c) == !!isalnum(c));
		c++;
	}
	test_end();
}

static void	test_isascii(void)
{
	int	c;

	test_begin("ft_isascii");
	c = -20;
	while (c <= 275)
	{
		CHECK(!!ft_isascii(c) == (c >= 0 && c <= 127));
		c++;
	}
	test_end();
}

static void	test_isdigit(void)
{
	int	c;

	test_begin("ft_isdigit");
	c = 0;
	while (c <= UCHAR_MAX)
	{
		CHECK(!!ft_isdigit(c) == !!isdigit(c));
		c++;
	}
	test_end();
}

static void	test_isprint(void)
{
	int	c;

	test_begin("ft_isprint");
	c = 0;
	while (c <= UCHAR_MAX)
	{
		CHECK(!!ft_isprint(c) == !!isprint(c));
		c++;
	}
	test_end();
}

static void	test_tolower(void)
{
	int	c;

	test_begin("ft_tolower");
	c = -1;
	while (c <= UCHAR_MAX)
	{
		CHECK(ft_tolower(c) == tolower(c));
		c++;
	}
	test_end();
}

static void	test_toupper(void)
{
	int	c;

	test_begin("ft_toupper");
	c = -1;
	while (c <= UCHAR_MAX)
	{
		CHECK(ft_toupper(c) == toupper(c));
		c++;
	}
	test_end();
}

void	test_char_functions(void)
{
	test_isalpha();
	test_isalnum();
	test_isascii();
	test_isdigit();
	test_isprint();
	test_tolower();
	test_toupper();
}
