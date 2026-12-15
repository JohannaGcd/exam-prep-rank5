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

// Adds cell i to the stack if it is inside the grid and is land.
// Turning it into '.' marks it as visited so it is never added twice.
static void	push(int i)
{
	if (i >= 0 && i < len && buf[i] == 'X')
	{
		buf[i] = '.';
		stack[top++] = i;
	}
}

// Newlines are not 'X', so left/right neighbours at row edges are safe.
static int	fill(int start)
{
	int	size;
	int	cur;

	size = 0;
	push(start);                  // start the island with this land cell
	while (top > 0)               // until no unvisited land is left
	{
		cur = stack[--top];       // take one cell off the stack
		size++;                   // count it as part of the island
		push(cur - stride);       // cell above
		push(cur + stride);       // cell below
		push(cur - 1);            // cell to the left
		push(cur + 1);            // cell to the right
	}
	return (size);
}

static int	valid(void)
{
	int	i;
	int	w;

	// Width = length of the first row, found by looking for its newline.
	w = 0;
	while (w < len && buf[w] != '\n')
		w++;
	// Every row is w characters plus a newline, so the file length must
	// divide evenly by w + 1. An empty file has w == 0, so it fails here.
	if (w == 0 || len % (w + 1) != 0)
		return (0);
	stride = w + 1;
	// Position i is at column i % stride. Column w must hold a newline;
	// every other column must hold '.' or 'X'.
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

	// 1. Check that exactly one file argument was given.
	if (ac != 2)
		return (1);
	// 2. Open the file and read all of it into buf. len counts the bytes.
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		return (error());
	while ((n = read(fd, buf + len, sizeof(buf) - len)) > 0)
		len += n;
	close(fd);
	// 3. Check that the content is a valid grid.
	if (!valid())
		return (error());
	// 4. Fill each island once and keep the largest size.
	// Cells filled earlier are now '.', so they are skipped.
	best = 0;
	for (i = 0; i < len; i++)
	{
		size = 0;
		if (buf[i] == 'X')
			size = fill(i);
		if (size > best)
			best = size;
	}
	// 5. Print the largest size, followed by a newline.
	put_int(best);
	write(1, "\n", 1);
	return (0);
}
