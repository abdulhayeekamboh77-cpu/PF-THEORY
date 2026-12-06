/* Programmer: Abdul Hayee Kamboh 
Program: Pattern Printing
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
int main(void) 
{
    int n;
    printf("Enter an odd value of n: ");
  
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) 
    {
        printf("n must be an odd number\n");
        return 1;
    }
    int i = 2 * n - 1, width = 4 * n - 3, c = 2 * n - 2; // i = Row

    for (int r = 0; r < i; r++) 
    {          
        for (int j = 0; j < width; j++) // j = Column
        {
            int star;
            if (r < n) 
            {
                star = (j == c - 2 * r || j == c + 2 * r); // c = Center
            } else 
            {
                int k = r - (n - 1);
                star = (j == k || j == width - 1 - k);
                if (r == i - 1)          
                star = j >= n - 1 && j <= 3 * n - 3 && (j - (n - 1)) % 2 == 0;
            }
            putchar(star ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
