#include "tester.h"

static int	g_deleted;

static t_list	*stack_list(t_list *nodes, int *values, int length)
{
	int	i;

	i = 0;
	while (i < length)
	{
		values[i] = i * 3 - 5;
		nodes[i].content = &values[i];
		nodes[i].next = (i + 1 < length) ? &nodes[i + 1] : NULL;
		i++;
	}
	if (length == 0)
		return (NULL);
	return (&nodes[0]);
}

static void	count_delete(void *content)
{
	(void)content;
	g_deleted++;
}

static void	free_delete(void *content)
{
	free(content);
	g_deleted++;
}

static void	*map_add_ten(void *content)
{
	int	*value;

	value = (int *)malloc(sizeof(int));
	if (value)
		*value = *(int *)content + 10;
	return (value);
}

static void	iter_add_one(void *content)
{
	(*(int *)content)++;
}

static void	test_lstnew(void)
{
	int		values[SAMPLE_COUNT];
	t_list	*node;
	int		i;

	test_begin("ft_lstnew");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		values[i] = i;
		node = ft_lstnew(&values[i]);
		CHECK(node && node->content == &values[i] && node->next == NULL);
		free(node);
		i++;
	}
	test_end();
}

static void	test_lstadd_front(void)
{
	t_list	nodes[SAMPLE_COUNT + 1];
	int		values[SAMPLE_COUNT];
	t_list	*head;
	int		i;

	test_begin("ft_lstadd_front");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		head = stack_list(nodes, values, i);
		nodes[SAMPLE_COUNT].content = NULL;
		nodes[SAMPLE_COUNT].next = NULL;
		ft_lstadd_front(&head, &nodes[SAMPLE_COUNT]);
		CHECK(head == &nodes[SAMPLE_COUNT] && head->next
			== (i ? &nodes[0] : NULL));
		i++;
	}
	test_end();
}

static void	test_lstsize(void)
{
	t_list	nodes[SAMPLE_COUNT];
	int		values[SAMPLE_COUNT];
	t_list	*head;
	int		i;

	test_begin("ft_lstsize");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		head = stack_list(nodes, values, i);
		CHECK(ft_lstsize(head) == i);
		i++;
	}
	test_end();
}

static void	test_lstlast(void)
{
	t_list	nodes[SAMPLE_COUNT];
	int		values[SAMPLE_COUNT];
	t_list	*head;
	int		i;

	test_begin("ft_lstlast");
	i = 1;
	while (i <= SAMPLE_COUNT)
	{
		head = stack_list(nodes, values, i);
		CHECK(ft_lstlast(head) == &nodes[i - 1]);
		i++;
	}
	test_end();
}

static void	test_lstadd_back(void)
{
	t_list	nodes[SAMPLE_COUNT + 1];
	int		values[SAMPLE_COUNT];
	t_list	*head;
	int		i;

	test_begin("ft_lstadd_back");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		head = stack_list(nodes, values, i);
		nodes[SAMPLE_COUNT].content = NULL;
		nodes[SAMPLE_COUNT].next = NULL;
		ft_lstadd_back(&head, &nodes[SAMPLE_COUNT]);
		CHECK((i ? head == &nodes[0] : head == &nodes[SAMPLE_COUNT])
			&& ft_lstlast(head) == &nodes[SAMPLE_COUNT]
			&& ft_lstsize(head) == i + 1);
		i++;
	}
	test_end();
}

static void	test_lstdelone(void)
{
	t_list	*node;
	int		value;
	int		i;

	test_begin("ft_lstdelone");
	g_deleted = 0;
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		value = i;
		node = ft_lstnew(&value);
		if (!node)
		{
			CHECK(0);
			i++;
			continue ;
		}
		ft_lstdelone(node, count_delete);
		CHECK(g_deleted == i + 1);
		i++;
	}
	test_end();
}

static void	test_lstclear(void)
{
	t_list	*head;
	t_list	*node;
	int		i;
	int		j;
	int		ok;

	test_begin("ft_lstclear");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		head = NULL;
		j = 0;
		ok = 1;
		while (j < i)
		{
			node = ft_lstnew(NULL);
			if (!node)
				ok = 0;
			else
				ft_lstadd_back(&head, node);
			j++;
		}
		g_deleted = 0;
		ft_lstclear(&head, count_delete);
		CHECK(ok && head == NULL && g_deleted == i);
		i++;
	}
	test_end();
}

static void	test_lstiter(void)
{
	t_list	nodes[SAMPLE_COUNT];
	int		values[SAMPLE_COUNT];
	t_list	*head;
	int		i;
	int		j;
	int		ok;

	test_begin("ft_lstiter");
	i = 0;
	while (i < SAMPLE_COUNT)
	{
		head = stack_list(nodes, values, i);
		ft_lstiter(head, iter_add_one);
		j = 0;
		ok = 1;
		while (j < i)
		{
			if (values[j] != j * 3 - 4)
				ok = 0;
			j++;
		}
		CHECK(ok);
		i++;
	}
	test_end();
}

static void	test_lstmap(void)
{
	t_list	nodes[SAMPLE_COUNT];
	int		values[SAMPLE_COUNT];
	t_list	*source;
	t_list	*mapped;
	t_list	*cursor;
	int		i;
	int		j;
	int		ok;

	test_begin("ft_lstmap");
	i = 1;
	while (i <= SAMPLE_COUNT)
	{
		source = stack_list(nodes, values, i);
		mapped = ft_lstmap(source, map_add_ten, free_delete);
		cursor = mapped;
		j = 0;
		ok = 1;
		while (j < i && cursor)
		{
			if (!cursor->content || *(int *)cursor->content != j * 3 + 5)
				ok = 0;
			cursor = cursor->next;
			j++;
		}
		CHECK(ok && j == i && cursor == NULL);
		g_deleted = 0;
		ft_lstclear(&mapped, free_delete);
		i++;
	}
	test_end();
}

void	test_list_functions(void)
{
	test_lstnew();
	test_lstadd_front();
	test_lstsize();
	test_lstlast();
	test_lstadd_back();
	test_lstdelone();
	test_lstclear();
	test_lstiter();
	test_lstmap();
}
