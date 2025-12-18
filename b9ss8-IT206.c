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

/**
 * �?c danh s�ch sinh vi�n t? file v?i t�n file do ngu?i d�ng ch? d?nh
 * 
 * @param filename T�n file c?n d?c (v� d?: "classA.txt", "classB.txt")
 * @param students M?ng d? luu danh s�ch sinh vi�n d?c du?c
 * @param maxCount S? lu?ng t?i da sinh vi�n c� th? d?c
 * @return S? lu?ng sinh vi�n d?c du?c t? file, 0 n?u c� l?i
 * 
 * QUY TR�NH X? L� NHI?U FILE:
 * Bu?c 1: M? file v?i t�n do ngu?i d�ng nh?p
 *         - S? d?ng fopen() v?i mode "r" (read)
 *         - Ki?m tra file c� t?n t?i v� m? du?c kh�ng
 * Bu?c 2: �?c v� b? qua d�ng header (n?u c�)
 *         - D�ng header thu?ng ch?a: "ID   Name   Age   GPA"
 *         - S? d?ng fgets() d? d?c m?t d�ng
 * Bu?c 3: �?c t?ng d�ng d? li?u sinh vi�n
 *         - S? d?ng v�ng l?p while v?i fgets() d? d?c t?ng d�ng
 *         - Parse d? li?u b?ng sscanf() d? t�ch c�c tru?ng
 *         - Ki?m tra s? lu?ng tru?ng d?c du?c (ph?i = 4)
 * Bu?c 4: Luu d? li?u v�o m?ng students
 *         - Tang bi?n d?m count sau m?i l?n d?c th�nh c�ng
 *         - Ki?m tra kh�ng vu?t qu� maxCount
 * Bu?c 5: ��ng file v� tr? v? k?t qu?
 *         - S? d?ng fclose() d? gi?i ph�ng t�i nguy�n
 *         - Tr? v? s? lu?ng sinh vi�n d?c du?c
 */
int loadFromFileByName(const char *filename, struct Student students[], int maxCount) {
    // BU?C 1: M? file v?i t�n do ngu?i d�ng ch? d?nh
    // S? d?ng fopen() v?i mode "r" d? d?c file
    FILE *file = fopen(filename, "r");
    
    // Ki?m tra file c� m? du?c kh�ng
    // N?u file kh�ng t?n t?i ho?c kh�ng c� quy?n d?c, fopen() tr? v? NULL
    if (file == NULL) {
        printf("Khong the mo file '%s' de doc!\n", filename);
        printf("Kiem tra lai ten file hoac duong dan file.\n");
        return 0; // Tr? v? 0 n?u kh�ng d?c du?c
    }
    
    // BU?C 2: �?c v� b? qua d�ng header
    // D�ng header thu?ng c� d?nh d?ng: "ID   Name   Age   GPA"
    char line[200]; // Buffer d? luu t?ng d�ng d?c du?c
    int count = 0;  // Bi?n d?m s? lu?ng sinh vi�n d?c du?c
    
    // �?c d�ng d?u ti�n (header) nhung kh�ng x? l�
    if (fgets(line, sizeof(line), file) != NULL) {
        // D�ng header d� du?c d?c v� b? qua
        // Ti?p t?c d?c c�c d�ng d? li?u b�n du?i
    }
    
    // BU?C 3: �?c t?ng d�ng d? li?u sinh vi�n
    // V�ng l?p while s? ti?p t?c cho d?n khi:
    // - �?c h?t file (fgets() tr? v? NULL)
    // - Ho?c d?t s? lu?ng t?i da (count >= maxCount)
    while (count < maxCount && fgets(line, sizeof(line), file) != NULL) {
        // BU?C 4: Parse d? li?u t? d�ng v?a d?c
        // V� t�n c� th? c� kho?ng tr?ng, c?n x? l� d?c bi?t
        // �?nh d?ng file: "ID   Name(c� th? c� kho?ng tr?ng)   Age   GPA"
        // C�ch d?c: �?c ID d?u ti�n, sau d� d?c GPA v� Age t? cu?i d�ng l�n,
        // ph?n c�n l?i ? gi?a ch�nh l� t�n
        
        int id, age;
        float gpa;
        char name[50];
        
        // Lo?i b? k� t? xu?ng d�ng ? cu?i
        char *newline = strchr(line, '\n');
        if (newline) *newline = '\0';
        newline = strchr(line, '\r');
        if (newline) *newline = '\0';
        
        // B? qua d�ng tr?ng
        if (strlen(line) == 0) continue;
        
        // �?c ID t? d?u d�ng
        char *ptr = line;
        // B? qua kho?ng tr?ng d?u d�ng
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        // �?c ID
        if (sscanf(ptr, "%d", &id) != 1) continue;
        
        // T�m v? tr� k?t th�c ID (sau s? v� kho?ng tr?ng)
        while (*ptr >= '0' && *ptr <= '9') ptr++;
        while (*ptr == ' ' || *ptr == '\t') ptr++;
        
        // T�m v? tr� cu?i c�ng c?a d�ng
        char *end = line + strlen(line) - 1;
        
        // T�m v? tr� b?t d?u c?a GPA (s? th?p ph�n cu?i c�ng)
        char *gpaStart = end;
        while (gpaStart > ptr && ((*gpaStart >= '0' && *gpaStart <= '9') || *gpaStart == '.')) {
            gpaStart--;
        }
        gpaStart++; // B?t d?u t? k� t? s? d?u ti�n c?a GPA
        
        // �?c GPA
        if (sscanf(gpaStart, "%f", &gpa) != 1) continue;
        
        // T�m v? tr� b?t d?u c?a Age (s? nguy�n tru?c GPA)
        // T�m kho?ng tr?ng tru?c GPA
        char *beforeGPA = gpaStart - 1;
        while (beforeGPA > ptr && (*beforeGPA == ' ' || *beforeGPA == '\t')) beforeGPA--;
        
        // T�m d?u s? nguy�n Age
        char *ageStart = beforeGPA;
        while (ageStart > ptr && (*ageStart >= '0' && *ageStart <= '9')) ageStart--;
        ageStart++; // B?t d?u t? k� t? s? d?u ti�n c?a Age
        
        // �?c Age
        if (sscanf(ageStart, "%d", &age) != 1) continue;
        
        // T�n l� ph?n c�n l?i gi?a ID v� Age
        char *nameStart = ptr;
        char *nameEnd = ageStart - 1;
        // Lo?i b? kho?ng tr?ng ? cu?i t�n
        while (nameEnd > nameStart && (*nameEnd == ' ' || *nameEnd == '\t')) nameEnd--;
        nameEnd++; // �? bao g?m k� t? cu?i c�ng c?a t�n
        
        // Copy t�n v�o buffer
        int nameLen = nameEnd - nameStart;
        if (nameLen > 0 && nameLen < 50) {
            strncpy(name, nameStart, nameLen);
            name[nameLen] = '\0';
            
            // Lo?i b? kho?ng tr?ng th?a ? d?u t�n
            char *trimmed = name;
            while (*trimmed == ' ' || *trimmed == '\t') trimmed++;
            if (trimmed != name) {
                memmove(name, trimmed, strlen(trimmed) + 1);
            }
            
            // Luu v�o m?ng
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }
    
    // BU?C 5: ��ng file v� tr? v? k?t qu?
    // Lu�n nh? d�ng file sau khi s? d?ng d? gi?i ph�ng t�i nguy�n
    fclose(file);
    
    // Tr? v? s? lu?ng sinh vi�n d?c du?c
    return count;
}

/**
 * Luu danh s�ch sinh vi�n v�o file v?i t�n file ch? d?nh
 * 
 * @param filename T�n file c?n ghi (v� d?: "classA.txt", "classB.txt")
 * @param students M?ng ch?a danh s�ch sinh vi�n c?n ghi
 * @param count S? lu?ng sinh vi�n trong danh s�ch
 * 
 * QUY TR�NH GHI NHI?U FILE:
 * Bu?c 1: M? file v?i mode "w" (write) - s? t?o m?i ho?c ghi d� file cu
 * Bu?c 2: Ghi d�ng header v�o file
 * Bu?c 3: Ghi t?ng sinh vi�n v�o file v?i d?nh d?ng chu?n
 * Bu?c 4: ��ng file v� th�ng b�o k?t qu?
 */
void saveToFileByName(const char *filename, struct Student students[], int count) {
    // BU?C 1: M? file v?i mode "w" d? ghi
    // Mode "w" s? t?o file m?i n?u chua t?n t?i, ho?c ghi d� n?u d� t?n t?i
    FILE *file = fopen(filename, "w");
    
    // Ki?m tra file c� m? du?c kh�ng
    if (file == NULL) {
        printf("Khong the mo file '%s' de ghi!\n", filename);
        return;
    }
    
    // BU?C 2: Ghi d�ng header v�o file
    // Header gi�p ngu?i d?c hi?u c?u tr�c d? li?u
    fprintf(file, "ID   Name   Age   GPA\n");
    
    // BU?C 3: Ghi t?ng sinh vi�n v�o file
    // S? d?ng v�ng l?p for d? duy?t qua t?t c? sinh vi�n
    for (int i = 0; i < count; i++) {
        // Ghi m?i sinh vi�n v?i d?nh d?ng: id name age gpa
        // S? d?ng fprintf() d? ghi c� d?nh d?ng
        fprintf(file, "%-4d %-6s %-4d %.1f\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    // BU?C 4: ��ng file v� th�ng b�o
    fclose(file);
    printf("Da luu %d sinh vien vao file '%s'\n", count, filename);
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
 * Th�m sinh vi�n m?i v�o danh s�ch
 * 
 * @param students M?ng ch?a danh s�ch sinh vi�n
 * @param count Con tr? d?n bi?n d?m s? lu?ng sinh vi�n (s? du?c c?p nh?t)
 * @param maxCount S? lu?ng t?i da sinh vi�n c� th? luu
 * @param newStudent Sinh vi�n m?i c?n th�m
 * @return 1 n?u th�m th�nh c�ng, 0 n?u th?t b?i (tr�ng ID ho?c danh s�ch d?y)
 * 
 * H�m n�y s? ki?m tra:
 * - ID c� tr�ng v?i sinh vi�n n�o trong danh s�ch kh�ng
 * - Danh s�ch c�n ch? tr?ng kh�ng
 * N?u h?p l?, th�m sinh vi�n v�o cu?i danh s�ch v� tang count.
 */
int addStudent(struct Student students[], int *count, int maxCount, struct Student newStudent) {
    // Ki?m tra danh s�ch d� d?y chua
    if (*count >= maxCount) {
        printf("Danh sach da day! Khong the them sinh vien moi.\n");
        return 0;
    }
    
    // Ki?m tra ID c� tr�ng kh�ng
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("ID %d da ton tai! Khong the them sinh vien trung ID.\n", newStudent.id);
            return 0;
        }
    }
    
    // Th�m sinh vi�n v�o cu?i danh s�ch
    students[*count] = newStudent;
    (*count)++;
    
    printf("Da them sinh vien: ID=%d, Name=%s, Age=%d, GPA=%.1f\n", 
           newStudent.id, newStudent.name, newStudent.age, newStudent.gpa);
    return 1;
}

/**
 * X�a sinh vi�n theo ID kh?i danh s�ch
 * 
 * @param students M?ng ch?a danh s�ch sinh vi�n
 * @param count Con tr? d?n bi?n d?m s? lu?ng sinh vi�n (s? du?c c?p nh?t)
 * @param id ID c?a sinh vi�n c?n x�a
 * @return 1 n?u x�a th�nh c�ng, 0 n?u kh�ng t�m th?y sinh vi�n
 * 
 * H�m n�y s?:
 * - T�m sinh vi�n c� ID tr�ng kh?p
 * - N?u t�m th?y, x�a b?ng c�ch d?ch chuy?n c�c ph?n t? ph�a sau l�n
 * - Gi?m count di 1
 */
int deleteStudentByID(struct Student students[], int *count, int id) {
    // T�m v? tr� sinh vi�n c?n x�a
    int foundIndex = -1;
    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            break;
        }
    }
    
    // Ki?m tra c� t�m th?y kh�ng
    if (foundIndex == -1) {
        printf("Khong tim thay sinh vien co ID=%d de xoa!\n", id);
        return 0;
    }
    
    // D?ch chuy?n c�c ph?n t? ph�a sau l�n d? x�a
    // V� d?: [1, 2, 3, 4] x�a 2 -> [1, 3, 4, 4]
    // Sau d� gi?m count d? b? qua ph?n t? cu?i
    for (int i = foundIndex; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Gi?m s? lu?ng sinh vi�n
    (*count)--;
    
    printf("Da xoa sinh vien co ID=%d\n", id);
    return 1;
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
    int count = 0;
    struct Student newStudent;
    int deleteID;
    char inputLine[200];
    
    // Kh?i t?o danh s�ch ban d?u v?i 3 sinh vi�n
    printf("=== KHOI TAO DANH SACH BAN DAU ===\n");
    students[0].id = 1; strcpy(students[0].name, "An"); students[0].age = 20; students[0].gpa = 8.0;
    students[1].id = 2; strcpy(students[1].name, "Binh"); students[1].age = 21; students[1].gpa = 7.5;
    students[2].id = 3; strcpy(students[2].name, "Chi"); students[2].age = 19; students[2].gpa = 9.0;
    count = 3;
    
    printf("Danh sach ban dau:\n");
    printStudentsSimple(students, count);
    
    // ============================================================
    // PH?N 1: TH�M SINH VI�N M?I
    // ============================================================
    printf("\n=== THEM SINH VIEN MOI ===\n");
    printf("Nhap: Them <ID> <Ten> <Tuoi> <GPA>\n");
    printf("Vi du: Them 4 Dung 22 6.5\n");
    printf("Nhap: ");
    
    char inputLine[200];
    // �?c c? d�ng d? x? l� d?nh d?ng "Th�m: 4 Dung 22 6.5"
    fgets(inputLine, sizeof(inputLine), stdin);
    // Lo?i b? k� t? xu?ng d�ng
    inputLine[strcspn(inputLine, "\n")] = 0;
    
    // Parse d�ng input
    if (strstr(inputLine, "Them") != NULL || strstr(inputLine, "Th�m") != NULL) {
        // T�m v? tr� b?t d?u c?a s? (sau "Th�m" ho?c "Th�m:")
        char *ptr = inputLine;
        while (*ptr && (*ptr < '0' || *ptr > '9')) ptr++;
        
        if (*ptr) {
            // �?c ID, t�n, tu?i, GPA
            if (sscanf(ptr, "%d %s %d %f", &newStudent.id, newStudent.name, &newStudent.age, &newStudent.gpa) == 4) {
                addStudent(students, &count, 100, newStudent);
            }
        }
    }
    
    // ============================================================
    // PH?N 2: X�A SINH VI�N THEO ID
    // ============================================================
    printf("\n=== XOA SINH VIEN THEO ID ===\n");
    printf("Nhap: Xoa <ID>\n");
    printf("Vi du: Xoa 2\n");
    printf("Nhap: ");
    
    // �?c c? d�ng d? x? l� d?nh d?ng "X�a: 2"
    fgets(inputLine, sizeof(inputLine), stdin);
    // Lo?i b? k� t? xu?ng d�ng
    inputLine[strcspn(inputLine, "\n")] = 0;
    
    // Parse d�ng input
    if (strstr(inputLine, "Xoa") != NULL || strstr(inputLine, "X�a") != NULL) {
        // T�m v? tr� b?t d?u c?a s? (sau "X�a" ho?c "X�a:")
        char *ptr = inputLine;
        while (*ptr && (*ptr < '0' || *ptr > '9')) ptr++;
        
        if (*ptr) {
            // �?c ID
            if (sscanf(ptr, "%d", &deleteID) == 1) {
                deleteStudentByID(students, &count, deleteID);
            }
        }
    }
    
    // ============================================================
    // PH?N 3: HI?N TH? DANH S�CH SAU KHI CH?NH S?A
    // ============================================================
    printf("\n=== DANH SACH SAU KHI CHINH SUA ===\n");
    printStudentsSimple(students, count);
    
    // ============================================================
    // PH?N 4: TEST CASE - TH�M TR�NG ID
    // ============================================================
    printf("\n=== TEST CASE 1: THEM TRUNG ID ===\n");
    struct Student duplicateStudent;
    duplicateStudent.id = 1; // ID d� t?n t?i
    strcpy(duplicateStudent.name, "Test");
    duplicateStudent.age = 25;
    duplicateStudent.gpa = 5.0;
    addStudent(students, &count, 100, duplicateStudent);
    
    // ============================================================
    // PH?N 5: TEST CASE - X�A KH�NG T?N T?I
    // ============================================================
    printf("\n=== TEST CASE 2: XOA KHONG TON TAI ===\n");
    deleteStudentByID(students, &count, 999); // ID kh�ng t?n t?i
    
    return 0;
}