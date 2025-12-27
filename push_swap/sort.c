#include "push_swap.h"

static void	sort_three(t_stack *s)
{
	int	a;
	int	b;
	int	c;

	a = s->a[0];
	b = s->a[1];
	c = s->a[2];
	if (a > b && b < c && a < c)
		op_sa(s, 1);
	else if (a > b && b > c)
	{
		op_sa(s, 1);
		op_rra(s, 1);
	}
	else if (a > b && b < c && a > c)
		op_ra(s, 1);
	else if (a < b && b > c && a < c)
	{
		op_sa(s, 1);
		op_ra(s, 1);
	}
	else if (a < b && b > c && a > c)
		op_rra(s, 1);
}

static int	min_index(const int *arr, int size)
{
	int	min;
	int	idx;
	int	i;

	min = arr[0];
	idx = 0;
	i = 1;
	while (i < size)
	{
		if (arr[i] < min)
		{
			min = arr[i];
			idx = i;
		}
		i++;
	}
	return (idx);
}

static void	push_min_to_b(t_stack *s)
{
	int	idx;
	int	r;

	idx = min_index(s->a, s->size_a);
	if (idx <= s->size_a / 2)
	{
		while (idx > 0)
		{
			op_ra(s, 1);
			idx--;
		}
	}
	else
	{
		r = s->size_a - idx;
		while (r > 0)
		{
			op_rra(s, 1);
			r--;
		}
	}
	op_pb(s, 1);
}

static void	sort_small(t_stack *s)
{
	int	pushes;

	if (s->size_a == 2)
	{
		if (s->a[0] > s->a[1])
			op_sa(s, 1);
		return ;
	}
	if (s->size_a == 3)
	{
		sort_three(s);
		return ;
	}
	pushes = s->size_a - 3;
	while (pushes > 0)
	{
		push_min_to_b(s);
		pushes--;
	}
	sort_three(s);
	while (s->size_b > 0)
		op_pa(s, 1);
}

static void	radix_sort(t_stack *s)
{
	int	max;
	int	bits;
	int	bit;

	max = s->size_a - 1;
	bits = 0;
	while ((max >> bits) != 0)
		bits++;
	bit = 0;
	while (bit < bits)
	{
		int	i;
		int	size;

		i = 0;
		size = s->size_a;
		while (i < size)
		{
			if (((s->a[0] >> bit) & 1) == 0)
				op_pb(s, 1);
			else
				op_ra(s, 1);
			i++;
		}
		while (s->size_b > 0)
			op_pa(s, 1);
		bit++;
	}
}

void	sort_stack(t_stack *s)
{
	if (s->size_a < 2)
		return ;
	if (is_sorted(s->a, s->size_a))
		return ;
	if (s->size_a <= 5)
		sort_small(s);
	else
		radix_sort(s);
}
