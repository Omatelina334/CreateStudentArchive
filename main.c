/* PROGRAM CreateStudentArchive */
#include <stdio.h>

typedef struct {
    int id;
    char name[25];
    float grade;
} Student;

void countGraduates(FILE *stdFile, int *nOver2);
void printStudents(Student arr[], int n);
void CopyArchieve(FILE *studentFile, FILE *studentFile2);
void exportToCSV(Student arr[], int n);

/* PROSEDUR BARU SESUAI SOAL */
void showAllFromFile(const char *filename);       /* menampilkan semua data dalam file */
void printAverageFromFile(const char *filename);  /* menghitung & menampilkan rata-rata grade */

int main(void)
{
    Student aStudent;       /* untuk 1 data mahasiswa */
    Student arr[1000];      /* buffer untuk print/export */
    int n = 0;              /* jumlah data yg tersimpan di arr */
    int nOver2 = 0;         /* hasil countGraduates */

    FILE *studentFile;
    FILE *studentFile2 = NULL;   /* hanya supaya tidak uninitialized (walau tidak dipakai di dalam) */

    /*
       NOTE:
       Jika kamu ingin setiap RUN program SELALU membuat file baru,
       gunakan "wb".
       Jika kamu ingin MENAMBAH data ke file lama, ganti jadi "ab".
    */
    studentFile = fopen("StudentFile.dat", "wb");
    if (!studentFile) {
        printf("Tidak bisa membuka StudentFile.dat untuk menulis.\n");
        return 1;
    }

    printf("Input Student ID = ");
    if (scanf("%d", &aStudent.id) != 1) {
        fclose(studentFile);
        return 1;
    }

    /* LOOP INPUT SAMPAI ID = 9999 */
    while (aStudent.id != 9999) {
        printf("Name  : ");
        /* spasi di depan %24s untuk men-skip newline sisa input sebelumnya */
        if (scanf(" %24s", aStudent.name) != 1) {
            printf("Input nama tidak valid.\n");
            break;
        }

        printf("Grade : ");
        if (scanf("%f", &aStudent.grade) != 1) {
            printf("Input grade tidak valid.\n");
            break;
        }

        /* TULIS KE FILE */
        fwrite(&aStudent, sizeof(aStudent), 1, studentFile);

        /* SIMPAN KE ARRAY UNTUK PRINT/EXPORT */
        if (n < (int)(sizeof(arr) / sizeof(arr[0]))) {
            arr[n++] = aStudent;
        }

        /* INPUT ID SELANJUTNYA */
        printf("Input Student ID = ");
        if (scanf("%d", &aStudent.id) != 1) {
            break;
        }
    }

    /* TUTUP FILE SETELAH SELESAI INPUT */
    fclose(studentFile);

    /* FUNGSI-FUNGSI LAIN */
    countGraduates(NULL, &nOver2);
    printf("Number of graduates (grade > 2): %d\n", nOver2);

    printStudents(arr, n);
    CopyArchieve(studentFile, studentFile2);
    exportToCSV(arr, n);

    /* SESUAI KETENTUAN SOAL */
    showAllFromFile("StudentFile.dat");
    printAverageFromFile("StudentFile.dat");

    return 0;
}

/* MENGHITUNG MAHASISWA DENGAN GRADE > 2 DI FILE */
void countGraduates(FILE *stdFile, int *nOver2)
{
    Student studentRec;

    *nOver2 = 0;
    stdFile = fopen("StudentFile.dat", "rb");

    if (!stdFile) {
        printf("Tidak dapat membuka StudentFile.dat untuk dibaca (countGraduates).\n");
        return;
    }

    while (fread(&studentRec, sizeof(studentRec), 1, stdFile) == 1) {
        if (studentRec.grade > 2.0f) {
            *nOver2 = *nOver2 + 1;
        }
    }

    fclose(stdFile);
}

/* PRINT DATA DARI ARRAY (BUKAN DARI FILE) */
void printStudents(Student arr[], int n)
{
    int i;
    for (i = 0; i < n; i++) {
        printf("Student-%d\n", i + 1);
        printf("ID: %d Name: %s Grade: %.2f\n",
               arr[i].id, arr[i].name, arr[i].grade);
    }
}

/* EXPORT ARRAY KE CSV */
void exportToCSV(Student arr[], int n)
{
    FILE *csv = fopen("StudentFile.csv", "w");
    int i;

    if (!csv) {
        printf("Error creating CSV file.\n");
        return;
    }

    fprintf(csv, "ID,Name,Grade\n");

    for (i = 0; i < n; i++) {
        fprintf(csv, "%d,%s,%.2f\n",
                arr[i].id, arr[i].name, arr[i].grade);
    }

    fclose(csv);
}

/* COPY StudentFile.dat KE StudentFile2.dat */
void CopyArchieve(FILE *studentFile, FILE *studentFile2)
{
    Student studentRec;

    studentFile = fopen("StudentFile.dat", "rb");
    if (!studentFile) {
        printf("Tidak dapat membuka StudentFile.dat untuk copy.\n");
        return;
    }

    studentFile2 = fopen("StudentFile2.dat", "wb");
    if (!studentFile2) {
        printf("Tidak dapat membuat StudentFile2.dat.\n");
        fclose(studentFile);
        return;
    }

    while (fread(&studentRec, sizeof(studentRec), 1, studentFile) == 1) {
        fwrite(&studentRec, sizeof(studentRec), 1, studentFile2);
    }

    fclose(studentFile);
    fclose(studentFile2);
}

/* TAMPILKAN SEMUA DATA DARI FILE BINARY */
void showAllFromFile(const char *filename)
{
    FILE *f;
    Student s;

    f = fopen(filename, "rb");
    if (!f) {
        printf("Tidak dapat membuka file %s untuk dibaca.\n", filename);
        return;
    }

    printf("\n-- Lihat Data Mahasiswa dari %s --\n\n", filename);

    while (fread(&s, sizeof(s), 1, f) == 1) {
        printf("ID   : %d\n", s.id);
        printf("Name : %s\n", s.name);
        printf("Grade: %.2f\n\n", s.grade);
    }

    fclose(f);
}

/* HITUNG DAN TAMPILKAN RATA-RATA GRADE DARI FILE BINARY */
void printAverageFromFile(const char *filename)
{
    FILE *f;
    Student s;
    float sum = 0.0f;
    int count = 0;

    f = fopen(filename, "rb");
    if (!f) {
        printf("Tidak dapat membuka file %s untuk dibaca.\n", filename);
        return;
    }

    while (fread(&s, sizeof(s), 1, f) == 1) {
        sum += s.grade;
        count++;
    }

    fclose(f);

    printf("-- Hitung Rata-rata Grade Mahasiswa --\n");
    if (count > 0) {
        printf("Rata-rata Grade %d Mahasiswa adalah : %.2f\n",
               count, sum / count);
    } else {
        printf("Tidak ada data mahasiswa di file.\n");
    }
}
