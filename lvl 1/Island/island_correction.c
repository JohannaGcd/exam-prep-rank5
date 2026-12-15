#include <fcntl.h>
#include <unistd.h>

static char	buf[1001 * 1000];
static int	stack[1001 * 1000];
static int	len;
static int	stride;
static int	top;

static int	error(void)
{
	write(1, "Map Error\n", 10);
	return (1);
}

static void	put_int(int n)
{
	char	c;

	if (n >= 10)
		put_int(n / 10);
	c = '0' + n % 10;
	write(1, &c, 1);
}

static void	push(int i)
{
	if (i >= 0 && i < len && buf[i] == 'X')
	{
		buf[i] = '.';
		stack[top++] = i;
	}
}

static int	fill(int start)
{
	int	size;
	int	cur;

	size = 0;
	push(start);
	while (top > 0)
	{
		cur = stack[--top];
		size++;
		push(cur - stride);
		push(cur + stride);
		push(cur - 1);
		push(cur + 1);
	}
	return (size);
}

static int	valid(void)
{
	int	i;
	int	w;

	w = 0;
	while (w < len && buf[w] != '\n')
	{
		w++;
	}
	if (w == 0 || len % (w + 1) != 0)
		return (0);
	stride = w + 1;
	for (i = 0; i < len; i++)
	{
		if (i % stride == w && buf[i] != '\n')
			return (0);
		if (i % stride != w && buf[i] != '.' && buf[i] != 'X')
			return (0);
	}
	return (1);
}

int	main(int ac, char **av)
{
	int	fd;
	int	n;
	int	i;
	int	size;
	int	best;

	if (ac != 2)
		return (1);
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		return (error());
	while ((n = read(fd, buf + len, sizeof(buf) - len)) > 0)
	{
		len += n;
	}
	close(fd);
	if (!valid())
		return (error());
	best = 0;
	for (i = 0; i < len; i++)
	{
		size = 0;
		if (buf[i] == 'X')
			size = fill(i);
		if (size > best)
			best = size;
	}
	put_int(best);
	write(1, "\n", 1);
	return (0);
}
