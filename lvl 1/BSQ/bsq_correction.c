#include <stdio.h>
#include <stdlib.h>

int		rows, cols;
char	empty, obstacle, full;
char	**map;

int	min(int a, int b)
{
	return (a < b ? a : b);
}

int	read_map(FILE *f)
{
	size_t	size;
	ssize_t	len;
	char	*extra;
	int		r, i;

	if (fscanf(f, "%d %c %c %c%*c", &rows, &empty, &obstacle, &full) != 4
		|| rows <= 0 || empty == obstacle || empty == full || obstacle == full)
		return (0);
	map = calloc(rows, sizeof(char *));
	if (!map)
		return (0);
	for (r = 0; r < rows; r++)
	{
		size = 0;
		len = getline(&map[r], &size, f);
		if (len <= 0 || map[r][len - 1] != '\n')
			return (0);
		map[r][--len] = '\0';
		if (r == 0)
			cols = len;
		if (len == 0 || len != cols)
			return (0);
		for (i = 0; i < cols; i++)
			if (map[r][i] != empty && map[r][i] != obstacle)
				return (0);
	}
	extra = NULL;
	size = 0;
	len = getline(&extra, &size, f);
	free(extra);
	return (len == -1);
}

int	fill_square(void)
{
	int	*d;
	int	x, y, s, best = 0, top = 0, left = 0;
	int	w = cols + 1;

	d = calloc((rows + 1) * w, sizeof(int));
	if (!d)
		return (0);
	for (y = 0; y < rows; y++)
		for (x = 0; x < cols; x++)
		{
			s = 0;
			if (map[y][x] != obstacle)
				s = 1 + min(min(d[y * w + x + 1], d[(y + 1) * w + x]),
						d[y * w + x]);
			d[(y + 1) * w + x + 1] = s;
			// Strict '>' keeps the topmost, then leftmost square.
			if (s > best)
			{
				best = s;
				top = y - s + 1;
				left = x - s + 1;
			}
		}
	for (y = top; y < top + best; y++)
		for (x = left; x < left + best; x++)
			map[y][x] = full;
	free(d);
	return (1);
}

void	free_map(void)
{
	int	r;

	if (!map)
		return ;
	for (r = 0; r < rows; r++)
		free(map[r]);
	free(map);
	map = NULL;
}

void	process(FILE *f)
{
	int	y;

	if (read_map(f) && fill_square())
		for (y = 0; y < rows; y++)
			fprintf(stdout, "%s\n", map[y]);
	else
		fprintf(stderr, "map error\n");
	free_map();
}

int	main(int ac, char **av)
{
	FILE	*f;
	int		i;

	if (ac == 1)
		process(stdin);
	for (i = 1; i < ac; i++)
	{
		f = fopen(av[i], "r");
		if (f)
		{
			process(f);
			fclose(f);
		}
		else
			fprintf(stderr, "map error\n");
	}
	return (0);
}
