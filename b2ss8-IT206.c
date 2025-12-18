#include <stdio.h>
#include <string.h>

// �?nh nghia struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// H�m in danh s�ch sinh vi�n du?i d?ng b?ng
void printStudents(struct Student students[], int count) {
    printf("ID   Name   Age   GPA\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-4d %-6s %-4d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

// H�m nh?p sinh vi�n t? b�n ph�m
void inputStudents(struct Student students[], int *count) {
    int n = 0;
    
    // Nh?p t?i da 5 sinh vi�n
    while (n < 5) {
        if (scanf("%d %s %d %f", 
                  &students[n].id,
                  students[n].name,
                  &students[n].age,
                  &students[n].gpa) == 4) {
            n++;
        } else {
            break; // D?ng n?u kh�ng d?c du?c d? li?u h?p l?
        }
    }
    
    *count = n;
}

int main() {
    struct Student students[5];
    int count = 0;
    
    // Nh?p sinh vi�n t? b�n ph�m
    inputStudents(students, &count);
    
    // In danh s�ch sinh vi�n
    printStudents(students, count);
    
    return 0;
}