/* Write a program to arrange list of students to find out first ten toppers from a
class using Bubble sort. (refer the student database given in assignment 10)
 */
#include <stdio.h>

struct Student
{
    int roll;
    char name[30];
    float percentage;
};

int main()
{
    struct Student s[10] = {
        {101, "Amit", 85.5},
        {102, "Riya", 90.2},
        {103, "Rahul", 78.5},
        {104, "Sneha", 88.0},
        {105, "Priya", 92.5},
        {106, "Neha", 80.0},
        {107, "Karan", 95.0},
        {108, "Pooja", 89.5},
        {109, "Rohan", 76.5},
        {110, "Anita", 91.0}};

    struct Student temp;
    int i, j;
    int n = 10;
    // Bubble Sort in descending order
    for (i = 0; i < n-1; i++)// pass
    { 
        for (j = 0; j < n - 1-i; j++)// 1 pass : multiple iteration
        { 
            if (s[j].percentage < s[j + 1].percentage)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    // Display Top 10 Toppers
    printf("\n--------TOP 10 STUDENT-----\n");
    printf("\n Roll No\t Name\t Percentage\n");

    for (i = 0; i < n; i++)
    {
        printf("%d\t%s\t%.2f\n", s[i].roll, s[i].name, s[i].percentage);
    }

    return 0;
}