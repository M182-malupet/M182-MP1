#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Main Pointer: A global or system-level pointer Student *studentList must point
// to the dynamically allocated block of memory holding all records.

// Counter: An integer variable int recordCount must track the current number of
// students in the array.

// Dynamic Allocation: Use realloc() every time a record is added to or deleted
// from the list to adjust the memory size efficiently.

// Cleanup: The program must call free(studentList) before exiting to release
// allocated memory.


typedef struct {
    char studentID[10]; // Unique identitfier 2026-12345
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
} Student;
int menuNum;
Student *studentList = NULL;
int recordCount = 0;

int recordCounter(int arrayNatin){
    //counts teh number of student in the class array
}


int loadRecords(){
    // StartUp Routine
    // Reads data from initial file 

    FILE *file;
    file = fopen("students.csv", "r");

    if (file == NULL){
        printf("Failed to open the csv file.\n");
        return -1;
    }

    Student students[100];

    /* the number of values that were read successfully from each line*/
    int read;

    /* tracks the number of records read on the file*/
    int records = 0;

    do {

        read = fscanf(file,
                    "%10[^,],%49[^,],%49[^,],%c,%d,%19[^,],%lf\n",
                    students[records].studentID,
                    students[records].lastName,
                    students[records].firstName,
                    &students[records].sex,
                    &students[records].age,
                    students[records].course,
                    &students[records].GWA);

    } while (!feof(file));

    
    if (read != EOF && read != 7) {
        printf("File format incorrect.\n");
        fclose(file);
        return -1;
    }

    if (ferror(file)) {
        printf("Error reading the file.\n");
        fclose(file);
        return -1;
    }

    fclose(file);

    printf("\n%d", records);

    for (int i = 0; i < records; i++){
        printf("%s,%s,%s,%c,%d,%s,%lf\n",
                students[i].studentID,
                students[i].lastName,
                students[i].firstName,
                students[i].sex,
                students[i].age,
                students[i].course,
                students[i].GWA);
        printf("\n");
    }
}

int displayAllRecords(int smth){
    if (studentList == NULL){   
        loadRecords(smth);
    if (studentList == NULL) {
        printf("\nNo Records Found!\n");
        return 0;
    }
    
    for (int i = 0; i < recordCount; i++) {
printf("%s | %s | %s | %c | %d | %s | %.2f\n",
    studentList[i].studentID,
    studentList[i].lastName,
    studentList[i].firstName,
    studentList[i].sex,
    studentList[i].age,
    studentList[i].course,
    studentList[i].GWA);
    }
    return 0;
}

int sortRecords(int smth){
    //
}

int searchRecord(int smth){
    //
}

int editRecord(int smth){
    //
}

int addStudent(int smth){
    //
}
int deleteRecord(int smth){
    //
}
int totalStudents(int smth);
int totalMales(int smth);
int totalFemales(int smth);
float meanAges(int smth);
float medianAges(int smth);
int modeAges(int smth);
int valedictorian(int smth);
int latinCounter(int smth);

int summarizeRecords(int smth){
    if (studentList == NULL) {
        printf("\n No records!\n");
        return 0;
    } else {
        if (recordCount == 0) {
            printf("\n No records!\n");
            return 0;
        }
    }
    printf("Statistical Overview of Students\n");
    printf("------------------------------\n");

    printf("Total Number of Students: %d\n", totalStudents());
    printf("Number of Males: %d\n", totalMales());
    printf("Number of Females: %d\n\n", totalFemales());

    printf("Age Statistics\n");
    printf("Mean Age: %d\n", meanAges());
    printf("Median Age: %d\n", medianAges());
    printf("Mode Age: %d\n\n", modeAges());
}


    int totalStudents(int smth){
        return recordCount;
    }
    int totalMales(int smth){
        int count = 0;
        for (int i = 0; i < recordCount; i++) {
            if (studentList[i].sex == 'M') {
                count++;
            } 
        return count;
    }

    int totalFemales(int smth){
        int count = 0;
        for ( int i = 0; i < recordCount; i++) {
            if (studentList[i].sex == 'F') {
                count++;
    }
    return count;
}


    // Age Statistics

    float meanAges(int smth){
       int sum = 0;
        for (int i = 0; i < recordCount; i++) {
            sum = sum + studentList[i].age;
        }
        return (float) sum/ recordCount;
    }

    int medianAges(int smth){
        int ages[recordCount];
    }

    int modeAges(int smth){
        //
    }


    // Top Academic Honor

    int valedictorian(int smth){
        // WhoFunction()

        //GWA display ()
    }

    int gwa(int smth){
    //
}
    int latinCounter(int smth){
        // Summa

        // Magna

        // Cum
    }


    // ---------------------
    // Statistical Overview of Student Records

    // Total Number of Students: 20
    // Number of Males: 9
    // Number of Females: 11

    // Age Statistics (in Years)
    // Mean Age: 18
    // Median Age: 19
    // Mode Age: 16

    // Top Academic Honor
    // Valedictorian: Izuku Midoriya
    // GWA: 1.03

    // Latin Honors Count
    // Summa cum laude: 2
    // Magna Cum laude: 2
    // Cum laude: 7
    // ---------------------
}


int saveRecords(int smth){
    //
}

int menu(){
    printf("Please Select the function to perform\n");
    printf("------------------------------\n");
    printf("[1] Load Records\n[2] Display All Records\n[3] Sort Records GWA or by LastName\n[4] Search Record by ID\n[5] Edit Record\n[6] Add a student\n[7] Delete a Record by ID\n[8] Statistical Overview\n[9] Save Records and Exit\n");
    printf("------------------------------\n");
    
    scanf("%d", &menuNum);
    switch (menuNum){
        case 1:
            loadRecords();
            break;
        case 2:
            displayAllRecords(1);
            break;
        case 3:
            sortRecords(1);
            break;
        case 4:
            searchRecord(1);
            break;
        case 5:
            editRecord(1);
            break;
        case 6:
            addStudent(1);
            break;
        case 7:
            deleteRecord(1);
            break;
        case 8:
            summarizeRecords(1);
            break;
        case 9:
            summarizeRecords(1);
            break;
        default:
            printf("Please Enter Valid Function!\n");
            menu();
    }
}

int main() {

    menu();
    return 0;
}
