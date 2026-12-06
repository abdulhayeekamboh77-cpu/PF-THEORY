/* Programmer: Abdul Hayee Kamboh
Program: 3D FAST Fourier transform (FFT)
Roll No: 26K-0026
Section: BSAI-1A */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979
// Compute in-place 1D FFT using iterative Cooley-Tukey algorithm
void fft1D(float *real, float *imag, int N)
{
    int i, j, bit, len, k;
    float tmp, ur, ui, vr, vi;
    double angle, wr, wi;

    // Bit-reversal permutation
    j = 0;
    for (i = 1; i < N; i++)
    {
        bit = N >> 1;
        while (j & bit)
        {
            j = j ^ bit;    // Clear set bit
            bit = bit >> 1; // Shift to next bit
        }
        j = j ^ bit;        // Set target bit

        // Swap elements once when i < j
        if (i < j)
        {
            tmp = real[i]; real[i] = real[j]; real[j] = tmp;
            tmp = imag[i]; imag[i] = imag[j]; imag[j] = tmp;
        }
    }

    // Iterative butterfly merging across sub-transform lengths
    for (len = 2; len <= N; len = len * 2)
    {
        angle = -2.0 * PI / len; // Base rotation angle

        for (i = 0; i < N; i = i + len)
        {
            for (k = 0; k < len / 2; k++)
            {
                // Compute twiddle factor
                wr = cos(angle * k);
                wi = sin(angle * k);

                // Even-half element
                ur = real[i + k];
                ui = imag[i + k];

                // Odd-half element multiplied by twiddle factor
                vr = real[i + k + len / 2] * wr - imag[i + k + len / 2] * wi;
                vi = real[i + k + len / 2] * wi + imag[i + k + len / 2] * wr;

                // Combine butterfly pair
                real[i + k] = ur + vr;
                imag[i + k] = ui + vi;
                real[i + k + len / 2] = ur - vr;
                imag[i + k + len / 2] = ui - vi;
            }
        }
    }
}

// Compute 2D FFT on an N x N sheet via row-column decomposition
void fft2D(float **real_sheet, float **imag_sheet, int N)
{
    int i, j;

    // Allocate temporary column buffers
    float *colReal = (float *)malloc(N * sizeof(float));
    float *colImag = (float *)malloc(N * sizeof(float));

    // Apply 1D FFT along all rows
    for (i = 0; i < N; i++)
    {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    // Apply 1D FFT along all columns
    for (j = 0; j < N; j++)
    {
        // Copy column into temporary buffer
        for (i = 0; i < N; i++)
        {
            colReal[i] = real_sheet[i][j];
            colImag[i] = imag_sheet[i][j];
        }

        fft1D(colReal, colImag, N); // Transform column

        // Write transformed column back to sheet
        for (i = 0; i < N; i++)
        {
            real_sheet[i][j] = colReal[i];
            imag_sheet[i][j] = colImag[i];
        }
    }

    // Free temporary column buffers
    free(colReal);
    free(colImag);
}

// Allocate contiguous 3D block and map 3D pointer hierarchy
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

// Free 3D pointer tables and underlying flat block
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

int main() {
    int x, y, z;

    // Open input file
    FILE *fp = fopen("grid3d.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open grid3d.txt\n");
        return 1;
    }

    int N;
    fscanf(fp, "%d", &N); // Read grid dimension N

    // Validate that N is a power of 2
    if (N < 2 || (N & (N - 1)) != 0)
    {
        printf("Error: N must be a power of 2.\n");
        fclose(fp);
        return 1;
    }

    float *realBlock, *imagBlock;   // Flat blocks for original volume
    float *tRealBlock, *tImagBlock; // Flat blocks for transposed volume

    // Allocate original and transposed 3D volumes
    float ***real = allocVolume(N, &realBlock);
    float ***imag = allocVolume(N, &imagBlock);
    float ***tReal = allocVolume(N, &tRealBlock);
    float ***tImag = allocVolume(N, &tImagBlock);

    // Read spatial values into real volume
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++)     fscanf(fp, "%f", &real[z][y][x]);
        }
    }
    fclose(fp); // Close input file

    // Stage 1: Apply 2D FFT to each xy-sheet
    for (z = 0; z < N; z++)     fft2D(real[z], imag[z], N);

    // Stage 2: Transpose volume (swap x and z axes)
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) {
            for (x = 0; x < N; x++) {
                tReal[z][y][x] = real[x][y][z];
                tImag[z][y][x] = imag[x][y][z];
            }
        }
    }

    // Stage 3: Apply 1D FFT along transposed rows (original z-axis)
    for (z = 0; z < N; z++) {
        for (y = 0; y < N; y++) fft1D(tReal[z][y], tImag[z][y], N);
    }

    // Print frequency magnitude spectrum at slice z = 0
    float magnitude;
    printf("Magnitude of the frequency spectrum, slice z = 0:\n");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            magnitude = sqrt(tReal[0][y][x] * tReal[0][y][x] + tImag[0][y][x] * tImag[0][y][x]);
            printf("%-9.4f ", magnitude);
        }
        printf("\n");
    }

    // Free all allocated memory
    freeVolume(real, realBlock, N);
    freeVolume(imag, imagBlock, N);
    freeVolume(tReal, tRealBlock, N);
    freeVolume(tImag, tImagBlock, N);
    return 0;
}
