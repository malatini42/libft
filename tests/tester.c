#include "tester.h"

const char *g_samples[SAMPLE_COUNT] = {
	"", "a", "42", "Hello", "libft", "one two", " leading",
	"trailing ", "  both  ", "comma,sep", "a,,b,", "0123456789",
	"Case-Sensitive", "\ttab", "\nline", "special!@#",
	"a longer sample string", "x", "A", "end"
};

static const char	*g_name;
static int			g_group_tests;
static int			g_group_failures;
static int			g_suite_failures;

void	test_begin(const char *name)
{
	g_name = name;
	g_group_tests = 0;
	g_group_failures = 0;
}

void	test_check(int passed)
{
	g_group_tests++;
	if (!passed)
	{
		g_group_failures++;
		printf("FAIL %s case %d\n", g_name, g_group_tests);
	}
}

void	test_end(void)
{
	if (g_group_tests < 20)
	{
		printf("FAIL %s only has %d cases (need at least 20)\n",
			g_name, g_group_tests);
		g_group_failures++;
	}
	g_suite_failures += g_group_failures;
	printf("%-16s %d cases, %d failed\n", g_name, g_group_tests,
		g_group_failures);
}

int	test_result(void)
{
	return (g_suite_failures == 0);
}

int	main(void)
{
	test_char_functions();
	test_memory_functions();
	test_string_functions();
	test_output_functions();
	test_list_functions();
	if (!test_result())
	{
		printf("Libft tester failed.\n");
		return (1);
	}
	printf("Libft tester passed.\n");
	return (0);
}
