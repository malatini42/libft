#include "tester.h"

static int	sign_of(int value)
{
	if (value < 0)
		return (-1);
	if (value > 0)
		return (1);
	return (0);
}

static void	test_bzero(void)
{
	unsigned char	buffer[32];
	int				i;
	int				j;
	int				ok;

	test_begin("ft_bzero");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(buffer, 0xA5, sizeof(buffer));
		ft_bzero(buffer, (size_t)i);
		j = 0;
		ok = 1;
		while (j < (int)sizeof(buffer))
		{
			if (buffer[j] != (j < i ? 0 : 0xA5))
				ok = 0;
			j++;
		}
		CHECK(ok);
		i++;
	}
	test_end();
}

static void	test_calloc(void)
{
	unsigned char	*memory;
	size_t			size;
	size_t			i;
	int				ok;

	test_begin("ft_calloc");
	size = 1;
	while (size <= SAMPLE_COUNT)
	{
		memory = (unsigned char *)ft_calloc(size, 3);
		ok = (memory != NULL);
		i = 0;
		while (ok && i < size * 3)
		{
			if (memory[i] != 0)
				ok = 0;
			i++;
		}
		free(memory);
		CHECK(ok);
		size++;
	}
	CHECK(ft_calloc((size_t)-1, 2) == NULL);
	test_end();
}

static void	test_memcpy(void)
{
	unsigned char	source[64];
	unsigned char	expected[64];
	unsigned char	actual[64];
	size_t			i;

	test_begin("ft_memcpy");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(source, (int)(i + 1), sizeof(source));
		memset(expected, 0xA5, sizeof(expected));
		memset(actual, 0xA5, sizeof(actual));
		memcpy(expected + 4, source, i);
		CHECK(ft_memcpy(actual + 4, source, i) == actual + 4
			&& memcmp(actual, expected, sizeof(actual)) == 0);
		i++;
	}
	test_end();
}

static void	test_memmove(void)
{
	unsigned char	expected[64];
	unsigned char	actual[64];
	size_t			i;
	size_t			src;
	size_t			dst;
	size_t			len;

	test_begin("ft_memmove");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(expected, 'a', sizeof(expected));
		memset(actual, 'a', sizeof(actual));
		src = i;
		dst = (i * 7) % 20;
		len = (i + 1) % 20;
		memmove(expected + dst, expected + src, len);
		CHECK(ft_memmove(actual + dst, actual + src, len) == actual + dst
			&& memcmp(actual, expected, sizeof(actual)) == 0);
		i++;
	}
	test_end();
}

static void	test_memset(void)
{
	unsigned char	expected[32];
	unsigned char	actual[32];
	size_t			i;

	test_begin("ft_memset");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(expected, 0xA5, sizeof(expected));
		memset(actual, 0xA5, sizeof(actual));
		memset(expected + 2, (int)(i * 13), i);
		CHECK(ft_memset(actual + 2, (int)(i * 13), i) == actual + 2
			&& memcmp(actual, expected, sizeof(actual)) == 0);
		i++;
	}
	test_end();
}

static void	test_memchr(void)
{
	unsigned char	bytes[32];
	unsigned char	needle;
	int				i;
	size_t			n;

	test_begin("ft_memchr");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		bytes[i] = (unsigned char)(i * 11);
		i++;
	}
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		needle = bytes[SAMPLE_COUNT - i - 1];
		n = (size_t)(i + 1);
		CHECK(ft_memchr(bytes, needle, n) == memchr(bytes, needle, n));
		i++;
	}
	test_end();
}

static void	test_memcmp(void)
{
	unsigned char	left[32];
	unsigned char	right[32];
	int				i;
	size_t			n;

	test_begin("ft_memcmp");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(left, 'a', sizeof(left));
		memset(right, 'a', sizeof(right));
		if (i > 0)
			right[i - 1] = (unsigned char)('a' + (i % 20));
		n = (size_t)i;
		CHECK(sign_of(ft_memcmp(left, right, n))
			== sign_of(memcmp(left, right, n)));
		i++;
	}
	test_end();
}

void	test_memory_functions(void)
{
	test_bzero();
	test_calloc();
	test_memcpy();
	test_memmove();
	test_memset();
	test_memchr();
	test_memcmp();
}
