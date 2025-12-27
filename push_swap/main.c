#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_stack	s;
	int		*values;
	int		count;

	values = NULL;
	count = 0;
	if (parse_values(argc, argv, &values, &count) != 0)
	{
		write_error();
		return (1);
	}
	if (count == 0)
		return (0);
	s.a = values;
	s.b = (int *)malloc(sizeof(int) * count);
	if (!s.b)
	{
		free(values);
		write_error();
		return (1);
	}
	s.size_a = count;
	s.size_b = 0;
	s.capacity = count;
	sort_stack(&s);
	free(s.a);
	free(s.b);
	return (0);
}
