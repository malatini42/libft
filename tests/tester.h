#ifndef LIBFT_TESTER_H
# define LIBFT_TESTER_H

# include "../libft/include/libft.h"
# include <ctype.h>
# include <limits.h>
# include <stdint.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>

# define SAMPLE_COUNT 20
# define CHECK(value) test_check(!!(value))

extern const char *g_samples[SAMPLE_COUNT];

void	test_begin(const char *name);
void	test_check(int passed);
void	test_end(void);
int		test_result(void);
void	test_char_functions(void);
void	test_memory_functions(void);
void	test_string_functions(void);
void	test_output_functions(void);
void	test_list_functions(void);

#endif
