/*
    INFO: Planned Extra Features
    
    1. Employee ID Sorter
    2. Duplicate Last Name Detector
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void addEmployee();
void viewEmployee();
void searchEmployee();
void updateEmployee();
void deleteEmployee();

void assignSchedule();
void viewSchedule();
void viewEmpSched();
void updateSched();
void deleteSched();

char empFile[] = "../res/employees.txt";
char tempFile[] = "../res/temp.txt";
char schedFile[] = "../res/schedules.txt";

int main(){

    int menuChoice = 0;

    do{

        printf("==========================================\n");
        printf("\tFAST FOOD SCHEDULER SYSTEM\n");
        printf("==========================================");
        printf("\n\n");
        printf("\tEMPLOYEE MANAGEMENT");
        printf("\n\n");
        printf("[1]  Add Employee \n");
        printf("[2]  View All Employees \n");
        printf("[3]  Search Employee \n");
        printf("[4]  Update Employee \n");
        printf("[5]  Delete Employee \n");
        printf("\n\n");
        printf("\tSCHEDULE MANAGEMENT");
        printf("\n\n");
        printf("[6]  Assign Employee Schedule \n");
        printf("[7]  View All Schedules \n");
        printf("[8]  View Employee Schedule\n");
        printf("[9]  Update Schedule\n");
        printf("[10] Delete Schedule\n");
        printf("\n\n");
        printf("SMART SCHEDULING FEATURES");
        printf("\n\n");
        printf("[11] Employee Availability Checker \n");
        printf("[12] Schedule Conflict Detector\n");
        printf("[13] Monthly Workload Tracker\n");
        printf("[14] Shift Coverage Checker\n");
        printf("\n\n");
        printf("\tREPORTS");
        printf("\n\n");
        printf("[15] View Schedule Reports\n");
        printf("[16] View Employee Work Summary\n");
        printf("\n\n");
        printf("[17] Exit");
        printf("\n\n");
        printf("==========================================\n");
        printf("Enter your choice: ");

        scanf("%d", &menuChoice);

        switch(menuChoice){

            case 1:
                addEmployee();
                break;
            case 2:
                viewEmployee();
                break;
            case 3:
                searchEmployee();
                break;
            case 4:
                updateEmployee();
                break;
            case 5:
                deleteEmployee();
                break;
            case 6:
                assignSchedule();
                break;
            case 7:
                viewSchedule();
                break;
            case 8:
                viewEmpSched();
                break;
            case 9:
                updateSched();
                break;
            case 10:
                deleteSched();
                break;
            case 17:
                printf("Closing the system...");
                break;
            default:
                printf("Invalid Choice! Try again!");      

        }

    } while (menuChoice != 17);

}

void addEmployee(){

    int c;
    int empID = 0;
    char name[50];
    char line[50];

    while((c = getchar()) != '\n' && c != EOF);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d", &empID);

    }

    fclose(employeeRead);

    empID++;

    FILE *employee = fopen(empFile, "a");

    printf("Enter Employee Name (Last Name, First Name): ");
    if(fgets(name, sizeof(name), stdin) != NULL){

        name[strcspn(name, "\n")] = '\0';

    }

    fprintf(employee, "%d, %s\n", empID, name);

    fclose(employee);

}

void viewEmployee(){

    int empID;
    char name[50];
    char line[50];
    char temp[10];

    printf("ID:\tName:\n");

    FILE *employeeRead = fopen(empFile, "r");

    if(employeeRead == NULL){

        printf("No Employees Found!");
        return;

    }

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);
        printf("%d\t%s\n", empID, name);

    }

    fclose(employeeRead);
}

//TODO: Make a "Not Found" warning on the search and delete features

void searchEmployee(){

// TODO: If there is a duplicate last name, show all the duplicates

    int empID;
    char targetLastName[50];
    char firstName[50];
    char lastName[50];
    char line[50];

    printf("Enter Employee Last Name: ");
    scanf("%s", targetLastName);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        int result = strcmp(lastName, targetLastName);

        if(result == 0){

            printf("ID:\tName:\n");
            printf("%d\t%s, %s\n", empID, lastName, firstName);
            return;

        }

    }

    printf("Employee Not Found!");
    
    fclose(employeeRead);

}

void updateEmployee(){

    int empID;
    int targetID;
    int choice;
    char firstName[50];
    char lastName[50];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        if(empID == targetID){

            printf("ID:\tName:\n");
            printf("%d\t%s, %s\n", empID, lastName, firstName);
            printf("\n[1] Name\n");
            printf("Choose information to update: ");
            scanf("%d", &choice);

            switch(choice){

                case 1:

                    char newFirstName[50];
                    char newLastName[50];

                    printf("Enter Employee Name (Last Name, First Name): ");
                    scanf(" %49[^,], %49[^\n]", &newLastName, &newFirstName);
                    strcpy(firstName, newFirstName);
                    strcpy(lastName, newLastName);
                    break;

            }

            fprintf(employeeTemp, "%d, %s, %s\n", empID, lastName, firstName);

        } else {

            fputs(line, employeeTemp);

        }

    }

    fclose(employeeTemp); 
    fclose(employeeRead);

    remove(empFile);
    rename(tempFile, empFile);

}

void deleteEmployee(){

    int empID;
    int targetID;
    char lastName[50];
    char firstName[50];
    char line[50];

    printf("Enter Employee ID to delete: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");
    FILE *employeeTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^,], %49[^\n]", &empID, &lastName, &firstName);

        if(empID != targetID){

            fputs(line, employeeTemp);

        }

    }

    fclose(employeeRead);
    fclose(employeeTemp);

    remove(empFile);
    rename(tempFile, empFile);

    printf("Employee %d deleted!\n", empID);

}

void assignSchedule(){

    int empID;
    int targetID;
    int schedID = 1000;
    char name[50];
    char day[15];
    char start[15];
    char end[15];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    printf("Enter Day: ");
    scanf("%s", day);

    printf("Enter Start Time (e.g 8:00): ");
    scanf(" %49[^\n]", start);

    printf("Enter End Time (e.g 17:00): ");
    scanf(" %49[^\n]", end);

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%*d, %d", &schedID);

    }

    fclose(schedRead);

    schedID++;

    FILE *schedWrite = fopen(schedFile, "a");

    fprintf(schedWrite, "%d, %d, %s, %s - %s\n", empID, schedID, day, start, end);

    fclose(schedWrite);

}

void viewSchedule(){

    int empID;
    int schedID;
    char day[15];
    char time[30];
    char line[50];

    printf("========== ALL EMPLOYEE SCHEDULES ==========");
    printf("\n\n");
    printf("ID    EMPLOYEE ID    DAY          TIME\n");

    FILE *schedRead = fopen(schedFile, "r");

    if(!schedRead){

        printf("No Employee Schedules Found!");
        return;
        
    }

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %d, %19[^,], %19[^\n]", &empID, &schedID, &day, &time);

        printf("%-6d %-14d %-12s %s\n", empID, schedID, day, time);

    }

    fclose(schedRead);

}

void viewEmpSched(){

    int empID;
    int targetID;
    char name[50];
    char day[15];
    char time[30];
    char line[50];

    printf("Enter Employee ID: ");
    scanf("%d", &targetID);

    FILE *employeeRead = fopen(empFile, "r");

    while(fgets(line, sizeof(line), employeeRead) != NULL){

        sscanf(line, "%d, %49[^\n]", &empID, &name);

        if(targetID == empID){

            printf("\nEmployee: %s\n\n", name);
            break;

        }

    }

    fclose(employeeRead);

    printf("DAY          WORKING HOURS\n");

    FILE *schedRead = fopen(schedFile, "r");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %*d, %14[^,], %29[^\n]", &empID, &day, &time);

        if(empID == targetID){

            printf("%-12s %s\n", day, time);

        }

    }

    fclose(schedRead);
    

}

void updateSched(){

    int empID;
    int schedID;
    int targetID;
    char day[15];
    char time[30];
    char line[50];

    printf("========== UPDATE SCHEDULE ==========");
    printf("\n\n");
    printf("Enter Schedule ID: ");
    scanf("%d", &targetID);

    FILE *schedRead = fopen(schedFile, "r");
    FILE *schedTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%d, %d, %14[^,], %29[^\n]", &empID, &schedID, &day, &time);

        if(schedID == targetID){

            char newDay[15];
            char newStart[15];
            char newEnd[15];
            char newTime[30];

            printf("Current Schedule:\n");
            printf("%s, %s", day, time);
            printf("\n\n");

            printf("Enter New Day: ");
            scanf("%s", newDay);

            printf("Enter New Start Time (e.g. 8:00): ");
            scanf(" %14[^\n]", newStart);

            printf("Enter New End Time (e.g. 17:00): ");
            scanf(" %14[^\n]", newEnd);

            strcpy(day, newDay);
            
            sprintf(newTime, "%s - %s", newStart, newEnd);

            strcpy(time, newTime);

            fprintf(schedTemp, "%d, %d, %s, %s", empID, schedID, day, time);

        } else {

            fputs(line, schedTemp);

        }

    }

    fclose(schedTemp);
    fclose(schedRead);

    remove(schedFile);
    rename(tempFile, schedFile);

}

void deleteSched(){

    int schedID;
    int targetID;
    char day[15];
    char time[30];
    char line[50];
    
    printf("========== DELETE SCHEDULE ==========");
    printf("\n\n");

    printf("Enter Schedule ID: ");
    scanf("%d", &targetID);

    FILE *schedRead = fopen(schedFile, "r");
    FILE *schedTemp = fopen(tempFile, "w");

    while(fgets(line, sizeof(line), schedRead) != NULL){

        sscanf(line, "%*d, %d, %14[^,], %29[^\n]", &schedID, &day, &time);

        if(schedID != targetID){

            fputs(line, schedTemp);

        }
    }

    fclose(schedTemp);
    fclose(schedRead);

    remove(schedFile);
    rename(tempFile, schedFile);

}