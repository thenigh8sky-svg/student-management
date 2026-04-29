#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student
{
    int roll;
    char name[50];
    float m1, m2, m3, total;
};

void addStudent()
{
    FILE *fp;
    struct student s;

    fp = fopen("student.txt", "ab");

    printf("Enter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Marks of 3 Subjects: ");
    scanf("%f%f%f", &s.m1, &s.m2, &s.m3);

    s.total = s.m1 + s.m2 + s.m3;

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Record Added Successfully!\n");
}

void displayStudent()
{
    FILE *fp;
    struct student s;

    fp = fopen("student.txt", "rb");

    printf("\n--- Student Records ---\n");

    while(fread(&s, sizeof(s), 1, fp))
    {
        printf("Roll No: %d\n", s.roll);
        printf("Name: %s\n", s.name);
        printf("Marks: %.2f %.2f %.2f\n", s.m1, s.m2, s.m3);
        printf("Total: %.2f\n\n", s.total);
    }

    fclose(fp);
}

void rankList()
{
    FILE *fp;
    struct student s[100], temp;
    int n = 0, i, j;

    fp = fopen("student.txt", "rb");

    while(fread(&s[n], sizeof(struct student), 1, fp))
    {
        n++;
    }

    fclose(fp);

    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(s[i].total < s[j].total)
            {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");
    for(i = 0; i < n; i++)
    {
        printf("Rank %d : %s (Roll No: %d) Total = %.2f\n",
               i + 1, s[i].name, s[i].roll, s[i].total);
    }
}

int main()
{
    int ch;

    while(1)
    {
        printf("\n1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Generate Rank List\n");
        printf("4. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: addStudent(); break;
            case 2: displayStudent(); break;
            case 3: rankList(); break;
            case 4: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
