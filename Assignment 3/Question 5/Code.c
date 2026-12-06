/* Programmer: Abdul Hayee Kamboh 
Program: Pattern Printing
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
int main(void) {
    int n;
    printf("Enter an odd value of n: ");
    if (scanf("%d", &n) != 1 || n < 3 || n % 2 == 0) {
        printf("n must be an odd number, 3 or more.\n");
        return 1;
    }
    int i = 3 * n - 2, width = 4 * n - 3, c = 2 * n - 2;

    for (int r = 0; r < i; r++) // i = Row
    {
        for (int j = 0; j < width; j++) // j = Column
        {
            int star;
            if (r < n - 1) // r = Row number
            {                   
                star = (j == c - r || j == c + r); // c = Center
            } else if (r == n - 1) 
            {           
                star = (j <= n - 1 || j >= 3 * n - 3);
            } else if (r <= 2 * n - 2) 
            {       
                int k = r - (n - 1);
                star = (j == k || j == width - 1 - k);
            } else {                      
                int m = r - (2 * n - 2);
                star = (j == n - 1 - m || j == 3 * n - 3 + m);
                if (m <= n - 2 && (j == c - (2 * m - 1) || j == c + (2 * m - 1)))
                    star = 1;                  
            }
            putchar(star ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
