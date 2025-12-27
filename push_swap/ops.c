#include "push_swap.h"

void	op_sa(t_stack *s, int print)
{
	int	tmp;

	if (s->size_a < 2)
		return ;
	tmp = s->a[0];
	s->a[0] = s->a[1];
	s->a[1] = tmp;
	if (print)
		write(1, "sa\n", 3);
}

void	op_pa(t_stack *s, int print)
{
	int	i;

	if (s->size_b == 0)
		return ;
	i = s->size_a;
	while (i > 0)
	{
		s->a[i] = s->a[i - 1];
		i--;
	}
	s->a[0] = s->b[0];
	i = 0;
	while (i < s->size_b - 1)
	{
		s->b[i] = s->b[i + 1];
		i++;
	}
	s->size_a++;
	s->size_b--;
	if (print)
		write(1, "pa\n", 3);
}

void	op_pb(t_stack *s, int print)
{
	int	i;

	if (s->size_a == 0)
		return ;
	i = s->size_b;
	while (i > 0)
	{
		s->b[i] = s->b[i - 1];
		i--;
	}
	s->b[0] = s->a[0];
	i = 0;
	while (i < s->size_a - 1)
	{
		s->a[i] = s->a[i + 1];
		i++;
	}
	s->size_b++;
	s->size_a--;
	if (print)
		write(1, "pb\n", 3);
}

void	op_ra(t_stack *s, int print)
{
	int	i;
	int	tmp;

	if (s->size_a < 2)
		return ;
	tmp = s->a[0];
	i = 0;
	while (i < s->size_a - 1)
	{
		s->a[i] = s->a[i + 1];
		i++;
	}
	s->a[s->size_a - 1] = tmp;
	if (print)
		write(1, "ra\n", 3);
}

void	op_rra(t_stack *s, int print)
{
	int	i;
	int	tmp;

	if (s->size_a < 2)
		return ;
	tmp = s->a[s->size_a - 1];
	i = s->size_a - 1;
	while (i > 0)
	{
		s->a[i] = s->a[i - 1];
		i--;
	}
	s->a[0] = tmp;
	if (print)
		write(1, "rra\n", 4);
}
