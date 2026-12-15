#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int w, h;

static int	cell(char *b, int x, int y)
{
	if (x < 0 || y < 0 || x >= w || y >= h)
		return (0);
	return (b[y * w + x]);
}

static char	*step(char *b)
{
	char	*n;

	int x, y, dx, dy, c;
	n = calloc(w * h, 1);
	if (!n)
		return (NULL);
	for (y = 0; y < h; y++)
	{
		for (x = 0; x < w; x++)
		{
			c = 0;
			for (dy = -1; dy <= 1; dy++)
			{
				for (dx = -1; dx <= 1; dx++)
				{
					if (dx || dy)
						c += cell(b, x + dx, y + dy);
				}
			}
			n[y * w + x] = (c == 3 || (c == 2 && b[y * w + x]));
		}
	}
	free(b);
	return (n);
}

int	main(int ac, char **av)
{
	int it, x = 0, y = 0, pen = 0, i, j;
	char *b, c;

	if (ac != 4)
		return (1);
	w = atoi(av[1]);
	h = atoi(av[2]);
	it = atoi(av[3]);
	if (w <= 0 || h <= 0 || it < 0)
		return (1);
	b = calloc(w * h, 1);
	if (!b)
		return (1);
	while (read(0, &c, 1) > 0)
	{
		if (c == 'x')
			pen = !pen;
		else if (c == 'w')
			y--;
		else if (c == 's')
			y++;
		else if (c == 'a')
			x--;
		else if (c == 'd')
			x++;
		if (pen && x >= 0 && y >= 0 && x < w && y < h)
			b[y * w + x] = 1;
	}
	while (it-- > 0)
	{
		if (!(b = step(b)))
			return (1);
	}
	for (i = 0; i < h; i++)
	{
		for (j = 0; j < w; j++)
		{
			putchar(b[i * w + j] ? 'O' : ' ');
		}
		putchar('\n');
	}
	free(b);
	return (0);
}