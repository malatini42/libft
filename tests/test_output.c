#include "tester.h"

typedef void	(*t_writer)(int, const void *);

static void	write_character(int fd, const void *value)
{
	ft_putchar_fd(*(const char *)value, fd);
}

static void	write_string(int fd, const void *value)
{
	ft_putstr_fd((char *)value, fd);
}

static void	write_line(int fd, const void *value)
{
	ft_putendl_fd((char *)value, fd);
}

static void	write_number(int fd, const void *value)
{
	ft_putnbr_fd(*(const int *)value, fd);
}

static ssize_t	capture_output(t_writer writer, const void *value,
							char *buffer, size_t capacity)
{
	int		pipe_fd[2];
	ssize_t	length;

	if (pipe(pipe_fd) == -1)
		return (-1);
	writer(pipe_fd[1], value);
	close(pipe_fd[1]);
	length = read(pipe_fd[0], buffer, capacity);
	close(pipe_fd[0]);
	return (length);
}

static void	test_putchar_fd(void)
{
	char		actual[8];
	char		expected;
	int			i;
	ssize_t	length;

	test_begin("ft_putchar_fd");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		expected = (g_samples[i][0] ? g_samples[i][0] : (char)i);
		memset(actual, 0xA5, sizeof(actual));
		length = capture_output(write_character, &expected, actual,
			sizeof(actual));
		CHECK(length == 1 && actual[0] == expected && actual[1] == (char)0xA5);
		i++;
	}
	test_end();
}

static void	test_putstr_fd(void)
{
	char		actual[64];
	int			i;
	ssize_t	length;

	test_begin("ft_putstr_fd");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(actual, 0xA5, sizeof(actual));
		length = capture_output(write_string, g_samples[i], actual,
			sizeof(actual));
		CHECK(length == (ssize_t)strlen(g_samples[i])
			&& memcmp(actual, g_samples[i], (size_t)length) == 0
			&& actual[length] == (char)0xA5);
		i++;
	}
	test_end();
}

static void	test_putendl_fd(void)
{
	char		actual[64];
	int			i;
	ssize_t	length;
	size_t		expected_length;

	test_begin("ft_putendl_fd");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		memset(actual, 0xA5, sizeof(actual));
		length = capture_output(write_line, g_samples[i], actual,
			sizeof(actual));
		expected_length = strlen(g_samples[i]) + 1;
		CHECK(length == (ssize_t)expected_length
			&& memcmp(actual, g_samples[i], expected_length - 1) == 0
			&& actual[expected_length - 1] == '\n'
			&& actual[expected_length] == (char)0xA5);
		i++;
	}
	test_end();
}

static void	test_putnbr_fd(void)
{
	static const int values[SAMPLE_COUNT] = {
		0, 1, -1, 2, -2, 9, -9, 10, -10, 42, -42, 123, -123, 1000,
		-1000, 123456, -123456, 2147483647, (-2147483647 - 1), 2026
	};
	char	expected[32];
	char	actual[32];
	int		i;
	ssize_t	length;

	test_begin("ft_putnbr_fd");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		snprintf(expected, sizeof(expected), "%d", values[i]);
		memset(actual, 0xA5, sizeof(actual));
		length = capture_output(write_number, &values[i], actual,
			sizeof(actual));
		CHECK(length == (ssize_t)strlen(expected)
			&& memcmp(actual, expected, (size_t)length) == 0
			&& actual[length] == (char)0xA5);
		i++;
	}
	test_end();
}

void	test_output_functions(void)
{
	test_putchar_fd();
	test_putstr_fd();
	test_putendl_fd();
	test_putnbr_fd();
}
