/* Programmer: Abdul Hayee Kamboh
Program: 3D FAST Fourier transform (FFT)
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979
void fft1D(float *real, float *imag, int N)
{
    int i, j, bit, len, k;
    float tmp, ur, ui, vr, vi;
    double angle, wr, wi;

    j = 0; // Bit-reversal permutation
    for (i = 1; i < N; i++)
    {
        bit = N >> 1;
        while (j & bit)
        {
            j = j ^ bit;   
            bit = bit >> 1; // Shift to next bit
        }
        j = j ^ bit;        // Set target bit

        if (i < j) // Swap elements once when i < j
        {
            tmp = real[i]; real[i] = real[j]; real[j] = tmp;
            tmp = imag[i]; imag[i] = imag[j]; imag[j] = tmp;
        }
    }
    
    for (len = 2; len <= N; len = len * 2)
    {
        angle = -2.0 * PI / len; // Base rotation angle

        for (i = 0; i < N; i = i + len)
        {
            for (k = 0; k < len / 2; k++)
            {
                wr = cos(angle * k);
                wi = sin(angle * k);

                ur = real[i + k]; // Half-Even element
                ui = imag[i + k];

                vr = real[i + k + len / 2] * wr - imag[i + k + len / 2] * wi;
                vi = real[i + k + len / 2] * wi + imag[i + k + len / 2] * wr;

                real[i + k] = ur + vr;
                imag[i + k] = ui + vi;
                real[i + k + len / 2] = ur - vr;
                imag[i + k + len / 2] = ui - vi;
            }
        }
    }
}

void fft2D(float **real_sheet, float **imag_sheet, int N)
{
    int i, j;

    float *colReal = (float *)malloc(N * sizeof(float));
    float *colImag = (float *)malloc(N * sizeof(float));
    
    for (i = 0; i < N; i++) // Apply 1D FFT along all rows
    {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    for (j = 0; j < N; j++) // Along Column
    {
        for (i = 0; i < N; i++)
        {
            colReal[i] = real_sheet[i][j];
            colImag[i] = imag_sheet[i][j];
        }

        fft1D(colReal, colImag, N); // Transform column

        for (i = 0; i < N; i++)
        {
            real_sheet[i][j] = colReal[i];
            imag_sheet[i][j] = colImag[i];
        }
    }

    free(colReal);
    free(colImag);
}

float ***allocVolume(int N, float **blockOut)
{
    int z, y;
    float *block = (float *)calloc(N * N * N, sizeof(float)); // Flat zero-initialized block
    float ***sheets = (float ***)malloc(N * sizeof(float **)); // Sheet pointers (z-axis)

    for (z = 0; z < N; z++)
    {
        sheets[z] = (float **)malloc(N * sizeof(float *)); // Row pointers (y-axis)
        for (y = 0; y < N; y++)
        {
            sheets[z][y] = &block[z * N * N + y * N]; // Map row offset in flat block
        }
    }

    *blockOut = block; // Return base block pointer
    return sheets;
}

void freeVolume(float ***sheets, float *block, int N)
{
    int z;
    for (z = 0; z < N; z++)
    {
        free(sheets[z]); // Free row pointers per sheet
    }
    free(sheets); // Free sheet pointers
    free(block);  // Free flat data block
}

int main() 
{
    int x, y, z;

    FILE *fp = fopen("Input.txt", "r"); // Open input file
    if (fp == NULL) 
    {
        printf("Error: could not open Input.txt\n");
        return 1;
    }

    int N;
    fscanf(fp, "%d", &N); // Read grid dimension N

    if (N < 2 || (N & (N - 1)) != 0)
    {
        printf("Error: N must be a power of 2.\n");
        fclose(fp);
        return 1;
    }

    float *realBlock, *imagBlock;   // Flat blocks for original volume
    float *tRealBlock, *tImagBlock; // Flat blocks for transposed volume

    float ***real = allocVolume(N, &realBlock); // Allocate original and transposed 3D volumes
    float ***imag = allocVolume(N, &imagBlock);
    float ***tReal = allocVolume(N, &tRealBlock);
    float ***tImag = allocVolume(N, &tImagBlock);

    for (z = 0; z < N; z++) 
    {
        for (y = 0; y < N; y++) 
        {
            for (x = 0; x < N; x++)     fscanf(fp, "%f", &real[z][y][x]);
        }
    }
    fclose(fp); // Close input file
    
    for (z = 0; z < N; z++)     fft2D(real[z], imag[z], N);
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                tReal[z][y][x] = real[x][y][z];
                tImag[z][y][x] = imag[x][y][z];
            }
        }
    }

    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) fft1D(tReal[z][y], tImag[z][y], N);
    }
    
    float magnitude;
    printf("Magnitude of the frequency spectrum, slice z = 0:\n");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            magnitude = sqrt(tReal[0][y][x] * tReal[0][y][x] + tImag[0][y][x] * tImag[0][y][x]);
            printf("%-9.4f ", magnitude);
        }
        printf("\n");
    }

    freeVolume(real, realBlock, N);   // Free allocated memory
    freeVolume(imag, imagBlock, N);
    freeVolume(tReal, tRealBlock, N);
    freeVolume(tImag, tImagBlock, N);
    return 0;
}
