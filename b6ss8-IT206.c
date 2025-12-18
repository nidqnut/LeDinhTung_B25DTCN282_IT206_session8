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

/**
 * T�nh GPA trung b�nh c?a l?p
 * 
 * @param students M?ng ch?a danh s�ch sinh vi�n
 * @param count S? lu?ng sinh vi�n trong danh s�ch
 * @return GPA trung b�nh (float), tr? v? 0.0 n?u danh s�ch r?ng
 * 
 * H�m n�y t�nh t?ng GPA c?a t?t c? sinh vi�n v� chia cho s? lu?ng sinh vi�n.
 * N?u danh s�ch r?ng (count = 0), h�m tr? v? 0.0.
 */
float calculateAverageGPA(struct Student students[], int count) {
    if (count == 0) {
        return 0.0;
    }
    
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;
    }
    
    return sum / count;
}

int main() {
    struct Student students[100];
    int count = 0;
    float avgGPA;
    
    // T?o 10 sinh vi�n gi? l?p v?i GPA kh�c nhau
    printf("=== TAO 10 SINH VIEN GIA LAP ===\n");
    
    students[0].id = 1;
    strcpy(students[0].name, "Nguyen Van A");
    students[0].age = 20;
    students[0].gpa = 8.5;
    
    students[1].id = 2;
    strcpy(students[1].name, "Tran Thi B");
    students[1].age = 19;
    students[1].gpa = 7.8;
    
    students[2].id = 3;
    strcpy(students[2].name, "Le Van C");
    students[2].age = 21;
    students[2].gpa = 9.2;
    
    students[3].id = 4;
    strcpy(students[3].name, "Pham Thi D");
    students[3].age = 20;
    students[3].gpa = 8.0;
    
    students[4].id = 5;
    strcpy(students[4].name, "Hoang Van E");
    students[4].age = 22;
    students[4].gpa = 7.5;
    
    students[5].id = 6;
    strcpy(students[5].name, "Vu Thi F");
    students[5].age = 19;
    students[5].gpa = 9.0;
    
    students[6].id = 7;
    strcpy(students[6].name, "Dao Van G");
    students[6].age = 21;
    students[6].gpa = 8.3;
    
    students[7].id = 8;
    strcpy(students[7].name, "Bui Thi H");
    students[7].age = 20;
    students[7].gpa = 7.2;
    
    students[8].id = 9;
    strcpy(students[8].name, "Dinh Van I");
    students[8].age = 22;
    students[8].gpa = 8.7;
    
    students[9].id = 10;
    strcpy(students[9].name, "Ngo Thi K");
    students[9].age = 19;
    students[9].gpa = 9.5;
    
    count = 10;
    
    // In danh s�ch sinh vi�n
    printStudents(students, count);
    
    // T�nh v� in GPA trung b�nh
    avgGPA = calculateAverageGPA(students, count);
    printf("GPA trung binh cua lop la: %.2f\n", avgGPA);
    
    // Test case: Danh s�ch r?ng
    printf("\n=== TEST CASE: DANH SACH RONG ===\n");
    struct Student emptyList[100];
    int emptyCount = 0;
    float emptyAvgGPA = calculateAverageGPA(emptyList, emptyCount);
    printf("GPA trung binh cua danh sach rong: %.2f\n", emptyAvgGPA);
    
    return 0;
}