#include "stdio.h"
#include "stdlib.h"


// returns the length of a string
int slen(char *s)
{
	int i = 0;
	for ( ;s[i]; i++);
	return i;
}

// returns the minimum of three integers
int min(int a, int b, int c)
{
	return a < b ? (a < c ? a : c) : (b < c ? b : c);
}



// returns 0 on success, 1 on error
int bsq(FILE *file)
{
	// format of the first line: height, empty char, obstacle char, full char
	char empty = 0;
	// used to store the obstacle and full characters, as well as the height of the map
	char obstacle = 0;
	// used to store the full character
	char full = 0;
	// used to store the height of the map
	int height = 0;

	// read the first line of the file and parse the height and characters
	if (fscanf(file, "%d%c%c%c\n", &height, &empty, &obstacle, &full) != 4)
		return 1;

	// check for invalid input
	if (height <= 0 || empty == obstacle || empty == full || obstacle == full)
		return 1;

	// allocate memory for the map and read it from the file
	char** map = calloc(height, sizeof(char*));
	int i = 0, w;
	char *line = NULL;
	size_t len = 0;
	// read the map from the file, line by line
	for (; getline(&line, &len, file) != -1; i++)
	{
		if (i == height)
			return 1;
		map[i] = line;
		line = NULL;
		len = 0;
		if (i == 0)
		{
			w = slen(map[0]);
			if (w < 2 || map[0][w-1] != '\n')
				return 1;
		}
		else if (w != slen(map[i]) || map[i][w-1] != '\n')
			return 1;
	}

	// check if the number of lines read is equal to the height specified in the first line
	if (i < height)
		return 1;
	int **dp = calloc(height + 1, sizeof(int*));
	int y = 0, x = 0, size = 0;
	// allocate memory for the dp array and initialize it to 0
	for (int i = 0; i <= height; i++)
		dp[i] = calloc(w + 1, sizeof(int));
	// iterate through the map and fill the dp array with the size of the largest square that can be formed at each position
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < w - 1; j++)
		{
			if (map[i][j] == empty)
			{
				dp[i+1][j+1] = 1 + min(dp[i][j], dp[i+1][j], dp[i][j+1]);
				if (size < dp[i+1][j+1])
					y = i, x = j, size = dp[i+1][j+1]; 
			}
			else if (map[i][j] != obstacle)
				return 1;
		}
	}

	// fill the largest square in the map with the full character
	for (int i = y - size + 1; i <= y; i++)
	{
		for (int j = x - size + 1; j <= x; j++)
			map[i][j] = full;
	}

	// print the map to stdout
	for (int i = 0; i < height; i++)
		fprintf(stdout, "%s", map[i]);
	return 0;
}


// main function that handles command line arguments and calls the bsq function
int main(int ac, char **av)
{
	if (ac == 1)
		bsq(stdin);
	else if (ac == 2)
	{
		FILE *file = fopen(av[1], "r");
		if (!file || bsq(file))
			fprintf(stderr, "Error: invalid map\n");
		if (file)
			fclose(file);
	}
	else
		fprintf(stderr, "Error: invalid map\n");

	return 0;
}