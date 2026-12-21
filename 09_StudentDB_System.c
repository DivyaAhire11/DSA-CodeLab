/* Develop a Student Database System. Database contains different fields of
student like Roll No, Name and percentage. Search a particular student
according to roll number using binary search. Compare with linear search and
analyze performance. */

#include <stdio.h>

struct Student
{
    int roll;
    char name[30];
    float percentage;
};

int main()
{
    struct Student s[5] = {
        {104, "Sneha", 88.0},
        {101, "Amit", 85.5},
        {105, "Priya", 92.5},
        {102, "Riya", 90.2},
        {103, "Rahul", 78.5}};

    int key, i, low = 0, high = 4, mid;
    int found = 0, cnt1 = 0, cnt2 = 0;

    printf("Enter Roll Number to Search:");
    scanf("%d", &key);

    // Linear Search
    for (i = 0; i < 5; i++)
    {
        cnt1++;
        if (s[i].roll == key)
        {
            found = 1;
            break;
        }
    }
    if (found)
    {
        printf("\n---LINEAR SEARCH : Student Found---");
        printf("\n Name : %s", s[i].name);
        printf("\n Percentage : %f", s[i].percentage);
    }
    else
    {
        printf("\n LINEAR SEARCH : Student not Found!!");
    }

    // Binary Search

    // Sorting students according to Roll Number
    int j;
    struct Student temp;

    for (i = 0; i < 5; i++){
        for (j = 0; j < 4 - i; j++){
            if (s[j].roll > s[j + 1].roll){
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    found = 0;
    while (low <= high)
    {
        mid = (low + high) / 2;
        cnt2++;

        if (s[mid].roll == key)
        {
            found = 1;
            break;
        }
        else if (key < s[mid].roll)
        {
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    if (found)
    {
        printf("\n\n---BINARY SEARCH : Student Found-----");
        printf("\n Name : %s", s[mid].name);
        printf("\n Percentage : %f", s[mid].percentage);
    }
    else
    {
        printf("\nBINARY SEARCH : Student Not Found!!");
    }

    printf("\n\n Linear Search Comparison : %d", cnt1);
    printf("\n Binary Search Comparisons : %d", cnt2);

    return 0;
}