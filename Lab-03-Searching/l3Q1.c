#include <stdio.h>
#include <stdlib.h>

// Implementing custom sort(bubble sort)
typedef struct
{
    int marks;
    int delay;
} Student;

void custom_sort(Student *s, int n)
{
    // Bubble sort implementation
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            int swapNeeded = 0; // for now, no

            // Higher marks first
            if (s[j].marks < s[j + 1].marks)
                swapNeeded = 1;

            // or else we have same marks so lower delay takes preference
            else if (s[j].marks == s[j + 1].marks && s[j].delay > s[j + 1].delay)
                swapNeeded = 1;

            if (swapNeeded)
            {
                Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }
}

// Input format: N (req # of lines), line 2 to N+1 : marks delay
int main()
{
    int N;
    scanf("%d", &N);

    Student *s = (Student *)malloc(N * sizeof(Student));
    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &s[i].marks, &s[i].delay);
    }

    custom_sort(s, N);
    printf("\n");
    // print details
    for (int i = 0; i < N; i++)
    {
        printf("%d %d\n", s[i].marks, s[i].delay);
    }

    return 0;
}

/*
//Use this if qsort is allowed. (which wasn't allowed for previous batches)
// Structure to store student data
typedef struct {
    int marks;
    int delay;
    int index;  // Original index for stability
} Student;

// Comparator function for qsort
int compare(const void *a, const void *b) {
    Student *s1 = (Student *)a;
    Student *s2 = (Student *)b;

    // First, compare by marks (descending)
    if (s1->marks != s2->marks) {
        return s2->marks - s1->marks;  // Higher marks first
    }

    // If marks are equal, compare by delay (ascending)
    if (s1->delay != s2->delay) {
        return s1->delay - s2->delay;  // Lower delay first
    }

    // If both marks and delay are equal, maintain original order
    return s1->index - s2->index;
}

int main() {
    int n;
    scanf("%d", &n);

    // Allocate memory for students
    Student *students = (Student *)malloc(n * sizeof(Student));

    // Read input
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &students[i].marks, &students[i].delay);
        students[i].index = i;  // Store original index
    }

    // Sort using qsort with custom comparator
    qsort(students, n, sizeof(Student), compare);

    // Print output
    for (int i = 0; i < n; i++) {
        printf("%d %d\n", students[i].marks, students[i].delay);
    }

    // Free allocated memory
    free(students);

    return 0;
} */