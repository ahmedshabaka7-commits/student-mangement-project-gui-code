#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define COURSE_LEN 50
#define UNI_LEN 10

#define FILE_ALL  "StudentData.csv"
#define FILE_BUE  "BUE.txt"
#define FILE_AAST "AAST.txt"

typedef struct {
    char uni[UNI_LEN];
    int id;
    char name[NAME_LEN];
    float gpa;
    char course[COURSE_LEN];
} Student;

/* ---------- FUNCTIONS ---------- */

long getFileSizeBytes(char fileName[])
{
    FILE* f = fopen(fileName, "r");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);
    return size;
}

int countStudentsInFile(char fileName[])
{
    FILE* f = fopen(fileName, "r");
    int count = 0, id;
    char name[50], course[50];
    float gpa;

    if (!f) return 0;
    while (fscanf(f, "%d %s %f %s", &id, name, &gpa, course) == 4)
        count++;
    fclose(f);
    return count;
}

void addToUniFile(char fileName[], Student s)
{
    FILE* f = fopen(fileName, "a");
    if (!f) return;
    fprintf(f, "%d %s %.2f %s\n", s.id, s.name, s.gpa, s.course);
    fclose(f);
}

void addToCSV(Student s)
{
    FILE* f = fopen(FILE_ALL, "a");
    if (!f) return;
    fprintf(f, "%s %d %s %.2f %s\n",
            s.uni, s.id, s.name, s.gpa, s.course);
    fclose(f);
}

int loadCSV(Student* students, int max)
{
    FILE* f = fopen(FILE_ALL, "r");
    int count = 0;

    if (!f) return 0;

    while (count < max &&
           fscanf(f, "%s %d %s %f %s",
                  students[count].uni,
                  &students[count].id,
                  students[count].name,
                  &students[count].gpa,
                  students[count].course) == 5)
    {
        count++;
    }
    fclose(f);
    return count;
}

void displayOne(Student s)
{
    printf("University: %s\n", s.uni);
    printf("ID: %d\n", s.id);
    printf("Name: %s\n", s.name);
    printf("GPA: %.2f\n", s.gpa);
    printf("Course: %s\n\n", s.course);
}

void addStudent()
{
    Student s;
    int choice;

    printf("1) BUE\n2) AAST\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) strcpy(s.uni, "BUE");
    else strcpy(s.uni, "AAST");

    printf("ID: ");
    scanf("%d", &s.id);
    printf("Name: ");
    scanf("%s", s.name);
    printf("GPA: ");
    scanf("%f", &s.gpa);
    printf("Course: ");
    scanf("%s", s.course);

    addToUniFile(choice == 1 ? FILE_BUE : FILE_AAST, s);
    addToCSV(s);
}

void displayStudents()
{
    Student s[200];
    int count = loadCSV(s, 200);
    for (int i = 0; i < count; i++)
        displayOne(s[i]);
}

void searchGPA()
{
    Student s[200];
    float gpa;
    int count = loadCSV(s, 200);

    printf("Enter GPA: ");
    scanf("%f", &gpa);

    for (int i = 0; i < count; i++)
        if (s[i].gpa == gpa)
            displayOne(s[i]);
}

void fileSizes()
{
    printf("BUE.txt: %ld bytes\n", getFileSizeBytes(FILE_BUE));
    printf("AAST.txt: %ld bytes\n", getFileSizeBytes(FILE_AAST));
    printf("CSV: %ld bytes\n", getFileSizeBytes(FILE_ALL));
}

void maxMin()
{
    Student s[200];
    int count = loadCSV(s, 200);
    float max = s[0].gpa, min = s[0].gpa;

    for (int i = 1; i < count; i++) {
        if (s[i].gpa > max) max = s[i].gpa;
        if (s[i].gpa < min) min = s[i].gpa;
    }

    printf("Max GPA: %.2f\n", max);
    printf("Min GPA: %.2f\n", min);
}

/* ---------- MAIN ---------- */

int main(int argc, char* argv[])
{
    int choice;

    if (argc < 2) {
        printf("Run from GUI only.\n");
        return 0;
    }

    choice = atoi(argv[1]);

    switch (choice)
    {
    case 1: addStudent(); break;
    case 2: displayStudents(); break;
    case 3: searchGPA(); break;
    case 4: fileSizes(); break;
    case 5: maxMin(); break;
    default: printf("Exit\n");
    }

    system("pause");
    return 0;
  } 
