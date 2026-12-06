/* Programmer: Abdul Hayee Kamboh 
Program: Conway's Game of life (DYNAMIC 2D ARRAYS & FILE I/O)
Roll No: 26K-0026
Section: BSAI-1A */


#include <stdio.h>
#include <stdlib.h>

void freeGrid(int **g, int n)
{
    int i;
    if (g == NULL) return;
    for (i = 0; i < n; i++) free(g[i]); 
    free(g);
}

int **makeGrid(int n)
{
    int i;
    int **g = (int **)calloc(n, sizeof(int *));
    if (g == NULL) return NULL;
    for (i = 0; i < n; i++) // i = Row
    {
        g[i] = (int *)calloc(n, sizeof(int));
        if (g[i] == NULL)
        {
            freeGrid(g, n);
            return NULL;
        }
    }
    return g;
}

int neighbours(int **g, int n, int r, int c)
{
    int count = 0, dr, dc, i, j; // j = Column
    for (dr = -1; dr <= 1; dr++)
        for (dc = -1; dc <= 1; dc++)
        {
            i = r + dr; // dr = Row offset
            j = c + dc; // dc = Column offset
            if ((dr != 0 || dc != 0) && i >= 0 && i < n && j >= 0 && j < n)
                count += g[i][j];
        }
    return count;
}

void printGrid(int **g, int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++) printf("%d ", g[i][j]);
        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int n, gens, g, i, j, live, ok; // live = Neighbour number
    int **curr_grid, **next_grid, **temp;

    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }
    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Cannot open file.\n");
        return 1;
    }
    if (fscanf(fp, "%d %d", &n, &gens) != 2 || n <= 0 || gens < 0)
    {
        printf("Bad file.\n");
        fclose(fp);
        return 1;
    }
    curr_grid = makeGrid(n);
    next_grid = makeGrid(n);
    ok = (curr_grid != NULL && next_grid != NULL); // curr_gird = Current generation

    for (i = 0; ok && i < n; i++)
        for (j = 0; ok && j < n; j++)
            ok = (fscanf(fp, "%d", &curr_grid[i][j]) == 1);
    fclose(fp);

    if (ok)
    {
        for (g = 0; g < gens; g++)
        {
            for (i = 0; i < n; i++)
                for (j = 0; j < n; j++)
                {
                    live = neighbours(curr_grid, n, i, j);
                    next_grid[i][j] = (live == 3 || (curr_grid[i][j] && live == 2)); // next_grid
                  }
            temp = curr_grid;
            curr_grid = next_grid;
            next_grid = temp;
            printf("Generation %d:\n", g + 1);
            printGrid(curr_grid, n);
        }
    }
    else printf("Memory or input error.\n");

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
    return ok ? 0 : 1;
}
