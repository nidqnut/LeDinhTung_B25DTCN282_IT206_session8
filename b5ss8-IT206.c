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
    printf("\n");
    printf("+----+----------------------+-----+-------+\n");
    printf("| ID | Name                 | Age |  GPA  |\n");
    printf("+----+----------------------+-----+-------+\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-20s | %-3d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    printf("+----+----------------------+-----+-------+\n");
    printf("\n");
}

// H�m luu danh s�ch sinh vi�n v�o file
void saveToFile(struct Student students[], int count) {
    FILE *file = fopen("students.txt", "w");
    
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi header
    fprintf(file, "ID   Name   Age   GPA\n");
    
    // Ghi t?ng sinh vi�n
    for (int i = 0; i < count; i++) {
        fprintf(file, "%-4d %-6s %-4d %.1f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    fclose(file);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

// H�m d?c danh s�ch sinh vi�n t? file
int loadFromFile(struct Student students[], int maxCount) {
    FILE *file = fopen("students.txt", "r");
    
    if (file == NULL) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }
    
    char line[200];
    int count = 0;
    
    // B? qua d�ng header
    if (fgets(line, sizeof(line), file) != NULL) {
        // �?c d�ng header nhung kh�ng x? l�
    }
    
    // �?c t?ng d�ng d? li?u
    while (count < maxCount && fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, "%d %s %d %f", 
                   &students[count].id,
                   students[count].name,
                   &students[count].age,
                   &students[count].gpa) == 4) {
            count++;
        }
    }
    
    fclose(file);
    return count;
}

// H�m in danh s�ch sinh vi�n theo d?nh d?ng don gi?n
void printStudentsSimple(struct Student students[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
}

/**
 * T�m ki?m sinh vi�n theo ID trong danh s�ch
 * 
 * @param students M?ng ch?a danh s�ch sinh vi�n
 * @param count S? lu?ng sinh vi�n trong danh s�ch
 * @param id ID c?a sinh vi�n c?n t�m
 * @return Con tr? d?n struct Student n?u t�m th?y, NULL n?u kh�ng t�m th?y ho?c ID kh�ng h?p l?
 * 
 * H�m n�y s? t�m ki?m sinh vi�n c� ID tr�ng kh?p trong danh s�ch.
 * N?u ID l� s? �m, h�m s? tr? v? NULL ngay l?p t?c.
 * N?u kh�ng t�m th?y sinh vi�n v?i ID tuong ?ng, h�m tr? v? NULL.
 */
struct Student* searchStudentByID(struct Student students[], int count, int id) {
    // Ki?m tra ID kh�ng h?p l? (s? �m)
    if (id < 0) {
        return NULL;
    }
    
    // T�m ki?m trong danh s�ch
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    
    // Kh�ng t�m th?y
    return NULL;
}

int main() {
    struct Student students[100];
    int count;
    int searchID;
    struct Student *found;
    
    // �?c danh s�ch t? file
    count = loadFromFile(students, 100);
    
    // In danh s�ch d?c t? file
    printf("Danh sach doc tu file:\n");
    printStudentsSimple(students, count);
    
    // Nh?p ID c?n t�m
    printf("\nNhap ID can tim: ");
    scanf("%d", &searchID);
    
    // T�m ki?m sinh vi�n
    found = searchStudentByID(students, count, searchID);
    
    // In k?t qu?
    printf("\nKet qua tim kiem:\n");
    if (found != NULL) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        if (searchID < 0) {
            printf("ID khong hop le (ID am)!\n");
        } else {
            printf("Khong tim thay sinh vien co ID: %d\n", searchID);
        }
    }
    
    // Test case 1: ID t?n t?i
    printf("\n=== TEST CASE 1: ID ton tai ===\n");
    found = searchStudentByID(students, count, 1);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Khong tim thay!\n");
    }
    
    // Test case 2: ID kh�ng t?n t?i
    printf("\n=== TEST CASE 2: ID khong ton tai ===\n");
    found = searchStudentByID(students, count, 999);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("Khong tim thay sinh vien co ID: 999\n");
    }
    
    // Test case 3: ID �m
    printf("\n=== TEST CASE 3: ID am ===\n");
    found = searchStudentByID(students, count, -1);
    if (found != NULL) {
        printf("Tim thay: ID: %d, Name: %s, Age: %d, GPA: %.1f\n", 
               found->id, found->name, found->age, found->gpa);
    } else {
        printf("ID khong hop le (ID am: -1)!\n");
    }
    
    return 0;
}