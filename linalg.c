/* SIDALI LAIOURATE, group N 01*/

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

void help(void);
void read_size(char name, int *size);
void read_vector(double x[], int n);
double dot(double x[], double y[], int n);
double norm(double x[], int n);
void read_matrix(int r, int c, double a[r][c]);
void write_matrix(int r, int c, double a[r][c]);
void multiply(int r, int k, int c, double a[r][k], double b[k][c], double p[r][c]);
void copy_matrix(int r, int c, double a[r][c], double b[r][c]);
void exchange_rows(int r, int c, double a[r][c], int i, int j);
void scale_row(int r, int c, double a[r][c], int i, double m);
void add_row(int r, int c, double a[r][c], int i, int j, double m);
int pivot_row(int r, int c, double a[r][c], int p, int j);
void ref(int r, int c, double a[r][c], int *swaps, int *rank);
void rref(int r, int c, double a[r][c], int *rank);
double det(int n, double a[n][n]);
void inverse(int n, double a[n][n], double b[n][n], bool *invertible);

int main(void)
{
   int operation;

help();

printf("Operation: ");
scanf("%d", &operation);

while (operation != 0)
{
    switch (operation)
    {
        case 1:
        {
            int n;

            read_size('n', &n);
            double x[n], y[n];
            printf("Vector x:\n");
            read_vector(x, n);

            printf("Vector y:\n");
            read_vector(y, n);

            printf("x . y = %.4f\n", dot(x, y, n));
            printf("|x| = %.4f\n", norm(x, n));
            printf("|y| = %.4f\n", norm(y, n));

            break;
        }

        case 2:
        {
            int r, k, c;

            read_size('r', &r);
            read_size('k', &k);
            read_size('c', &c);

            double a[r][k];
            double b[k][c];
            double p[r][c];

            printf("Matrix A:\n");
            read_matrix(r, k, a);

            printf("Matrix B:\n");
            read_matrix(k, c, b);

            multiply(r, k, c, a, b, p);

            printf("AB =\n");
            write_matrix(r, c, p);

            break;
        }

        case 3:
        {
            int n, rank, swaps;
            
            read_size('n', &n);
            double a[n][n];
            double temp[n][n];
            double b[n][n];
            double p[n][n];
            bool invertible;
            printf("Matrix A:\n");
            read_matrix(n, n, a);

            copy_matrix(n, n, a, temp);
            ref(n, n, temp, &swaps, &rank);

            printf("Rank: %d\n", rank);
            printf("Determinant: %.4f\n", det(n, a));

            inverse(n, a, b, &invertible);

            if (invertible)
            {
                printf("Inverse:\n");
                write_matrix(n, n, b);

                multiply(n, n, n, a, b, p);

                printf("A times its inverse:\n");
                write_matrix(n, n, p);
            }
            else
            {
                printf("Not invertible\n");
            }

            break;
        }

        case 4:
        {
            help();
            break;
        }

        default:
        {
            printf("Unknown operation\n");
            break;
        }
    }

    printf("Operation: ");
    scanf("%d", &operation);
}

printf("End\n");

return 0;
}

/* help
   Result: displays the help menu, one operation on each line. */
void help(void)
{
   printf("1: Dot product and norms of two vectors\n");
printf("2: Product of two matrices\n");
printf("3: Rank, determinant, and inverse of a square matrix\n");
printf("4: Help\n");
printf("0: Stop\n");
}

/* read_size
   Parameters: the name of a size, the character name, and *size, the
   variable of the caller that receives the size.
   Result: displays the name followed by " (at least 1): ", such as
   "n (at least 1): ", then reads the size, again until it is at least 1,
   and stores it in *size. */
void read_size(char name, int *size)
{
   printf("%c (at least 1): ", name);

scanf("%d", size);

while (*size < 1)
{
    scanf("%d", size);
}
}

/* read_vector
   Parameters: a vector x and its number n of components.
   Result: reads the n components and stores them in x. */
void read_vector(double x[], int n)
{
int i;

for (i = 0; i < n; i++)
{
    printf("Component %d: ", i);
    scanf("%lf", &x[i]);
}
}

/* dot
   Parameters: two vectors x and y with n components.
   Return value: the dot product, the sum of x[i] * y[i] for i from 0 to
   n - 1. */
double dot(double x[], double y[], int n)
{
   int i;
double result = 0;

for (i = 0; i < n; i++)
{
    result = result + x[i] * y[i];
}

return result;
}

/* norm
   Parameters: a vector x with n components.
   Return value: the norm of x, the square root of x . x. */
double norm(double x[], int n)
{
   return sqrt(dot(x, x, n));
}

/* read_matrix
   Parameters: the numbers r of rows and c of columns, and a matrix a.
   Result: reads the elements of a, the c elements of each row on one
   line. */
void read_matrix(int r, int c, double a[r][c])
{
    int i, j;

for (i = 0; i < r; i++)
{
    for (j = 0; j < c; j++)
    {
        scanf("%lf", &a[i][j]);
    }
}
}

/* write_matrix
   Parameters: the numbers r of rows and c of columns, and a matrix a.
   Result: displays the elements of a, one row on each line, each element
   with 4 decimals in 10 characters; an element x with |x| < 1e-9 is
   displayed as 0. */
void write_matrix(int r, int c, double a[r][c])
{
   int i, j;
double x;

for (i = 0; i < r; i++)
{
    for (j = 0; j < c; j++)
    {
        x = a[i][j];

        if (fabs(x) < 1e-9)
        {
            x = 0;
        }

        printf("%10.4f", x);
    }

    printf("\n");
}
}

/* multiply
   Parameters: the sizes r, k, and c, a matrix a with r rows and k columns,
   a matrix b with k rows and c columns, and a matrix p with r rows and c
   columns.
   Result: stores the product of a and b in p, with p[i][j] the sum of
   a[i][l] * b[l][j] for l from 0 to k - 1. */
void multiply(int r, int k, int c, double a[r][k], double b[k][c], double p[r][c])
{
   int i, j, t;

for (i = 0; i < r; i++)
{
    for (j = 0; j < c; j++)
    {
        p[i][j] = 0;

        for (t = 0; t < k; t++)
        {
            p[i][j] += a[i][t] * b[t][j];
        }
    }
}
}

/* copy_matrix
   Parameters: the numbers r of rows and c of columns, and two matrices a
   and b.
   Result: copies each element of a into the same element of b. */
void copy_matrix(int r, int c, double a[r][c], double b[r][c])
{
   int i, j;

for (i = 0; i < r; i++)
{
    for (j = 0; j < c; j++)
    {
        b[i][j] = a[i][j];
    }
}
}

/* exchange_rows
   Parameters: the sizes r and c, a matrix a, and two rows i and j.
   Result: exchanges the rows i and j of a. */
void exchange_rows(int r, int c, double a[r][c], int i, int j)
{
    int k;
double temp;

for (k = 0; k < c; k++)
{
    temp = a[i][k];
    a[i][k] = a[j][k];
    a[j][k] = temp;
}
}

/* scale_row
   Parameters: the sizes r and c, a matrix a, a row i, and a real number m.
   Result: multiplies each element of the row i by m. */
void scale_row(int r, int c, double a[r][c], int i, double m)
{
    int j;

for (j = 0; j < c; j++)
{
    a[i][j] = m * a[i][j];
}
}

/* add_row
   Parameters: the sizes r and c, a matrix a, two rows i and j, and a real
   number m.
   Result: adds m times the row j to the row i. */
void add_row(int r, int c, double a[r][c], int i, int j, double m)
{
   int k;

for (k = 0; k < c; k++)
{
    a[i][k] = a[i][k] + m * a[j][k];
}
}

/* pivot_row
   Parameters: the sizes r and c, a matrix a, a row p, and a column j.
   Return value: the first row i >= p with the greatest |a[i][j]|, or -1
   when every |a[i][j]| with i >= p is less than 1e-9. */
int pivot_row(int r, int c, double a[r][c], int p, int j)
{
    int i;
int best;
double max_value;

best = -1;
max_value = 1e-9;

for (i = p; i < r; i++)
{
    if (fabs(a[i][j]) > max_value)
    {
        max_value = fabs(a[i][j]);
        best = i;
    }
}

return best;
}

/* ref
   Parameters: the sizes r and c, a matrix a, and two integers passed by
   reference.
   Result: brings a to row echelon form by Gaussian elimination with partial
   pivoting, stores the number of row exchanges in *swaps, and the number of
   pivots, the rank, in *rank. */
void ref(int r, int c, double a[r][c], int *swaps, int *rank)
{
    int i, j, p, q;
double m;

*swaps = 0;
*rank = 0;
p = 0;

for (j = 0; j < c && p < r; j++)
{
    q = pivot_row(r, c, a, p, j);

    if (q != -1)
    {
        if (q != p)
        {
           exchange_rows(r, c, a, p, q);
            (*swaps)++;
        }

        for (i = p + 1; i < r; i++)
        {
            m = -a[i][j] / a[p][j];
           add_row(r, c, a, i, p, m);
        }

        p++;
    }
}

*rank = p;
}

/* rref
   Parameters: the sizes r and c, a matrix a, and an integer passed by
   reference.
   Result: brings a to reduced row echelon form and stores its rank in
   *rank. */
void rref(int r, int c, double a[r][c], int *rank)
{
    int i, j, k;
    int swaps, p;
    int rank_value;
    double pivot;

    ref(r, c, a, &swaps, &rank_value);

    *rank = rank_value;

    for (i = rank_value - 1; i >= 0; i--)
    {
        p = -1;

        for (j = 0; j < c; j++)
        {
            if (fabs(a[i][j]) > 1e-9)
            {
                p = j;
                break;
            }
        }

        if (p != -1)
        {
            pivot = a[i][p];

            scale_row(r, c, a, i, 1.0 / pivot);

            for (k = 0; k < i; k++)
            {
                add_row(r, c, a, k, i, -a[k][p]);
            }
        }
    }
}
/* det
   Parameters: the size n and a square matrix a.
   Return value: the determinant of a, computed on a copy of a, which is not
   changed: (-1) to the power of the number of row exchanges, times the
   product of the diagonal of the row echelon form; a determinant d with
   |d| < 1e-9 is returned as 0. */
double det(int n, double a[n][n])
{
    int i, swaps, rank;
double b[n][n];
double result;

copy_matrix(n, n, a, b);
ref(n, n, b, &swaps, &rank);

if (rank < n)
{
    return 0;
}

result = 1;

for (i = 0; i < n; i++)
{
    result *= b[i][i];
}

if (swaps % 2 != 0)
{
    result = -result;
}

if (fabs(result) < 1e-9)
{
    result = 0;
}

return result;
}

/* inverse
   Parameters: the size n, two square matrices a and b, and a boolean passed
   by reference.
   Result: brings [a | I] to reduced row echelon form; when its left half is
   I, stores the right half, the inverse of a, in b and true in
   *invertible, and false otherwise. */
void inverse(int n, double a[n][n], double b[n][n], bool *invertible)
{
   int i, j, rank;
double aug[n][2 * n];

for (i = 0; i < n; i++)
{
    for (j = 0; j < n; j++)
    {
        aug[i][j] = a[i][j];

        if (i == j)
        {
            aug[i][n + j] = 1;
        }
        else
        {
            aug[i][n + j] = 0;
        }
    }
}

rref(n, 2 * n, aug, &rank);

if (rank < n)
{
    *invertible = false;
    return;
}

*invertible = true;

for (i = 0; i < n; i++)
{
    for (j = 0; j < n; j++)
    {
        if (fabs(aug[i][j] - (i == j ? 1.0 : 0.0)) > 1e-9)
        {
            *invertible = false;
            return;
        }
    }
}
for (i = 0; i < n; i++)
{
    for (j = 0; j < n; j++)
    {
        b[i][j] = aug[i][n + j];
    }
}
}