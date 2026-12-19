// Question 1: Student merit system
/* Description:
Define a structure Student with fields: ID(int), Name(string), and Marks(float array of 3 subjects).
Write a program to:
1. Read details for N students.
2. Calculate the Average for each student.
3. Print a "Merit List" of students who scored above 75% average.
4. Identify and print the details of the Topper (Highest Average). */

#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Required for malloc and free

struct Student
{
    int ID;
    char Name[50];
    float Marks[3];
};

void readStudDetails(struct Student *s, int n)
{
    for (int i = 0; i < n; i++)
    {
        scanf("%d %s %f %f %f", &s[i].ID, s[i].Name, &s[i].Marks[0], &s[i].Marks[1], &s[i].Marks[2]);
    }
    printf("Read student details.\n");
}

float calculateAvg(struct Student s)
{
    return (s.Marks[0] + s.Marks[1] + s.Marks[2]) / 3.0f;
}

void meritList_topper(struct Student *s, int n)
{
    int topperIdx = -1;
    float highestAvg = -1.0;

    printf("Merit List:\n");
    for (int i = 0; i < n; i++)
    {
        float avg = calculateAvg(s[i]);
        if (avg > 75.0)
        {
            printf("%d %s (Average: %.2f)\n", s[i].ID, s[i].Name, avg);
        }

        if (avg > highestAvg)
        {
            highestAvg = avg;
            topperIdx = i;
        }
    }

    if (topperIdx != -1)
        printf("Topper: %s\n", s[topperIdx].Name);
    else
        printf("(No Output)\n");
}

int main()
{
    int n;
    scanf("%d", &n);

    // Allocate memory on the 'Heap' instead of the 'Stack'
    struct Student *stud = (struct Student *)malloc(n * sizeof(struct Student));

    if (stud == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    readStudDetails(stud, n);
    meritList_topper(stud, n);

    // Always free memory you allocated with malloc
    free(stud);

    return 0;
}