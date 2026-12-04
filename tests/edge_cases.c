#include "../libft/include/libft.h"

static int	test_calloc(void)
{
	unsigned char	*memory;
	size_t			i;

	if (ft_calloc((size_t)-1, 2) != NULL)
		return (1);
	memory = (unsigned char *)ft_calloc(8, sizeof(unsigned char));
	if (!memory)
		return (1);
	i = 0;
	while (i < 8 && memory[i] == 0)
		i++;
	free(memory);
	return (i != 8);
}

static int	test_split(void)
{
	char	**parts;

	parts = ft_split("", ',');
	if (!parts || parts[0] != NULL)
		return (1);
	free(parts);
	parts = ft_split(",,,", ',');
	if (!parts || parts[0] != NULL)
		return (1);
	free(parts);
	return (0);
}

static int	test_memmove(void)
{
	char	forward[8] = "abcdef";
	char	backward[8] = "abcdef";

	ft_memmove(forward + 2, forward, 4);
	ft_memmove(backward, backward + 2, 4);
	if (ft_strncmp(forward, "ababcd", 6) != 0)
		return (1);
	if (ft_strncmp(backward, "cdefef", 6) != 0)
		return (1);
	return (0);
}

static int	test_strnstr(void)
{
	const char	*text;

	text = "abcdef";
	if (ft_strnstr(text, "cd", 4) != text + 2)
		return (1);
	if (ft_strnstr(text, "cd", 3) != NULL)
		return (1);
	return (0);
}

int	main(void)
{
	if (test_calloc() || test_split() || test_memmove() || test_strnstr())
	{
		printf("edge-case tests failed\n");
		return (1);
	}
	printf("edge-case tests passed\n");
	return (0);
}
