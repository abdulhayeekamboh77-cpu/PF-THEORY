/* Programmer: Abdul Hayee Kamboh 
Program: Pattern Printing
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
int main(void) 
{
    int n;
    printf("Enter an odd value of N: ");
  
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) 
    {
        printf("N must be an odd number, 3 or more.\n");
        return 1;
    }
    int rows = 2 * n - 1, width = 4 * n - 3, c = 2 * n - 2;

    for (int r = 0; r < rows; r++) 
    {          
        for (int col = 0; col < width; col++) 
        {
            int star;
            if (r < n) 
            {
                star = (col == c - 2 * r || col == c + 2 * r);
            } else 
            {
                int k = r - (n - 1);
                star = (col == k || col == width - 1 - k);
                if (r == rows - 1)          
                    star = col >= n - 1 && col <= 3 * n - 3 && (col - (n - 1)) % 2 == 0;
            }
            putchar(star ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
