#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

// Main Pointer: A global or system-level pointer Student *studentList must point
// to the dynamically allocated block of memory holding all records.

// Counter: An integer variable int recordCount must track the current number of
// students in the array.

// Dynamic Allocation: Use realloc() every time a record is added to or deleted
// from the list to adjust the memory size efficiently.

// Cleanup: The program must call free(studentList) before exiting to release
// allocated memory.

 

typedef struct {
    char studentID[11]; 
    char lastName[50];
    char firstName[50];
    char sex;
    int age;
    char course[20];
    float GWA;
} Student;


// return handling
void error(int returnValue){
    switch (returnValue){
        case 0:
            // NO ERROR
            printf("Function succesfully execeuted!\n");
            break;
        case 1:
            printf("Failed to open the csv file.\n");
            break;
        case 2:
            printf("Failed to allocate memory\n");
            break;
        case 3:
            printf("Failed to load, the CSV file is empty.");
            break;
        case 4:
            printf("Failed to reallocate new memory size!");
            break;
        default:
            break;
    }
}

Student *studentList = NULL;
FILE *studentsCSV;
int recordCount = 0;
char buffer[1000];
char *token;

int recordCounter(FILE *filePointer){
    int count = 0;
    while (fgets(buffer, sizeof(buffer), filePointer)){
        // printf("\n%s", buffer);
        count++;
    }
    return count;
}
int loadRecords(){
    // opens the file
    studentsCSV = fopen("students.csv", "r");

    //checks if failed to open file
    if (studentsCSV == NULL){
        return 1;
    } 

    int lineCount = recordCounter(studentsCSV);

    //checks CSV is empty
    if (lineCount == 0) {
        fclose(studentsCSV);
        return 3;
    };

    //allocates memory for the global array pointer
    Student *newList = calloc(lineCount,sizeof(Student));

    //check if calloc failed to allocate memory
    if (newList == NULL) {
        fclose(studentsCSV);
        return 2;
    }

    rewind(studentsCSV);

    int i = 0;
    int lineNumber = 0;
    while (i < lineCount && fgets(buffer, sizeof(buffer), studentsCSV)){
        char *fields[7];
        int fieldCount = 0;
        lineNumber++;

        token = strtok(buffer, ",\r\n");
        while (token != NULL && fieldCount < 7) {
            fields[fieldCount] = token;
            fieldCount++;
            token = strtok(NULL, ",\r\n");
        }
        if (fieldCount == 0) {
            continue;
        }
        if(fieldCount != 7 || token != NULL || 
            strlen(fields[0]) >= sizeof(newList[i].studentID) ||
            strlen(fields[1]) >= sizeof(newList[i].lastName) ||
            strlen(fields[2]) >= sizeof(newList[i].firstName) ||
            strlen(fields[5]) >= sizeof(newList[i].course)) {
            printf("Invalid Row at line %d of students.csv\n", lineNumber);
            free(newList);
            fclose(studentsCSV);
            return 5;
        }
        strcpy(newList[i].studentID, fields[0]);
        strcpy(newList[i].lastName, fields[1]);
        strcpy(newList[i].firstName, fields[2]);
        newList[i].sex = fields[3][0];
        newList[i].age = atoi(fields[4]);
        strcpy(newList[i].course, fields[5]);
        newList[i].GWA = atof(fields[6]);
        i++;
    }
    fclose(studentsCSV);

    if(i == 0) {
        free(newList);
        return 3;
    }
    free(studentList);
    studentList = newList;
    recordCount = i;
    printf("Successfully loaded %d records from students.csv\n", recordCount);
    return 0;
}

int displayAllRecords(){
    if (studentList == NULL) {
        printf("Load the CSV file first!");
        return 3;
    }
    
    for (int i = 0; i < recordCount; i++) {
        printf("------------------------------\n");
        printf("Student ID : %s\n", studentList[i].studentID);
        printf("Name       : %s, %s\n", studentList[i].lastName, studentList[i].firstName);
        printf("Sex        : %c\n", studentList[i].sex);
        printf("Age        : %d\n", studentList[i].age);
        printf("Course     : %s\n", studentList[i].course);
        printf("GWA        : %.2f\n", studentList[i].GWA);
    }
    printf("------------------------------\n");
    return 0;
}


int sortRecords(){
    int choice, ch;
    if (studentList == NULL || recordCount <= 0){
	printf("\nNo records!\n");
	return 0;
	}

    while(1){
        printf("Sort records by:\n[1] Last Name\n[2] GWA\n Enter Choice: ");
        int result = scanf("%d", &choice);
        while((ch = getchar()) != '\n' && ch != EOF);
        if(result == EOF){
            printf("Error reading input.\n");
            return 0;
        }
        if(result != 1 || choice < 1 || choice > 2){
            printf("Invalid input\n");
            continue;
        }
        break;
    }
    for(int i = 0; i < recordCount - 1; i++){
        for(int j = 0; j < recordCount - i - 1; j++){
            int outOfOrder;
            if(choice == 1){
                outOfOrder = strcmp(studentList[j].lastName, studentList[j + 1].lastName) > 0;
            } else {
                outOfOrder = studentList[j].GWA > studentList[j + 1].GWA;
            }
            if(outOfOrder){
                Student temp = studentList[j];
                studentList[j] = studentList[j + 1];
                    studentList[j + 1] = temp;
            }
        }
    }
    
    if(choice == 1){
	    printf("\nRecords sorted by Last Name Alphabetically:\n");
    } else {
        printf("\nRecords sorted by GWA (Best to Lowest):\n");
    }
    displayAllRecords();
	return 0;
}


int findRecordIndex(const char *targetID) {
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(studentList[i].studentID, targetID) == 0) {
            return i;
        }
    }
    return -1;
}

// Module (iv): Search Record by ID
int searchRecord() {
    char targetID[11];
    int index;

    if (studentList == NULL || recordCount == 0) {
        printf("\nNo student records loaded in memory.\n");
        return -1;
    }

    printf("\nEnter Student ID to search (e.g., 2020-31680): ");
    scanf("%10s", targetID);
    while (getchar() != '\n'); // Flush leftover input buffer

    index = findRecordIndex(targetID);

    if (index != -1) {
        printf("\n--- Student Record Found ---\n");
        printf("Student ID : %s\n", studentList[index].studentID);
        printf("Name       : %s, %s\n", studentList[index].lastName, studentList[index].firstName);
        printf("Sex        : %c\n", studentList[index].sex);
        printf("Age        : %d\n", studentList[index].age);
        printf("Course     : %s\n", studentList[index].course);
        printf("GWA        : %.2f\n", studentList[index].GWA);
        printf("------------------------------\n");
    } else {
        printf("\nStudent with ID \"%s\" was not found.\n\n", targetID);
    }

    return index;
}

int writeRecordsToCSV(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error in opening %s\n", filename);
        return 0;
    }

    for (int i = 0; i < recordCount; i++) {
        fprintf(fp, "%s,%s,%s,%c,%d,%s,%.2f\n",
                studentList[i].studentID,
                studentList[i].lastName,
                studentList[i].firstName,
                studentList[i].sex,
                studentList[i].age,
                studentList[i].course,
                studentList[i].GWA);
    }

    if (fclose(fp) == EOF) {
        printf("Error in closing %s\n", filename);
        return 0;
    }
    return 1;
}

int editRecord(){
    char ID[11];
	int choice, ch;
	
    while ((ch = getchar()) != '\n' && ch != EOF);
	printf("Enter Student ID: ");
	if (fgets(ID, sizeof(ID), stdin) != NULL) 
    		ID[strcspn(ID, "\r\n")] = '\0';
	
	int found = findRecordIndex(ID);
	if (found == -1) {
		printf("Student ID not found.\n");
		return 0;	
	}
	
    printf("1. Last Name\n2. First Name\n3. Sex\n4. Age\n5. Course\n6. GWA\n");
	
        while(1){
        printf("Which field do you want to edit? ");
        int result = scanf("%d", &choice);

        if (result != 1 || choice < 1 || choice > 6) {
            printf("Invalid input\n");
            continue;
        }

        break;
    }
	int age;
    char sex;
    float gwa;
	switch(choice){
		case 1:
        		printf("Enter new Last Name: ");
			if(fgets(studentList[found].lastName, sizeof(studentList[found].lastName), stdin) != NULL){
				studentList[found].lastName[strcspn(studentList[found].lastName, "\r\n")] = '\0';
			} else {
                return 0;
            }
            break;

	    case 2:
			printf("Enter new First Name: ");
			if(fgets(studentList[found].firstName, sizeof(studentList[found].firstName), stdin) != NULL){
				studentList[found].firstName[strcspn(studentList[found].firstName, "\r\n")] = '\0';
			} else {
                return 0;
            }
            break;
			
		case 3: {
			
			while (1){	
				sex = 0;
				printf("Enter new Sex (M/F): ");
				scanf(" %c", &sex);
				while ((ch = getchar()) != '\n' && ch != EOF);
				if(sex != 'M' && sex != 'F' ){
					printf("Invalid input\n");
					continue;
				}
				break;
			}
			studentList[found].sex = sex;
			break;
		}

		case 4: {
					
			while(1){
				age = 0;
				printf("Enter new Age: ");
				scanf("%d", &age);
				while ((ch = getchar()) != '\n' && ch != EOF);
				if( age <= 0){
					printf("Invalid input\n");
					continue;
				}
				break;
			}
			studentList[found].age = age;
			break;
		}
	
		case 5:
			printf("Enter new Course: ");
			if(fgets(studentList[found].course, sizeof(studentList[found].course), stdin) != NULL) {
				studentList[found].course[strcspn(studentList[found].course, "\r\n")] = '\0';
            } else {
                return 0;
            }
			break;		
		case 6: {
			
			while(1){
				gwa = 0;
				printf("Enter new GWA: ");
				scanf("%f", &gwa);
				while ((ch = getchar()) != '\n' && ch != EOF);
				if( gwa < 1.00 || gwa > 5.00){
					printf("Invalid input\n");
					continue;
				}
				break;
			}
			studentList[found].GWA = gwa;
			break;
		}
	}

	if (!writeRecordsToCSV("students.csv")) {
        printf("CSV was not updated.\n");
        return 0;
    }

    printf("Record updated and saved to students.csv.\n");
    return 1;
}

int idCheck(const char *str){
    if (str == NULL) {
        return 0;
    }

    if (strlen(str) != 10) {
        return 0;
    }

    if (str[0] != '2' || str[1] != '0' || str[2] != '2' || str[4] != '-') {
        return 0;
    }

    if (!isdigit((unsigned char)str[3])) {
        return 0;
    }

    for (int i = 5; i < 10; i++) {
        if (!isdigit((unsigned char)str[i])) {
            return 0;
        }
    }

    return 1;
}
int addStudent() {
    int choose, ch, inputResult;
    char valid = 'N';
    char newID[11];

    printf("Please choose a method for adding to records:\n");

    do {
        printf("------------------------------\n");
        printf("[1] Add a student manually\n");
        printf("[2] Add from another CSV file\n");

        inputResult = scanf("%d", &choose);
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (inputResult != 1 || (choose != 1 && choose != 2)) {
            printf("Enter a valid input!\n");
        }
    } while (inputResult != 1 || (choose != 1 && choose != 2));

    if (choose == 1) {
        do { // Student ID
            printf("Enter the Student ID [202X-XXXXX]: ");

            if (fgets(newID, sizeof(newID), stdin) == NULL) {
                return 0;
            }

            newID[strcspn(newID, "\r\n")] = '\0';

            if (idCheck(newID) == 0) {
                printf("Enter a valid ID!\n");
            }
            else if (findRecordIndex(newID) != -1) {
                printf("ID already exists!\n");
            }
            else {
                valid = 'Y';
            }

        } while (valid == 'N');

        // Allocate memory
        Student *resize = realloc(studentList, (recordCount + 1) * sizeof(Student));

        if (resize == NULL) {
            printf("Memory allocation failed!\n");
            return 4;
        }

        studentList = resize;
        studentList[recordCount] = (Student){0};

        strcpy(studentList[recordCount].studentID, newID);

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        // Last Name
        printf("Enter last name: ");
        if (fgets(studentList[recordCount].lastName,
                  sizeof(studentList[recordCount].lastName), stdin) == NULL) {
            return 0;
        }
        studentList[recordCount].lastName[
            strcspn(studentList[recordCount].lastName, "\r\n")] = '\0';

        // First Name
        printf("Enter first name: ");
        if (fgets(studentList[recordCount].firstName,
                  sizeof(studentList[recordCount].firstName), stdin) == NULL) {
            return 0;
        }
        studentList[recordCount].firstName[
            strcspn(studentList[recordCount].firstName, "\r\n")] = '\0';

        // Sex
        while (1) {
            char sex;

            printf("Enter sex [M/F]: ");
            inputResult = scanf(" %c", &sex);
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (inputResult != 1 || (sex != 'M' && sex != 'F')) {
                printf("Invalid input!\n");
                continue;
            }

            studentList[recordCount].sex = sex;
            break;
        }

        // Age
        while (1) {
            int age;

            printf("Enter age: ");
            inputResult = scanf("%d", &age);
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (inputResult != 1 || age <= 0) {
                printf("Invalid age!\n");
                continue;
            }

            studentList[recordCount].age = age;
            break;
        }

        // Course
        printf("Enter course: ");
        if (fgets(studentList[recordCount].course,
                  sizeof(studentList[recordCount].course), stdin) == NULL) {
            return 0;
        }
        studentList[recordCount].course[
            strcspn(studentList[recordCount].course, "\r\n")] = '\0';

        // GWA
        while (1) {
            float gwa;

            printf("Enter GWA: ");
            inputResult = scanf("%f", &gwa);
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (inputResult != 1 || gwa < 1.00 || gwa > 5.00) {
                printf("Invalid GWA! Enter a value between 1.00 and 5.00.\n");
                continue;
            }

            studentList[recordCount].GWA = gwa;
            break;
        }

        // Update record count
        recordCount++;

        // Update CSV file
        if (!writeRecordsToCSV("students.csv")) {
            printf("CSV was not updated.\n");
            return 0;
        }

        printf("Student record successfully added!\n");
        return 0;
    } else {
        FILE *importCSV = fopen("additionalstudents.csv", "r");

        if (importCSV == NULL) {
            printf("Failed to open additionalstudents.csv!\n");
            return 1;
        }

        char line[1000];
        int importedCount = 0;
        int skippedCount = 0;

        while (fgets(line, sizeof(line), importCSV)) {
            Student newStudent = {0};
            char *fields[7];
            char *token;

            // Separate the CSV row into seven fields
            token = strtok(line, ",\r\n");

            int validRow = 1;

            for (int i = 0; i < 7; i++) {
                if (token == NULL) {
                    validRow = 0;
                    break;
                }

                fields[i] = token;
                token = strtok(NULL, ",\r\n");
            }

            // Reject rows with missing or extra fields
            if (!validRow || token != NULL) {
                skippedCount++;
                continue;
            }

            // Validate field lengths
            if (strlen(fields[0]) >= sizeof(newStudent.studentID) ||
                strlen(fields[1]) >= sizeof(newStudent.lastName) ||
                strlen(fields[2]) >= sizeof(newStudent.firstName) ||
                strlen(fields[3]) != 1 ||
                strlen(fields[5]) >= sizeof(newStudent.course)) {

                skippedCount++;
                continue;
            }

            // Validate Student ID and check for duplicates
            if (!idCheck(fields[0]) || findRecordIndex(fields[0]) != -1) {
                skippedCount++;
                continue;
            }

            // Validate sex
            char sex = (char)toupper((unsigned char)fields[3][0]);

            if (sex != 'M' && sex != 'F') {
                skippedCount++;
                continue;
            }

            // Validate age
            char *ageEnd;
            long age = strtol(fields[4], &ageEnd, 10);

            if (*fields[4] == '\0' || *ageEnd != '\0' ||
                age <= 0 || age > 2147483647L) {

                skippedCount++;
                continue;
            }

            // Validate GWA
            char *gwaEnd;
            float gwa = strtof(fields[6], &gwaEnd);

            if (*fields[6] == '\0' || *gwaEnd != '\0' ||
                !isfinite(gwa) || gwa < 1.00 || gwa > 5.00) {

                skippedCount++;
                continue;
            }

            // Copy validated data into the temporary structure
            strcpy(newStudent.studentID, fields[0]);
            strcpy(newStudent.lastName, fields[1]);
            strcpy(newStudent.firstName, fields[2]);
            newStudent.sex = sex;
            newStudent.age = (int)age;
            strcpy(newStudent.course, fields[5]);
            newStudent.GWA = gwa;

            // Expand the student array
            Student *resize = realloc(
                studentList,
                (recordCount + 1) * sizeof(Student)
            );

            if (resize == NULL) {
                printf("Memory allocation failed!\n");
                fclose(importCSV);
                return 4;
            }

            studentList = resize;

            // Store the new student
            studentList[recordCount] = newStudent;
            recordCount++;
            importedCount++;
        }

        fclose(importCSV);

        printf("\nCSV Import Completed!\n");
        printf("Successfully imported: %d\n", importedCount);
        printf("Skipped records: %d\n", skippedCount);

        if (importedCount == 0) {
            printf("No new records were imported.\n");
            return 0;
        }

        // Update the main CSV file
        if (!writeRecordsToCSV("students.csv")) {
            printf("CSV was not updated.\n");
            return 0;
        }

        printf("Student records successfully added to students.csv!\n");

        return 0;
    }

}



int deleteRecord() {
    char ID[11];
    int ch;

    // Check if records are available
    if (studentList == NULL || recordCount == 0) {
        printf("No student records available!\n");
        return 3;
    }

    while ((ch = getchar()) != '\n' && ch != EOF);

    // ID search
    printf("Enter Student ID to delete: ");
    if (fgets(ID, sizeof(ID), stdin) == NULL) {
        return 0;
    }

    ID[strcspn(ID, "\r\n")] = '\0';
    // ID validity checker
    if (strlen(ID) != 10) {
        printf("Invalid Student ID!\n");
        return 0;
    }

    int found = findRecordIndex(ID);
    if (found == -1) {
        printf("Student ID not found!\n");
        return 0;
    }

    // Display the record being deleted
    printf("\nStudent record selected for deletion:\n");
    printf("Student ID : %s\n", studentList[found].studentID);
    printf("Name       : %s, %s\n",
           studentList[found].lastName,
           studentList[found].firstName);


    char confirm;

    printf("\nAre you sure you want to delete this record? (Y/N): ");
    scanf(" %c", &confirm);

    while ((ch = getchar()) != '\n' && ch != EOF);

    if (toupper((unsigned char)confirm) != 'Y') {
        printf("Deletion cancelled.\n");
        return 0;
    }

    // Shift subsequent records to the left
    for (int i = found; i < recordCount - 1; i++) {
        studentList[i] = studentList[i + 1];
    }
    recordCount--;

    // Shrink memory
    int resizeFailed = 0;

    if (recordCount == 0) {
        free(studentList);
        studentList = NULL;
    }
    else {
        Student *resize = realloc(
            studentList,
            recordCount * sizeof(Student)
        );

        if (resize == NULL) {
            printf("Warning: Memory shrinking failed!\n");
            resizeFailed = 1;
        }
        else {
            studentList = resize;
        }
    }

    // Update students.csv
    if (!writeRecordsToCSV("students.csv")) {
        printf("CSV was not updated!\n");
        return 0;
    }

    printf("\nStudent record successfully deleted!\n");

    if (resizeFailed) {
        return 4;
    }

    return 0;
}

int totalStudents();
int totalMales();
int totalFemales();
float meanAges();
float medianAges();
int modeAges();
int gwa(int top);
int valedictorian();
int latinCounter();

int summarizeRecords(){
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
    printf("Mean Age: %.0f\n", meanAges());
    printf("Median Age: %.0f\n", medianAges());
    printf("Mode Age: %d\n\n", modeAges());

    printf("Top Academic Honor\n");
    int top = valedictorian();
    gwa(top);

    printf("\nLatin Honors Count\n");
    latinCounter();

    return 0;
}

    int totalStudents(){
        return recordCount;
    }
    int totalMales(){
        int count = 0;
        for (int i = 0; i < recordCount; i++) {
            if (studentList[i].sex == 'M') {
                count++;
            } 
        }
        return count;
    }
    int totalFemales(){
        int count = 0;
        for ( int i = 0; i < recordCount; i++) {
            if (studentList[i].sex == 'F') {
                count++;
    	}	
	}
    return count;
}
    // Age Statistics

    float meanAges(){
       int sum = 0;
        for (int i = 0; i < recordCount; i++) {
            sum = sum + studentList[i].age;
        }
        return (float) sum/ recordCount;
    }

    float  medianAges(){
        int length = recordCount;
        int a[length];

        for ( int i = 0; i < length; i++){
            a[i] = studentList[i].age;
        }

        for (int i = 0; i < length; i++){
            for( int j = 0; j < (length - 1); j++) {
                if (a[j] > a[j+1]){
                    int temp = a[j];
                    a[j] = a[j+1];
                    a[j+1] = temp;
            }
        }
    }

    if (length % 2 != 0){
        return a[length / 2];
    }
    else {
        return (a[(length - 1) / 2] +a[length/2])/2;
    }
}   
    int modeAges(){
		if (recordCount <= 0) {
			return 0;
		}
		
        int length = recordCount;
        int a[length];

        for ( int i = 0; i < length; i++){
            a[i] = studentList[i].age;
    }
        int highestValue = 0;    
        int highestCount = 0;

        for ( int i = 0; i < length; i++){
             int count = 0;

             for (int j = 0; j < length; j++)
                 if (a[j] == a[i]){
                    count++;
                 }
        if (count > highestCount){
            highestCount = count;
            highestValue = a[i];
            }
        }
        return highestValue;
    }

    // Top Academic Honor

    int valedictorian(){
        int top = 0;
        for (int i = 1; i < recordCount; i++){
            if (studentList[i].GWA < studentList[top].GWA){
                top = i;
            }
        }
            printf("Valedictorian: %s %s\n", studentList[top].firstName, studentList[top].lastName);
            return top;
        }    
    int gwa(int top){
            printf("GWA: %.2f\n", studentList[top].GWA);
            return 0;
}

    int latinCounter(){
        int summa = 0;
        int magna = 0;
        int cum = 0;
    
        for (int i = 0; i < recordCount; i++) {
            if (studentList[i].GWA >= 1.00 && studentList[i].GWA <= 1.20f) {
                summa++; 
            }
            else if (studentList[i].GWA > 1.20f && studentList[i].GWA <= 1.45f) {
                magna++; 
            }
            else if (studentList[i].GWA > 1.45f && studentList[i].GWA <= 1.75f) {
                cum++; 
            }
        }
        printf("Summa cum laude: %d\n", summa);
        printf("Magna cum laude: %d\n", magna);
        printf("Cum laude: %d\n", cum);
        printf("------------------------------\n");
        return 0;
}

// ---------------------
// Statistical Overview of Student Records
//
// Total Number of Students: 20
// Number of Males: 9
// Number of Females: 11
//
// Age Statistics (in Years)
// Mean Age: 18
// Median Age: 19
// Mode Age: 16
//
// Top Academic Honor
// Valedictorian: Izuku Midoriya
// GWA: 1.03
//
// Latin Honors Count
// Summa cum laude: 2
// Magna Cum laude: 2
// Cum laude: 7
// ---------------------

void writeRecordsToStream(FILE *fp) {
    for (int i = 0; i < recordCount; i++) {
        fprintf(fp, "%s,%s,%s,%c,%d,%s,%.2f\n",
                studentList[i].studentID,
                studentList[i].lastName,
                studentList[i].firstName,
                studentList[i].sex,
                studentList[i].age,
                studentList[i].course,
                studentList[i].GWA);
    }
}

void writeSummaryToStream(FILE *fp) {
    int top = 0, summa = 0, magna = 0, cum = 0;

    for (int i = 0; i < recordCount; i++) {
        if (studentList[i].GWA < studentList[top].GWA) {
            top = i;
        }
        if (studentList[i].GWA >= 1.00 && studentList[i].GWA <= 1.20) {
            summa++;
        } else if (studentList[i].GWA > 1.20 && studentList[i].GWA <= 1.45) {
            magna++;
        } else if (studentList[i].GWA > 1.45 && studentList[i].GWA <= 1.75) {
            cum++;
        }
    }

    fprintf(fp, "Statistical Overview of Students\n");
    fprintf(fp, "------------------------------\n");
    fprintf(fp, "Total Number of Students: %d\n", totalStudents());
    fprintf(fp, "Number of Males: %d\n", totalMales());
    fprintf(fp, "Number of Females: %d\n\n", totalFemales());

    fprintf(fp, "Age Statistics\n");
    fprintf(fp, "Mean Age: %.0f\n", meanAges());
    fprintf(fp, "Median Age: %.0f\n", medianAges());
    fprintf(fp, "Mode Age: %d\n\n", modeAges());

    fprintf(fp, "Top Academic Honor\n");
    fprintf(fp, "Valedictorian: %s %s\n", studentList[top].firstName, studentList[top].lastName);
    fprintf(fp, "GWA: %.2f\n\n", studentList[top].GWA);

    fprintf(fp, "Latin Honors Count\n");
    fprintf(fp, "Summa cum laude: %d\n", summa);
    fprintf(fp, "Magna cum laude: %d\n", magna);
    fprintf(fp, "Cum laude: %d\n", cum);
    fprintf(fp, "------------------------------\n");
}

int saveRecords(){
	
	int filechoice,	choice, ch;
	char newfile[30];
	
	printf("Do you want to save to a new file[1]? or APPEND to an existing file[2]?\n");
	while(1){
		printf("Enter choice: ");
   		int result = scanf("%d", &filechoice);
   		while ((ch = getchar()) != '\n' && ch != EOF); 
    	if (result != 1 || filechoice < 1 || filechoice > 2) {
       	 	printf("Invalid input\n");
        	continue;                                    
  		}	

   		break;                   
	}

	if(filechoice == 1){
		printf("Enter the name of new file: ");
		if(fgets(newfile, sizeof(newfile), stdin) == NULL)
			return 0;	
		newfile[strcspn(newfile, "\r\n")] = '\0';
		if(newfile[0] == '\0'){
			printf("File name cannot be blank\n");
			return 0;
		}
		
		FILE *fp = fopen(newfile, "r");
		if (fp != NULL){
			fclose(fp);
			printf("File already exists\n");
			return 0;
		}


		while (1) {
        		printf("What do you want to save?\n[1]  Updated Records\n[2] Sorted Records\n[3] Summary of Records\n");
        		int result = scanf("%d", &choice);
        		while ((ch = getchar()) != '\n' && ch != EOF);

        		if (result == EOF)
           			return 0;
       	 		if (result != 1 || choice < 1 || choice > 3) {
          			printf("Invalid input\n");
            			continue;
        		}
        		break;
  		}
		
		
		fp = fopen(newfile, "w");
		if(fp == NULL){
			printf("Could not open the file\n");
			return 0;
		}

		if (choice == 1)
			writeRecordsToStream(fp);

		else if (choice == 2) { 
			sortRecords();
			writeRecordsToStream(fp);
		}

		else if (choice ==3)
			writeSummaryToStream(fp); 

		fclose(fp); 
		printf("Saved to %s\n", newfile);
	}
	
	if(filechoice == 2){

		printf("Enter the name of the file: ");
		if(fgets(newfile, sizeof(newfile), stdin) == NULL)
			return 0;	
		newfile[strcspn(newfile, "\r\n")] = '\0';
		if(newfile[0] == '\0'){
			printf("File name cannot be blank\n");
			return 0;
        }
		FILE *fp = fopen(newfile, "r");
		if (fp == NULL){
			printf("File does not exist\n");
			return 0;
		}
		fclose(fp);

		while (1) {
        		printf("What do you want to append to the existing file?\n[1] Updated Records\n[2] Sorted Records\n[3] Summary of Records\n");
        		int result = scanf("%d", &choice);
        		while ((ch = getchar()) != '\n' && ch != EOF);

        		if (result == EOF)
           			return 0;
       	 		if (result != 1 || choice < 1 || choice > 3) {
          			printf("Invalid input\n");
            			continue;
        		}
        		break;
  		}
		
		fp = fopen(newfile, "a");
		if(fp == NULL){
			printf("Could not open the file\n");
			return 0;
		}

		if (choice == 1)
			writeRecordsToStream(fp);

		if (choice ==2) {
			sortRecords();
			writeRecordsToStream(fp);
		}

		if (choice ==3)
			writeSummaryToStream(fp);

		fclose(fp);
		printf("Saved to %s\n", newfile);
    }
    return 1; 
}


int menu(int menuNum){
    switch (menuNum){
        case 1:
            error(loadRecords());
            break;
        case 2:
            error(displayAllRecords());
            break;
        case 3:
            sortRecords();
            break;
        case 4:
            searchRecord();
            break;
        case 5:
            editRecord();
            break;
        case 6:
            error(addStudent());
            break;
        case 7:
            deleteRecord();
            break;
        case 8:
            summarizeRecords();
            break;
        case 9:
            saveRecords();
            break;
        default:
            printf("Please Enter Valid Function!\n");
    }
    return 0;
}

int main() {

    int num = 0;
    int ch;
    int loadResult = loadRecords();
    if(loadResult != 0 && loadResult != 3) {
        error(loadResult);
        return 1;
    }
    do {
        printf("Please Select the function to perform\n");
        printf("------------------------------\n");
        printf("[1] Load Records\n[2] Display All Records\n[3] Sort Records GWA or by LastName\n[4] Search Record by ID\n[5] Edit Record\n[6] Add a student\n[7] Delete a Record by ID\n[8] Statistical Overview\n[9] Save Records and Exit\n");
        printf("------------------------------\n");
    
        int result = scanf("%d", &num);
        while ((ch = getchar()) != '\n' && ch != EOF);
        if (result == EOF) break;
        if (result != 1 || num < 1 || num > 9) {
            printf("Invalid input\n");
            continue;
        }
        menu(num);
    } while (num != 9);

    free(studentList);
    studentList = NULL;
    return 0;
}
