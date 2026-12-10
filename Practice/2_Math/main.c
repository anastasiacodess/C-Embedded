/*
 * Practical work "Mathematical calculations", variant 8
 *
 *   z1 = cos^4(x) + sin^2(y) + 1/4 * sin^2(2x) - 1
 *   z2 = sin(x + y) * sin(x - y)
 *
 * The user enters x and y (radians), the program prints z1 and z2.
 */
#include <stdio.h>
#include <math.h>

static double calc_z1(double x, double y)
{
    double c = cos(x);
    double s_y = sin(y);
    double s_2x = sin(2.0 * x);
    return c * c * c * c + s_y * s_y + 0.25 * s_2x * s_2x - 1.0;
}

static double calc_z2(double x, double y)
{
    return sin(x + y) * sin(x - y);
}

static void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

int main(void)
{
    double x, y;
    char again = 'y';

    printf("Variant 8\n");
    printf("z1 = cos^4(x) + sin^2(y) + 1/4 * sin^2(2x) - 1\n");
    printf("z2 = sin(x + y) * sin(x - y)\n\n");

    while (again == 'y' || again == 'Y')
    {
        printf("Enter x (radians): ");
        while (scanf("%lf", &x) != 1) { clear_input(); printf("Not a number, enter x again: "); }
        printf("Enter y (radians): ");
        while (scanf("%lf", &y) != 1) { clear_input(); printf("Not a number, enter y again: "); }
        clear_input();

        double z1 = calc_z1(x, y);
        double z2 = calc_z2(x, y);
        printf("z1 = %.6f\n", z1);
        printf("z2 = %.6f\n", z2);

        printf("\nCalculate again? (y/n): ");
        again = (char)getchar();
        if (again != '\n') clear_input();
        printf("\n");
    }
    return 0;
}
