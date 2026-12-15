#include <fcntl.h>
#include <unistd.h>

static char	buf[1024 * 1024];
static int	stack[1024 * 1024];
static int	len;
static int	stride;
static int	top;

// Labels cell i and pushes it on the stack if it is inside the grid and is land.
static void	push(int i, char label)
{
	if (i >= 0 && i < len && buf[i] == 'X')
	{
		buf[i] = label;
		stack[top++] = i;
	}
}

// Replaces the island that contains cell i with label.
static void	fill(int i, char label)
{
	int	cur;

	push(i, label);
	while (top > 0)
	{
		cur = stack[--top];
		push(cur - stride, label);
		push(cur + stride, label);
		push(cur - 1, label);
		push(cur + 1, label);
	}
}

// Prints the newline required for every error case.
static int	print_newline(void)
{
	write(1, "\n", 1);
	return (0);
}

static int	valid(void)
{
	int	w;
	int	i;

	w = 0;
	while (w < len && buf[w] != '\n')
		w++;
	if (w == 0 || len % (w + 1) != 0)
		return (0);
	stride = w + 1;
	for (i = 0; i < len; i++)
	{
		if (i % stride == w)
		{
			if (buf[i] != '\n')
				return (0);
		}
		else if (buf[i] != '.' && buf[i] != 'X')
			return (0);
	}
	return (1);
}

int	main(int ac, char **av)
{
	int	fd;
	int	n;
	int	i;
	int	count;

	if (ac != 2)
		return (print_newline());
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		return (print_newline());
	while ((n = read(fd, buf + len, sizeof(buf) - len)) > 0)
		len += n;
	close(fd);
	if (len > 0 && buf[len - 1] != '\n')
		buf[len++] = '\n';
	if (!valid())
		return (print_newline());
	count = 0;
	for (i = 0; i < len; i++)
		if (buf[i] == 'X')
			fill(i, '0' + count++);
	write(1, buf, len);
	return (0);
}
