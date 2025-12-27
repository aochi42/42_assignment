#include "push_swap.h"

static int	parse_int(const char *s, int *idx, int *out)
{
	long long	val;
	long long	limit;
	int			sign;

	sign = 1;
	val = 0;
	if (s[*idx] == '+' || s[*idx] == '-')
	{
		if (s[*idx] == '-')
			sign = -1;
		(*idx)++;
	}
	if (!is_digit(s[*idx]))
		return (-1);
	if (sign == 1)
		limit = INT_MAX;
	else
		limit = (long long)INT_MAX + 1;
	while (is_digit(s[*idx]))
	{
		val = (val * 10) + (s[*idx] - '0');
		if (val > limit)
			return (-1);
		(*idx)++;
	}
	*out = (int)(val * sign);
	return (0);
}

static int	count_numbers(int argc, char **argv, int *out_count)
{
	int	count;
	int	i;

	count = 0;
	i = 1;
	while (i < argc)
	{
		int	idx;
		int	has_num;
		int	tmp;

		idx = 0;
		has_num = 0;
		if (argv[i][0] == '\0')
			return (-1);
		while (argv[i][idx])
		{
			while (is_space(argv[i][idx]))
				idx++;
			if (!argv[i][idx])
				break ;
			if (parse_int(argv[i], &idx, &tmp) != 0)
				return (-1);
			if (argv[i][idx] && !is_space(argv[i][idx]))
				return (-1);
			count++;
			has_num = 1;
		}
		if (!has_num)
			return (-1);
		i++;
	}
	*out_count = count;
	return (0);
}

static int	fill_numbers(int argc, char **argv, int *values, int count)
{
	int	i;
	int	out;

	i = 1;
	out = 0;
	while (i < argc)
	{
		int	idx;
		int	has_num;

		idx = 0;
		has_num = 0;
		while (argv[i][idx])
		{
			while (is_space(argv[i][idx]))
				idx++;
			if (!argv[i][idx])
				break ;
			if (parse_int(argv[i], &idx, &values[out]) != 0)
				return (-1);
			if (argv[i][idx] && !is_space(argv[i][idx]))
				return (-1);
			out++;
			has_num = 1;
		}
		if (!has_num)
			return (-1);
		i++;
	}
	if (out != count)
		return (-1);
	return (0);
}

static void	swap_int(int *a, int *b)
{
	int	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	quicksort(int *arr, int left, int right)
{
	int	pivot;
	int	i;
	int	j;

	i = left;
	j = right;
	pivot = arr[(left + right) / 2];
	while (i <= j)
	{
		while (arr[i] < pivot)
			i++;
		while (arr[j] > pivot)
			j--;
		if (i <= j)
		{
			swap_int(&arr[i], &arr[j]);
			i++;
			j--;
		}
	}
	if (left < j)
		quicksort(arr, left, j);
	if (i < right)
		quicksort(arr, i, right);
}

static int	binary_search(const int *arr, int size, int target)
{
	int	left;
	int	right;

	left = 0;
	right = size - 1;
	while (left <= right)
	{
		int	mid;

		mid = left + ((right - left) / 2);
		if (arr[mid] == target)
			return (mid);
		if (arr[mid] < target)
			left = mid + 1;
		else
			right = mid - 1;
	}
	return (-1);
}

static int	rank_values(int *values, int count)
{
	int	*sorted;
	int	i;

	sorted = (int *)malloc(sizeof(int) * count);
	if (!sorted)
		return (-1);
	i = 0;
	while (i < count)
	{
		sorted[i] = values[i];
		i++;
	}
	quicksort(sorted, 0, count - 1);
	i = 1;
	while (i < count)
	{
		if (sorted[i] == sorted[i - 1])
		{
			free(sorted);
			return (-1);
		}
		i++;
	}
	i = 0;
	while (i < count)
	{
		int	idx;

		idx = binary_search(sorted, count, values[i]);
		if (idx < 0)
		{
			free(sorted);
			return (-1);
		}
		values[i] = idx;
		i++;
	}
	free(sorted);
	return (0);
}

int	parse_values(int argc, char **argv, int **out_values, int *out_count)
{
	int	count;
	int	*values;

	*out_values = NULL;
	*out_count = 0;
	if (argc <= 1)
		return (0);
	if (count_numbers(argc, argv, &count) != 0)
		return (-1);
	if (count == 0)
		return (-1);
	values = (int *)malloc(sizeof(int) * count);
	if (!values)
		return (-1);
	if (fill_numbers(argc, argv, values, count) != 0)
	{
		free(values);
		return (-1);
	}
	if (rank_values(values, count) != 0)
	{
		free(values);
		return (-1);
	}
	*out_values = values;
	*out_count = count;
	return (0);
}
