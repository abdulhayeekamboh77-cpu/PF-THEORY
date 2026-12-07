/* Programmer: Abdul Hayee Kamboh 
Program: Conway's Game of life (DYNAMIC 2D ARRAYS & FILE I/O)
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
#include <stdlib.h>

int countNeighbors(int **grid, int n, int r, int c) // Count live neighbors of cell (r, c)
{
    int count = 0;
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            if (i == 0 && j == 0)
                continue;         // Skip the cell itself 

            int nr = r + i;
            int nc = c + j;

            if (nr >= 0 && nr < n && nc >= 0 && nc < n) // Stay inside the grid
                count += grid[nr][nc];
        }
    }
    return count;
}

void printGrid(int **grid, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            printf("%c ", grid[i][j] ? '*' : '.');
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Error: filename not provided.\n");
        printf("Usage: %s Input.txt\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    int n, gens;
    fscanf(fp, "%d", &n);       // Grid size 
    fscanf(fp, "%d", &gens);    // Number of generations

    int **curr_grid = (int **)malloc(n * sizeof(int *));
    int **next_grid = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        curr_grid[i] = (int *)malloc(n * sizeof(int));
        next_grid[i] = (int *)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &curr_grid[i][j]);
    fclose(fp);

    printf("Generation 0:\n");
    printGrid(curr_grid, n);

    for (int g = 1; g <= gens; g++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                int neighbors = countNeighbors(curr_grid, n, i, j);

                if (curr_grid[i][j] == 1)
                {
                
                    if (neighbors == 2 || neighbors == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else
                {
                
                    if (neighbors == 3)  // Dead cell: becomes alive with exactly 3 neighbors 
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printf("Generation %d:\n", g);
        printGrid(curr_grid, n);
    }

    for (int i = 0; i < n; i++)   //  Cleanup: free all memory
    {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}
