#include "tester.h"

static int	sign_of(int value)
{
	if (value < 0)
		return (-1);
	if (value > 0)
		return (1);
	return (0);
}

static char	*bounded_find(const char *haystack, const char *needle,
						size_t len)
{
	size_t	i;
	size_t	j;

	if (!needle[0])
		return ((char *)haystack);
	i = 0;
	while (haystack[i] && i < len)
	{
		j = 0;
		while (needle[j] && i + j < len && haystack[i + j] == needle[j])
			j++;
		if (!needle[j])
			return ((char *)haystack + i);
		i++;
	}
	return (NULL);
}

static size_t	reference_split(const char *s, char delimiter,
						char tokens[SAMPLE_COUNT][64])
{
	size_t	i;
	size_t	start;
	size_t	count;
	size_t	length;

	i = 0;
	count = 0;
	while (s[i])
	{
		while (s[i] && delimiter && s[i] == delimiter)
			i++;
		if (!s[i])
			break ;
		start = i;
		while (s[i] && (!delimiter || s[i] != delimiter))
			i++;
		length = i - start;
		if (length >= sizeof(tokens[count]))
			length = sizeof(tokens[count]) - 1;
		memcpy(tokens[count], s + start, length);
		tokens[count][length] = '\0';
		count++;
	}
	return (count);
}

static void	test_atoi(void)
{
	static const char *inputs[SAMPLE_COUNT] = {
		"0", "1", "-1", "+1", "42", "-42", "  17", "\t-17",
		"\n+23", "123abc", "abc123", "", " ", "--1", "++1", "-+1",
		"2147483647", "-2147483647", "00009", "\v12"
	};
	int	i;

	test_begin("ft_atoi");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		CHECK(ft_atoi(inputs[i]) == atoi(inputs[i]));
		i++;
	}
	test_end();
}

static void	test_itoa(void)
{
	static const int values[SAMPLE_COUNT] = {
		0, 1, -1, 9, -9, 10, -10, 42, -42, 123, -123, 1000, -1000,
		99999, -99999, 2147483647, (-2147483647 - 1), 7, -7, 2026
	};
	char	expected[32];
	char	*actual;
	int		i;

	test_begin("ft_itoa");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		snprintf(expected, sizeof(expected), "%d", values[i]);
		actual = ft_itoa(values[i]);
		CHECK(actual && strcmp(actual, expected) == 0);
		free(actual);
		i++;
	}
	test_end();
}

static void	test_strlen(void)
{
	int	i;

	test_begin("ft_strlen");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		CHECK(ft_strlen(g_samples[i]) == strlen(g_samples[i]));
		i++;
	}
	test_end();
}

static void	test_strchr(void)
{
	unsigned char	c;
	int				i;
	size_t			len;

	test_begin("ft_strchr");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		len = strlen(g_samples[i]);
		c = (unsigned char)(len ? g_samples[i][i % (int)len] : '\0');
		CHECK(ft_strchr(g_samples[i], c) == strchr(g_samples[i], c));
		CHECK(ft_strchr(g_samples[i], '\0') == strchr(g_samples[i], '\0'));
		CHECK(ft_strchr(g_samples[i], 127) == strchr(g_samples[i], 127));
		i++;
	}
	test_end();
}

static void	test_strrchr(void)
{
	unsigned char	c;
	int				i;
	size_t			len;

	test_begin("ft_strrchr");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		len = strlen(g_samples[i]);
		c = (unsigned char)(len ? g_samples[i][i % (int)len] : '\0');
		CHECK(ft_strrchr(g_samples[i], c) == strrchr(g_samples[i], c));
		CHECK(ft_strrchr(g_samples[i], '\0') == strrchr(g_samples[i], '\0'));
		CHECK(ft_strrchr(g_samples[i], 127) == strrchr(g_samples[i], 127));
		i++;
	}
	test_end();
}

static void	test_strncmp(void)
{
	int		i;
	size_t	n;

	test_begin("ft_strncmp");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		n = (size_t)(i * 3);
		CHECK(sign_of(ft_strncmp(g_samples[i], g_samples[SAMPLE_COUNT - i - 1], n))
			== sign_of(strncmp(g_samples[i], g_samples[SAMPLE_COUNT - i - 1], n)));
		i++;
	}
	test_end();
}

static void	test_strnstr(void)
{
	int		i;
	size_t	len;
	char	needle[2];

	test_begin("ft_strnstr");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		needle[0] = (g_samples[i][0] ? g_samples[i][0] : 'x');
		needle[1] = '\0';
		len = (size_t)i;
		CHECK(ft_strnstr(g_samples[i], needle, len)
			== bounded_find(g_samples[i], needle, len));
		CHECK(ft_strnstr(g_samples[i], "", len) == g_samples[i]);
		i++;
	}
	test_end();
}

static void	test_strlcpy(void)
{
	char		dest[64];
	char		expected[64];
	size_t		size;
	size_t		copy;
	size_t		i;

	test_begin("ft_strlcpy");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(dest, '#', sizeof(dest));
		memset(expected, '#', sizeof(expected));
		size = i;
		copy = strlen(g_samples[i]);
		if (size)
		{
			if (copy >= size)
				copy = size - 1;
			memcpy(expected, g_samples[i], copy);
			expected[copy] = '\0';
		}
		CHECK(ft_strlcpy(dest, g_samples[i], size) == strlen(g_samples[i])
			&& memcmp(dest, expected, sizeof(dest)) == 0);
		i++;
	}
	test_end();
}

static void	test_strlcat(void)
{
	char		dest[64];
	char		expected[64];
	size_t		dstlen;
	size_t		srclen;
	size_t		size;
	size_t		i;
	size_t		j;
	size_t		result;

	test_begin("ft_strlcat");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(dest, '\0', sizeof(dest));
		memset(expected, '\0', sizeof(expected));
		strcpy(dest, g_samples[i]);
		strcpy(expected, g_samples[i]);
		dstlen = strlen(expected);
		srclen = strlen(g_samples[SAMPLE_COUNT - i - 1]);
		size = i;
		if (dstlen >= size)
			result = size + srclen;
		else
		{
			result = dstlen + srclen;
			j = 0;
			while (g_samples[SAMPLE_COUNT - i - 1][j]
				&& dstlen + j + 1 < size)
			{
				expected[dstlen + j] = g_samples[SAMPLE_COUNT - i - 1][j];
				j++;
			}
			expected[dstlen + j] = '\0';
		}
		CHECK(ft_strlcat(dest, g_samples[SAMPLE_COUNT - i - 1], size) == result
			&& memcmp(dest, expected, sizeof(dest)) == 0);
		i++;
	}
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(dest, 'a', sizeof(dest));
		memset(expected, 'a', sizeof(expected));
		dest[40] = '\0';
		expected[40] = '\0';
		size = i;
		srclen = strlen(g_samples[i]);
		CHECK(ft_strlcat(dest, g_samples[i], size) == size + srclen
			&& memcmp(dest, expected, sizeof(dest)) == 0);
		i++;
	}
	test_end();
}

static void	test_strdup(void)
{
	char	*copy;
	int		i;

	test_begin("ft_strdup");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		copy = ft_strdup(g_samples[i]);
		CHECK(copy && copy != g_samples[i] && strcmp(copy, g_samples[i]) == 0);
		free(copy);
		i++;
	}
	test_end();
}

static void	test_strjoin(void)
{
	char	expected[128];
	char	*actual;
	int		i;

	test_begin("ft_strjoin");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		snprintf(expected, sizeof(expected), "%s%s", g_samples[i],
			g_samples[SAMPLE_COUNT - i - 1]);
		actual = ft_strjoin(g_samples[i], g_samples[SAMPLE_COUNT - i - 1]);
		CHECK(actual && strcmp(actual, expected) == 0);
		free(actual);
		i++;
	}
	test_end();
}

static void	reference_trim(const char *input, const char *set, char *output)
{
	size_t	start;
	size_t	end;
	size_t	i;

	start = 0;
	end = strlen(input);
	while (input[start] && strchr(set, input[start]))
		start++;
	while (end > start && strchr(set, input[end - 1]))
		end--;
	i = 0;
	while (start < end)
		output[i++] = input[start++];
	output[i] = '\0';
}

static void	test_strtrim(void)
{
	char	expected[128];
	char	*actual;
	int		i;

	test_begin("ft_strtrim");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		reference_trim(g_samples[i], (i % 2) ? " a" : "\t\n", expected);
		actual = ft_strtrim(g_samples[i], (i % 2) ? " a" : "\t\n");
		CHECK(actual && strcmp(actual, expected) == 0);
		free(actual);
		i++;
	}
	test_end();
}

static void	test_substr(void)
{
	char		expected[128];
	char		*actual;
	size_t		source_length;
	size_t		start;
	size_t		length;
	size_t		i;
	size_t		copy;

	test_begin("ft_substr");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		source_length = strlen(g_samples[i]);
		start = (i * 7) % (source_length + 3);
		length = (i * 11) % 30;
		copy = 0;
		if (start < source_length)
		{
			copy = source_length - start;
			if (copy > length)
				copy = length;
		}
		memcpy(expected, g_samples[i] + (start < source_length ? start
			: source_length), copy);
		expected[copy] = '\0';
		actual = ft_substr(g_samples[i], (unsigned int)start, length);
		CHECK(actual && strcmp(actual, expected) == 0);
		free(actual);
		start = source_length ? source_length - 1 : 0;
		actual = ft_substr(g_samples[i], (unsigned int)start, 20);
		CHECK(actual && strcmp(actual, g_samples[i] + start) == 0);
		free(actual);
		i++;
	}
	test_end();
}

static void	test_split(void)
{
	char	expected[SAMPLE_COUNT][64];
	char	**actual;
	char	delimiter;
	size_t	count;
	size_t	i;
	size_t	j;
	int		ok;

	test_begin("ft_split");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		delimiter = ", a"[i % 3];
		memset(expected, 0, sizeof(expected));
		count = reference_split(g_samples[i], delimiter, expected);
		actual = ft_split(g_samples[i], delimiter);
		ok = (actual != NULL);
		j = 0;
		while (ok && j < count)
		{
			if (!actual[j] || strcmp(actual[j], expected[j]) != 0)
				ok = 0;
			j++;
		}
		if (ok && actual[j] != NULL)
			ok = 0;
		j = 0;
		if (actual)
		{
			while (actual[j])
				free(actual[j++]);
			free(actual);
		}
		CHECK(ok);
		i++;
	}
	test_end();
}

static char	map_character(unsigned int index, char character)
{
	if (index % 2)
		return ((char)(character + 1));
	return (character);
}

static void	test_strmapi(void)
{
	char	expected[128];
	char	*actual;
	size_t	i;

	test_begin("ft_strmapi");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		strcpy(expected, g_samples[i]);
		for (size_t j = 1; expected[j]; j += 2)
			expected[j] = (char)(expected[j] + 1);
		actual = ft_strmapi(g_samples[i], map_character);
		CHECK(actual && strcmp(actual, expected) == 0);
		free(actual);
		i++;
	}
	test_end();
}

void	test_string_functions(void)
{
	test_atoi();
	test_itoa();
	test_strlen();
	test_strchr();
	test_strrchr();
	test_strncmp();
	test_strnstr();
	test_strlcpy();
	test_strlcat();
	test_strdup();
	test_strjoin();
	test_strtrim();
	test_substr();
	test_split();
	test_strmapi();
}
