#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int	*a;
	int	*b;
	int	size_a;
	int	size_b;
	int	capacity;
} 				t_stack;

int	parse_values(int argc, char **argv, int **out_values, int *out_count);
void	sort_stack(t_stack *s);

void	op_sa(t_stack *s, int print);
void	op_pa(t_stack *s, int print);
void	op_pb(t_stack *s, int print);
void	op_ra(t_stack *s, int print);
void	op_rra(t_stack *s, int print);

int	is_space(char c);
int	is_digit(char c);
int	is_sorted(const int *arr, int size);
void	write_error(void);

#endif
