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

/**
 * S?p x?p danh s�ch sinh vi�n theo GPA gi?m d?n (t? cao xu?ng th?p)
 * S? d?ng thu?t to�n Bubble Sort
 * 
 * @param students M?ng ch?a danh s�ch sinh vi�n
 * @param count S? lu?ng sinh vi�n trong danh s�ch
 * 
 * LOGIC THU?T TO�N BUBBLE SORT:
 * 1. So s�nh t?ng c?p ph?n t? li?n k? (students[i] v� students[i+1])
 * 2. N?u ph?n t? tru?c c� GPA nh? hon ph?n t? sau, d?i ch? ch�ng
 * 3. L?p l?i qu� tr�nh n�y cho d?n khi kh�ng c�n c?p n�o c?n d?i ch?
 * 4. Sau m?i v�ng l?p ngo�i, ph?n t? c� GPA nh? nh?t s? "n?i" l�n cu?i danh s�ch
 * 
 * �? ph?c t?p: O(n�) trong tru?ng h?p x?u nh?t
 * - V�ng l?p ngo�i: n-1 l?n
 * - V�ng l?p trong: n-1, n-2, ..., 1 l?n
 * 
 * Uu di?m: D? hi?u, d? implement, ?n d?nh (stable sort)
 * Nhu?c di?m: Ch?m v?i danh s�ch l?n
 */
void sortByGPA(struct Student students[], int count) {
    int i, j;
    struct Student temp;
    
    // V�ng l?p ngo�i: s? l?n duy?t qua danh s�ch
    for (i = 0; i < count - 1; i++) {
        // V�ng l?p trong: so s�nh c�c c?p ph?n t? li?n k?
        for (j = 0; j < count - 1 - i; j++) {
            // So s�nh GPA: n?u ph?n t? tru?c nh? hon ph?n t? sau, d?i ch?
            // S?p x?p gi?m d?n: ph?n t? c� GPA cao hon s? ? tru?c
            if (students[j].gpa < students[j + 1].gpa) {
                // �?i ch? hai ph?n t?
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

int main() {
    struct Student students[100];
    int count;
    
    // TEST CASE 1: GPA b?ng nhau
    printf("=== TEST CASE 1: GPA BANG NHAU ===\n");
    struct Student test1[3];
    test1[0].id = 1;
    strcpy(test1[0].name, "An");
    test1[0].age = 20;
    test1[0].gpa = 8.0;
    
    test1[1].id = 2;
    strcpy(test1[1].name, "Binh");
    test1[1].age = 21;
    test1[1].gpa = 8.0;
    
    test1[2].id = 3;
    strcpy(test1[2].name, "Chi");
    test1[2].age = 19;
    test1[2].gpa = 8.0;
    
    printf("Danh sach truoc khi sap xep:\n");
    printStudentsSimple(test1, 3);
    
    sortByGPA(test1, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test1, 3);
    
    // TEST CASE 2: GPA tang d?n s?n (c?n s?p x?p gi?m d?n)
    printf("\n=== TEST CASE 2: GPA TANG DAN SAN ===\n");
    struct Student test2[3];
    test2[0].id = 1;
    strcpy(test2[0].name, "An");
    test2[0].age = 20;
    test2[0].gpa = 7.5;
    
    test2[1].id = 2;
    strcpy(test2[1].name, "Binh");
    test2[1].age = 21;
    test2[1].gpa = 8.0;
    
    test2[2].id = 3;
    strcpy(test2[2].name, "Chi");
    test2[2].age = 19;
    test2[2].gpa = 9.0;
    
    printf("Danh sach truoc khi sap xep (tang dan):\n");
    printStudentsSimple(test2, 3);
    
    sortByGPA(test2, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test2, 3);
    
    // TEST CASE 3: GPA ng?u nhi�n
    printf("\n=== TEST CASE 3: GPA NGAU NHIEN ===\n");
    struct Student test3[3];
    test3[0].id = 1;
    strcpy(test3[0].name, "An");
    test3[0].age = 20;
    test3[0].gpa = 8.0;
    
    test3[1].id = 2;
    strcpy(test3[1].name, "Binh");
    test3[1].age = 21;
    test3[1].gpa = 7.5;
    
    test3[2].id = 3;
    strcpy(test3[2].name, "Chi");
    test3[2].age = 19;
    test3[2].gpa = 9.0;
    
    printf("Danh sach truoc khi sap xep (ngau nhien):\n");
    printStudentsSimple(test3, 3);
    
    sortByGPA(test3, 3);
    printf("Danh sach sau khi sap xep:\n");
    printStudentsSimple(test3, 3);
    
    return 0;
}