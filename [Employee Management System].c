#ifndef EMS_H
#define EMS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    int age;
    char phone[20];
    char email[50];
    int roleID;
};

struct JobRole
{
    int roleID;
    char roleName[50];
    float salary;
};

void employeeMenu();
void addEmployee();
void viewEmployees();
void searchEmployee();
void updateEmployee();
void deleteEmployee();

void jobRoleMenu();
void addJobRole();
void viewJobRoles();
void searchJobRole();
void updateJobRole();
void deleteJobRole();

void attendanceMenu();
void markAttendance();
void viewAttendance();
void searchAttendance();

void smartShiftMenu();
void assignShift();
void viewShifts();
void searchShift();
void updateShift();

void payrollMenu();
void generatePayroll();
void viewPayroll();
void searchPayroll();

void fairPayMenu();
void viewSalaryBreakdown();
void searchFairPay();
void viewAllFairPay();

void grievanceMenu();

void skillMenu();

void emergencyMenu();

void reportsMenu();

#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int main()
{
    int choice;
    do
    {
        printf("     EMPLOYEE MANAGEMENT SYSTEM     \n");

        printf("1. Employee Management\n");
        printf("2. Job Role Management\n");
        printf("3. Attendance Management\n");
        printf("4. SmartShift Management\n");
        printf("5. Payroll Management\n");
        printf("6. FairPay System\n");
        printf("7. Grievance Management\n");
        printf("8. Skill & Growth Tracker\n");
        printf("9. Emergency Support\n");
        printf("10. Reports Management\n");
        printf("0. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                employeeMenu();
                break;
            case 2:
                jobRoleMenu();
                break;
            case 3:
                attendanceMenu();
                break;
            case 4:
                smartShiftMenu();
                break;
            case 5:
                payrollMenu();
                break;
            case 6:
                fairPayMenu();
                break;
            case 7:
                grievanceMenu();
                break;
            case 8:
                skillMenu();
                break;
            case 9:
                emergencyMenu();
                break;
            case 10:
                reportsMenu();
                break;
            case 0:
                printf("\nThank you for using this system..\n");
                printf("Program Closed Successfully.\n");
                break;
            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while(choice != 0);
    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int employeeExists(int id)
{
    FILE *fp;
    char data[200];
    int fileID;

    fp = fopen("data/employees.txt", "r");

    if (fp == NULL)
        return 0;

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d", &fileID) == 1 && fileID == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int replaceEmployeeFile()
{
    remove("data/employees.bak");

    if (rename("data/employees.txt", "data/employees.bak") != 0)
        return 0;

    if (rename("data/temp.txt", "data/employees.txt") != 0)
    {
        rename("data/employees.bak", "data/employees.txt");
        return 0;
    }

    remove("data/employees.bak");
    return 1;
}

void addEmployee()
{
    struct Employee e;
    FILE *fp;

    printf("Enter ID: ");
    scanf("%d", &e.id);

    if (employeeExists(e.id))
    {
        printf("Employee ID Already Exists!\n");
        return;
    }

    fp = fopen("data/employees.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening data/employees.txt!\n");
        return;
    }

    printf("Enter Name: ");
    scanf("%49s", e.name);

    printf("Enter Age: ");
    scanf("%d", &e.age);

    printf("Enter Phone: ");
    scanf("%19s", e.phone);

    printf("Enter Email: ");
    scanf("%49s", e.email);

    printf("Enter Role ID: ");
    scanf("%d", &e.roleID);

    fprintf(fp, "%d|%s|%d|%s|%s|%d\n",
            e.id, e.name, e.age, e.phone, e.email, e.roleID);

    fclose(fp);

    printf("Employee Added!\n");
}

void viewEmployees()
{
    FILE *fp;
    char data[200];

    fp = fopen("data/employees.txt", "r");

    if (fp == NULL)
    {
        printf("No Employee Found!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
        printf("%s", data);

    fclose(fp);
}

void searchEmployee()
{
    FILE *fp;
    char data[200];
    int id, found = 0;

    printf("Enter ID: ");
    scanf("%d", &id);

    fp = fopen("data/employees.txt", "r");

    if (fp == NULL)
    {
        printf("Employee Not Found!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        int fileID;

        if (sscanf(data, "%d", &fileID) == 1 && fileID == id)
        {
            printf("%s", data);
            found = 1;
            break;
        }
    }

    if (found == 0)
        printf("Employee Not Found!\n");

    fclose(fp);
}

void updateEmployee()
{
    FILE *fp, *temp;
    char data[200], name[50], phone[20], email[50];
    int id, fileID, age, roleID, found = 0;

    printf("Enter ID: ");
    scanf("%d", &id);

    fp = fopen("data/employees.txt", "r");

    if (fp == NULL)
    {
        printf("Employee Not Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error opening file!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d", &fileID) != 1)
        {
            fprintf(temp, "%s", data);
            continue;
        }

        if (fileID == id)
        {
            printf("New Name: ");
            scanf("%49s", name);

            printf("New Age: ");
            scanf("%d", &age);

            printf("New Phone: ");
            scanf("%19s", phone);

            printf("New Email: ");
            scanf("%49s", email);

            printf("New Role ID: ");
            scanf("%d", &roleID);

            fprintf(temp, "%d|%s|%d|%s|%s|%d\n",
                    id, name, age, phone, email, roleID);

            found = 1;
        }
        else
        {
            fprintf(temp, "%s", data);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (replaceEmployeeFile())
            printf("Employee Updated!\n");
        else
            printf("Error Updating Employee File!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("Employee Not Found!\n");
    }
}

void deleteEmployee()
{
    FILE *fp, *temp;
    char data[200];
    int id, fileID, found = 0;

    printf("Enter ID: ");
    scanf("%d", &id);

    fp = fopen("data/employees.txt", "r");

    if (fp == NULL)
    {
        printf("Employee Not Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error opening file!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d", &fileID) != 1)
        {
            fprintf(temp, "%s", data);
            continue;
        }

        if (fileID == id)
            found = 1;
        else
            fprintf(temp, "%s", data);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (replaceEmployeeFile())
            printf("Employee Deleted!\n");
        else
            printf("Error Updating Employee File!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("Employee Not Found!\n");
    }
}
void employeeMenu()
{
    int choice;

    do
    {
        printf("\n EMPLOYEE MANAGEMENT \n");
        printf("1. Add Employee\n");
        printf("2. View Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                viewEmployees();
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

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid Choice! Try Again.\n");
        }

    } while(choice != 0);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addJobRole();
void viewJobRoles();
void searchJobRole();
void updateJobRole();
void deleteJobRole();
void jobRoleMenu();

int replaceJobRoleFile()
{
    remove("data/jobroles.bak");

    if (rename("data/jobroles.txt", "data/jobroles.bak") != 0)
        return 0;

    if (rename("data/jobroles_temp.txt", "data/jobroles.txt") != 0)
    {
        rename("data/jobroles.bak", "data/jobroles.txt");
        return 0;
    }

    remove("data/jobroles.bak");

    return 1;
}

void addJobRole()
{
    struct JobRole r;
    FILE *fp;

    printf("Enter Role ID: ");
    scanf("%d", &r.roleID);

    fp = fopen("data/jobroles.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening data/jobroles.txt!\n");
        return;
    }

    printf("Enter Role Name: ");
    scanf("%49s", r.roleName);

    printf("Enter Salary: ");
    scanf("%f", &r.salary);

    fprintf(fp, "%d|%s|%.2f\n",
            r.roleID, r.roleName, r.salary);

    fclose(fp);

    printf("Job Role Added!\n");
}

void viewJobRoles()
{
    FILE *fp;
    char data[100];

    fp = fopen("data/jobroles.txt", "r");

    if (fp == NULL)
    {
        printf("No Job Role Found!\n");
        return;
    }

    printf("\n JOB ROLE LIST \n");

    while (fgets(data, sizeof(data), fp))
    {
        printf("%s", data);
    }

    fclose(fp);
}

void searchJobRole()
{
    FILE *fp;
    char data[100];
    int id, fileID, found = 0;

    printf("Enter Role ID: ");
    scanf("%d", &id);

    fp = fopen("data/jobroles.txt", "r");

    if (fp == NULL)
    {
        printf("Job Role Not Found!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d|", &fileID) == 1)
        {
            if (fileID == id)
            {
                printf("\nJob Role Found:\n");
                printf("%s", data);
                found = 1;
                break;
            }
        }
    }

    if (found == 0)
        printf("Job Role Not Found!\n");

    fclose(fp);
}

void updateJobRole()
{
    FILE *fp, *temp;
    char data[100], name[50];
    int id, fileID, found = 0;
    float salary;

    printf("Enter Role ID: ");
    scanf("%d", &id);

    fp = fopen("data/jobroles.txt", "r");

    if (fp == NULL)
    {
        printf("Job Role Not Found!\n");
        return;
    }

    temp = fopen("data/jobroles_temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error opening temporary file!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d|", &fileID) == 1 && fileID == id)
        {
            printf("New Role Name: ");
            scanf("%49s", name);

            printf("New Salary: ");
            scanf("%f", &salary);

            fprintf(temp, "%d|%s|%.2f\n",
                    id, name, salary);

            found = 1;
        }
        else
        {
            fprintf(temp, "%s", data);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (replaceJobRoleFile())
            printf("Job Role Updated!\n");
        else
            printf("Error Updating Job Role File!\n");
    }
    else
    {
        remove("data/jobroles_temp.txt");
        printf("Job Role Not Found!\n");
    }
}

void deleteJobRole()
{
    FILE *fp, *temp;
    char data[100];
    int id, fileID, found = 0;

    printf("Enter Role ID: ");
    scanf("%d", &id);

    fp = fopen("data/jobroles.txt", "r");

    if (fp == NULL)
    {
        printf("Job Role Not Found!\n");
        return;
    }

    temp = fopen("data/jobroles_temp.txt", "w");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Error opening temporary file!\n");
        return;
    }

    while (fgets(data, sizeof(data), fp))
    {
        if (sscanf(data, "%d|", &fileID) == 1 && fileID == id)
        {
            found = 1;
        }
        else
        {
            fprintf(temp, "%s", data);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (replaceJobRoleFile())
            printf("Job Role Deleted!\n");
        else
            printf("Error Updating Job Role File!\n");
    }
    else
    {
        remove("data/jobroles_temp.txt");
        printf("Job Role Not Found!\n");
    }
}

/* JOB ROLE MENU */

void jobRoleMenu()
{
    int choice;

    do
    {
        printf("\n JOB ROLE MANAGEMENT \n");
        printf("1. Add Job Role\n");
        printf("2. View Job Roles\n");
        printf("3. Search Job Role\n");
        printf("4. Update Job Role\n");
        printf("5. Delete Job Role\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addJobRole();
                break;

            case 2:
                viewJobRoles();
                break;

            case 3:
                searchJobRole();
                break;

            case 4:
                updateJobRole();
                break;

            case 5:
                deleteJobRole();
                break;

            case 0:
                printf("Returning to Main Menu...\n");
                break;

            default:
                printf("Invalid Choice! Try Again.\n");
        }

    } while(choice != 0);
}

#define ATTENDANCE_FILE "data/attendance.txt"

struct Attendance
{
    int employeeID;
    char date[15];
    char status[15];
};

void attendanceMenu()
{
    int choice;

    do
    {
        printf("\n ATTENDANCE MANAGEMENT \n");
        printf("1. Mark Attendance\n");
        printf("2. View Attendance\n");
        printf("3. Search Attendance\n");
        printf("0. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: markAttendance(); break;
            case 2: viewAttendance(); break;
            case 3: searchAttendance(); break;
            case 0: printf(" Returning to Main Menu \n"); break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 0);
}

void markAttendance()
{
    FILE *fp;
    struct Attendance a, temp;
    int found = 0;

    printf("\nEnter Employee ID: ");
    scanf("%d", &a.employeeID);

    if(a.employeeID <= 0)
    {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%14s", a.date);

    printf("Enter Status (Present/Absent/Leave): ");
    scanf("%14s", a.status);

    if(strcmp(a.status, "Present") != 0 &&
       strcmp(a.status, "Absent") != 0 &&
       strcmp(a.status, "Leave") != 0)
    {
        printf("\nInvalid Status!\n");
        return;
    }

    if(strlen(a.date) != 10 ||
       a.date[2] != '-' || a.date[5] != '-')
    {
        printf("\nInvalid Date Format! Use DD-MM-YYYY.\n");
        return;
    }

    fp = fopen(ATTENDANCE_FILE, "r");

    if(fp != NULL)
    {
        while(fscanf(fp, "%d %14s %14s",
                     &temp.employeeID,
                     temp.date,
                     temp.status) == 3)
        {
            if(temp.employeeID == a.employeeID &&
               strcmp(temp.date, a.date) == 0)
            {
                found = 1;
                break;
            }
        }

        fclose(fp);
    }

    if(found)
    {
        printf("\nAttendance already exists for this employee and date!\n");
        return;
    }

    fp = fopen(ATTENDANCE_FILE, "a");

    if(fp == NULL)
    {
        printf("\nFile cannot be opened!\n");
        return;
    }

    fprintf(fp, "%d %s %s\n",
            a.employeeID,
            a.date,
            a.status);

    fclose(fp);

    printf("\nAttendance Marked Successfully!\n");
}

void viewAttendance()
{
    FILE *fp;
    struct Attendance a;
    int count = 0;

    fp = fopen(ATTENDANCE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo Attendance Records Found!\n");
        return;
    }

    printf("\n ATTENDANCE RECORDS \n");
    printf("%-15s %-15s %-15s\n",
           "Employee ID", "Date", "Status");

    while(fscanf(fp, "%d %14s %14s",
                 &a.employeeID,
                 a.date,
                 a.status) == 3)
    {
        printf("%-15d %-15s %-15s\n",
               a.employeeID,
               a.date,
               a.status);

        count++;
    }

    if(count == 0)
    {
        printf("No Records Available!\n");
    }

    fclose(fp);
}

void searchAttendance()
{
    FILE *fp;
    struct Attendance a;
    int searchID, found = 0;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &searchID);

    fp = fopen(ATTENDANCE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nAttendance File Not Found!\n");
        return;
    }

    printf("\n SEARCH RESULT \n");
    printf("%-15s %-15s %-15s\n",
           "Employee ID", "Date", "Status");

    while(fscanf(fp, "%d %14s %14s",
                 &a.employeeID,
                 a.date,
                 a.status) == 3)
    {
        if(a.employeeID == searchID)
        {
            printf("%-15d %-15s %-15s\n",
                   a.employeeID,
                   a.date,
                   a.status);

            found = 1;
        }
    }

    if(!found)
    {
        printf("\nNo Attendance Record Found for Employee ID %d!\n",
               searchID);
    }

    fclose(fp);
}

#define SHIFT_FILE "data/shifts.txt"

struct Shift
{
    int employeeID;
    char shiftName[20];
    char startTime[15];
    char endTime[15];
};

void smartShiftMenu()
{
    int choice;

    do
    {
        printf("\n SMARTSHIFT MANAGEMENT \n");
        printf("1. Assign Shift\n");
        printf("2. View All Shifts\n");
        printf("3. Search Shift\n");
        printf("4. Update Shift\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: assignShift(); break;
            case 2: viewShifts(); break;
            case 3: searchShift(); break;
            case 4: updateShift(); break;
            case 0: printf("\nReturning to Main Menu...\n"); break;
            default: printf("\nInvalid Choice!\n");
        }

    } while(choice != 0);
}

void assignShift()
{
    FILE *fp;
    struct Shift s, temp;
    int found = 0;

    printf("\nEnter Employee ID: ");
    scanf("%d", &s.employeeID);

    if(s.employeeID <= 0)
    {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    fp = fopen(SHIFT_FILE, "r");

    if(fp != NULL)
    {
        while(fscanf(fp, "%d %19s %14s %14s",
                     &temp.employeeID,
                     temp.shiftName,
                     temp.startTime,
                     temp.endTime) == 4)
        {
            if(temp.employeeID == s.employeeID)
            {
                found = 1;
                break;
            }
        }

        fclose(fp);
    }

    if(found)
    {
        printf("\nEmployee Already Has a Shift!\n");
        printf("Use Update Shift Option to Change It.\n");
        return;
    }

    printf("\nAvailable Shifts:\n");
    printf("1. Morning\n");
    printf("2. Evening\n");
    printf("3. Night\n");

    printf("Enter Shift Name: ");
    scanf("%19s", s.shiftName);

    if(strcmp(s.shiftName, "Morning") != 0 &&
       strcmp(s.shiftName, "Evening") != 0 &&
       strcmp(s.shiftName, "Night") != 0)
    {
        printf("\nInvalid Shift Name!\n");
        return;
    }

    printf("Enter Start Time (e.g. 09:00): ");
    scanf("%14s", s.startTime);

    printf("Enter End Time (e.g. 17:00): ");
    scanf("%14s", s.endTime);

    fp = fopen(SHIFT_FILE, "a");

    if(fp == NULL)
    {
        printf("\nFile Cannot Be Opened!\n");
        return;
    }

    fprintf(fp, "%d %s %s %s\n",
            s.employeeID,
            s.shiftName,
            s.startTime,
            s.endTime);

    fclose(fp);

    printf("\nShift Assigned Successfully!\n");
}

void viewShifts()
{
    FILE *fp;
    struct Shift s;
    int count = 0;

    fp = fopen(SHIFT_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo Shift Records Found!\n");
        return;
    }

    printf("\n ALL EMPLOYEE SHIFTS \n");
    printf("%-15s %-15s %-15s %-15s\n",
           "Employee ID",
           "Shift",
           "Start Time",
           "End Time");

    while(fscanf(fp, "%d %19s %14s %14s",
                 &s.employeeID,
                 s.shiftName,
                 s.startTime,
                 s.endTime) == 4)
    {
        printf("%-15d %-15s %-15s %-15s\n",
               s.employeeID,
               s.shiftName,
               s.startTime,
               s.endTime);

        count++;
    }

    if(count == 0)
    {
        printf("\nNo Records Available!\n");
    }

    fclose(fp);
}

void searchShift()
{
    FILE *fp;
    struct Shift s;
    int searchID, found = 0;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &searchID);

    fp = fopen(SHIFT_FILE, "r");

    if(fp == NULL)
    {
        printf("\nShift File Not Found!\n");
        return;
    }

    while(fscanf(fp, "%d %19s %14s %14s",
                 &s.employeeID,
                 s.shiftName,
                 s.startTime,
                 s.endTime) == 4)
    {
        if(s.employeeID == searchID)
        {
            printf("\n SHIFT DETAILS \n");

            printf("Employee ID : %d\n", s.employeeID);
            printf("Shift Name  : %s\n", s.shiftName);
            printf("Start Time  : %s\n", s.startTime);
            printf("End Time    : %s\n", s.endTime);

            found = 1;
        }
    }

    if(!found)
    {
        printf("\nNo Shift Found for Employee ID %d!\n", searchID);
    }

    fclose(fp);
}

void updateShift()
{
    FILE *fp, *tempFile;
    struct Shift s;
    int searchID, found = 0;

    printf("\nEnter Employee ID to Update Shift: ");
    scanf("%d", &searchID);

    fp = fopen(SHIFT_FILE, "r");

    if(fp == NULL)
    {
        printf("\nShift File Not Found!\n");
        return;
    }

    tempFile = fopen("data/temp.txt", "w");

    if(tempFile == NULL)
    {
        printf("\nTemporary File Cannot Be Created!\n");
        fclose(fp);
        return;
    }

    while(fscanf(fp, "%d %19s %14s %14s",
                 &s.employeeID,
                 s.shiftName,
                 s.startTime,
                 s.endTime) == 4)
    {
        if(s.employeeID == searchID)
        {
            found = 1;

            printf("\nCurrent Shift: %s\n", s.shiftName);

            printf("\nAvailable Shifts:\n");
            printf("1. Morning\n");
            printf("2. Evening\n");
            printf("3. Night\n");

            printf("Enter New Shift Name: ");
            scanf("%19s", s.shiftName);

            if(strcmp(s.shiftName, "Morning") != 0 &&
               strcmp(s.shiftName, "Evening") != 0 &&
               strcmp(s.shiftName, "Night") != 0)
            {
                printf("\nInvalid Shift Name!\n");
                fclose(fp);
                fclose(tempFile);
                remove("data/temp.txt");
                return;
            }

            printf("Enter New Start Time: ");
            scanf("%14s", s.startTime);

            printf("Enter New End Time: ");
            scanf("%14s", s.endTime);
        }

        fprintf(tempFile, "%d %s %s %s\n",
                s.employeeID,
                s.shiftName,
                s.startTime,
                s.endTime);
    }

    fclose(fp);
    fclose(tempFile);

    if(found)
    {
        if(rename(SHIFT_FILE, "data/backup.txt") == 0)
        {
            if(rename("data/temp.txt", SHIFT_FILE) == 0)
            {
                remove("data/backup.txt");
                printf("\nShift Updated Successfully!\n");
            }
            else
            {
                rename("data/backup.txt", SHIFT_FILE);
                remove("data/temp.txt");
                printf("\nError Updating Shift File!\n");
            }
        }
        else
        {
            remove("data/temp.txt");
            printf("\nError Creating Backup File!\n");
        }
    }
    else
    {
        remove("data/temp.txt");
        printf("\nEmployee ID Not Found!\n");
    }
}



#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PAYROLL_FILE "data/payroll.txt"

struct Payroll
{
    int employeeID;
    char monthYear[10];
    float basicSalary;
    int absentDays;
    float absentDeduction;
    float bonus;
    float otherDeduction;
    float netSalary;
};

void payrollMenu()
{
    int choice;

    do
    {
        printf("\n PAYROLL MANAGEMENT \n");
        printf("1. Generate Payroll\n");
        printf("2. View All Payroll Records\n");
        printf("3. Search Payroll\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: generatePayroll(); break;
            case 2: viewPayroll(); break;
            case 3: searchPayroll(); break;
            case 0: printf("\nReturning to Main Menu...\n"); break;
            default: printf("\nInvalid Choice!\n");
        }

    } while(choice != 0);
}

void generatePayroll()
{
    FILE *fp, *attendanceFile;
    struct Payroll p, temp;
    int found = 0;
    int attendanceID;
    char date[15];
    char status[15];
    int month, year;

    printf("\nEnter Employee ID: ");
    scanf("%d", &p.employeeID);

    if(p.employeeID <= 0)
    {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    printf("Enter Payroll Month (MM-YYYY): ");
    scanf("%9s", p.monthYear);

    if(strlen(p.monthYear) != 7 || p.monthYear[2] != '-')
    {
        printf("\nInvalid Month Format! Use MM-YYYY.\n");
        return;
    }

    for(int i = 0; i < 7; i++)
    {
        if(i != 2 && (p.monthYear[i] < '0' || p.monthYear[i] > '9'))
        {
            printf("\nInvalid Month Format!\n");
            return;
        }
    }

    month = atoi(p.monthYear);
    year = atoi(p.monthYear + 3);

    if(month < 1 || month > 12 || year == 0)
    {
        printf("\nInvalid Month or Year!\n");
        return;
    }

    fp = fopen(PAYROLL_FILE, "r");

    if(fp != NULL)
    {
        while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                     &temp.employeeID,
                     temp.monthYear,
                     &temp.basicSalary,
                     &temp.absentDays,
                     &temp.absentDeduction,
                     &temp.bonus,
                     &temp.otherDeduction,
                     &temp.netSalary) == 8)
        {
            if(temp.employeeID == p.employeeID &&
               strcmp(temp.monthYear, p.monthYear) == 0)
            {
                found = 1;
                break;
            }
        }

        fclose(fp);
    }

    if(found)
    {
        printf("\nPayroll Already Generated for This Employee and Month!\n");
        return;
    }

    printf("Enter Basic Salary: ");
    scanf("%f", &p.basicSalary);

    if(p.basicSalary <= 0)
    {
        printf("\nInvalid Basic Salary!\n");
        return;
    }

    p.absentDays = 0;

    attendanceFile = fopen(ATTENDANCE_FILE, "r");

    if(attendanceFile == NULL)
    {
        printf("\nAttendance File Not Found!\n");
        return;
    }

    while(fscanf(attendanceFile, "%d %14s %14s",
                 &attendanceID, date, status) == 3)
    {
        if(attendanceID == p.employeeID &&
           strcmp(status, "Absent") == 0 &&
           strlen(date) >= 10 &&
           strcmp(date + 3, p.monthYear) == 0)
        {
            p.absentDays++;
        }
    }

    fclose(attendanceFile);

    p.absentDeduction = (p.basicSalary / 30.0) * p.absentDays;

    printf("\nTotal Absent Days: %d\n", p.absentDays);
    printf("Absent Deduction: %.2f\n", p.absentDeduction);

    printf("\nEnter Bonus Amount: ");
    scanf("%f", &p.bonus);

    printf("Enter Other Deduction Amount: ");
    scanf("%f", &p.otherDeduction);

    if(p.bonus < 0 || p.otherDeduction < 0)
    {
        printf("\nInvalid Bonus or Deduction Amount!\n");
        return;
    }

    p.netSalary = p.basicSalary
                  - p.absentDeduction
                  + p.bonus
                  - p.otherDeduction;

    if(p.netSalary < 0)
    {
        printf("\nTotal Deduction Exceeds Salary and Bonus!\n");
        return;
    }

    fp = fopen(PAYROLL_FILE, "a");

    if(fp == NULL)
    {
        printf("\nPayroll File Cannot Be Opened!\n");
        return;
    }

    fprintf(fp, "%d %s %.2f %d %.2f %.2f %.2f %.2f\n",
            p.employeeID,
            p.monthYear,
            p.basicSalary,
            p.absentDays,
            p.absentDeduction,
            p.bonus,
            p.otherDeduction,
            p.netSalary);

    fclose(fp);

    printf("\n PAYROLL GENERATED SUCCESSFULLY \n");

    printf("Employee ID       : %d\n", p.employeeID);
    printf("Month             : %s\n", p.monthYear);
    printf("Basic Salary      : %.2f\n", p.basicSalary);
    printf("Absent Days       : %d\n", p.absentDays);
    printf("Absent Deduction  : %.2f\n", p.absentDeduction);
    printf("Bonus             : %.2f\n", p.bonus);
    printf("Other Deduction   : %.2f\n", p.otherDeduction);
    printf("Net Salary        : %.2f\n", p.netSalary);
}

void viewPayroll()
{
    FILE *fp;
    struct Payroll p;
    int count = 0;

    fp = fopen(PAYROLL_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo Payroll Records Found!\n");
        return;
    }

    printf("\n ALL PAYROLL RECORDS \n");

    printf("%-10s %-10s %-12s %-10s %-12s\n",
           "ID", "Month", "Basic", "Absent", "Net Salary");

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &p.employeeID,
                 p.monthYear,
                 &p.basicSalary,
                 &p.absentDays,
                 &p.absentDeduction,
                 &p.bonus,
                 &p.otherDeduction,
                 &p.netSalary) == 8)
    {
        printf("%-10d %-10s %-12.2f %-10d %-12.2f\n",
               p.employeeID,
               p.monthYear,
               p.basicSalary,
               p.absentDays,
               p.netSalary);

        count++;
    }

    if(count == 0)
        printf("\nNo Records Available!\n");

    fclose(fp);
}

void searchPayroll()
{
    FILE *fp;
    struct Payroll p;
    int searchID, found = 0;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &searchID);

    fp = fopen(PAYROLL_FILE, "r");

    if(fp == NULL)
    {
        printf("\nPayroll File Not Found!\n");
        return;
    }

    printf("\n SEARCH RESULT \n");

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &p.employeeID,
                 p.monthYear,
                 &p.basicSalary,
                 &p.absentDays,
                 &p.absentDeduction,
                 &p.bonus,
                 &p.otherDeduction,
                 &p.netSalary) == 8)
    {
        if(p.employeeID == searchID)
        {
            printf("\n PAYROLL DETAILS \n");

            printf("Employee ID      : %d\n", p.employeeID);
            printf("Month            : %s\n", p.monthYear);
            printf("Basic Salary     : %.2f\n", p.basicSalary);
            printf("Absent Days      : %d\n", p.absentDays);
            printf("Absent Deduction : %.2f\n", p.absentDeduction);
            printf("Bonus            : %.2f\n", p.bonus);
            printf("Other Deduction  : %.2f\n", p.otherDeduction);
            printf("Net Salary       : %.2f\n", p.netSalary);

            found = 1;
        }
    }

    if(!found)
    {
        printf("\nNo Payroll Record Found for Employee ID %d!\n", searchID);
    }

    fclose(fp);
}


#include <stdio.h>
#include <string.h>

#define FAIRPAY_FILE "data/payroll.txt"

struct FairPay
{
    int employeeID;
    char monthYear[10];
    float basicSalary;
    int absentDays;
    float absentDeduction;
    float bonus;
    float otherDeduction;
    float netSalary;
};

void fairPayMenu()
{
    int choice;

    do
    {
        printf("\n FAIRPAY MANAGEMENT \n");
        printf("1. View Salary Breakdown\n");
        printf("2. Search Employee Salary\n");
        printf("3. View All Salary Reports\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: viewSalaryBreakdown(); break;
            case 2: searchFairPay(); break;
            case 3: viewAllFairPay(); break;
            case 0: printf("\nReturning to Main Menu...\n"); break;
            default: printf("\nInvalid Choice!\n");
        }

    } while(choice != 0);
}

void viewSalaryBreakdown()
{
    FILE *fp;
    struct FairPay f;
    int searchID, found = 0;

    printf("\nEnter Employee ID: ");
    scanf("%d", &searchID);

    if(searchID <= 0)
    {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    fp = fopen(FAIRPAY_FILE, "r");

    if(fp == NULL)
    {
        printf("\nPayroll Records Not Found!\n");
        return;
    }

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &f.employeeID,
                 f.monthYear,
                 &f.basicSalary,
                 &f.absentDays,
                 &f.absentDeduction,
                 &f.bonus,
                 &f.otherDeduction,
                 &f.netSalary) == 8)
    {
        if(f.employeeID == searchID)
        {
            found = 1;

            printf("\n FAIRPAY SALARY BREAKDOWN \n");

            printf("Employee ID          : %d\n", f.employeeID);
            printf("Salary Month         : %s\n", f.monthYear);
            printf("Basic Salary         : %.2f BDT\n", f.basicSalary);
            printf("Absent Days          : %d\n", f.absentDays);
            printf("Absent Deduction     : %.2f BDT\n", f.absentDeduction);
            printf("Bonus                : %.2f BDT\n", f.bonus);
            printf("Other Deduction      : %.2f BDT\n", f.otherDeduction);
            printf("Final Net Salary     : %.2f BDT\n", f.netSalary);
        }
    }

    if(!found)
    {
        printf("\nNo Salary Record Found for Employee ID %d!\n", searchID);
    }

    fclose(fp);
}

void searchFairPay()
{
    FILE *fp;
    struct FairPay f;
    int searchID, found = 0;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &searchID);

    if(searchID <= 0)
    {
        printf("\nInvalid Employee ID!\n");
        return;
    }

    fp = fopen(FAIRPAY_FILE, "r");

    if(fp == NULL)
    {
        printf("\nPayroll File Cannot Be Opened!\n");
        return;
    }

    printf("\n EMPLOYEE SALARY INFORMATION \n");

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &f.employeeID,
                 f.monthYear,
                 &f.basicSalary,
                 &f.absentDays,
                 &f.absentDeduction,
                 &f.bonus,
                 &f.otherDeduction,
                 &f.netSalary) == 8)
    {
        if(f.employeeID == searchID)
        {
            printf("\nEmployee ID      : %d\n", f.employeeID);
            printf("Month            : %s\n", f.monthYear);
            printf("Basic Salary     : %.2f BDT\n", f.basicSalary);
            printf("Absent Days      : %d\n", f.absentDays);
            printf("Absent Deduction : %.2f BDT\n", f.absentDeduction);
            printf("Bonus            : %.2f BDT\n", f.bonus);
            printf("Other Deduction  : %.2f BDT\n", f.otherDeduction);
            printf("Net Salary       : %.2f BDT\n", f.netSalary);

            found = 1;
        }
    }

    if(!found)
    {
        printf("\nEmployee Salary Information Not Found!\n");
    }

    fclose(fp);
}

void viewAllFairPay()
{
    FILE *fp;
    struct FairPay f;
    int count = 0;

    fp = fopen(FAIRPAY_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo Salary Records Available!\n");
        return;
    }

    printf("\n FAIRPAY SALARY REPORT \n");

    printf("%-10s %-10s %-12s %-12s %-12s\n",
           "ID", "Month", "Basic", "Bonus", "Net Salary");

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &f.employeeID,
                 f.monthYear,
                 &f.basicSalary,
                 &f.absentDays,
                 &f.absentDeduction,
                 &f.bonus,
                 &f.otherDeduction,
                 &f.netSalary) == 8)
    {
        printf("%-10d %-10s %-12.2f %-12.2f %-12.2f\n",
               f.employeeID,
               f.monthYear,
               f.basicSalary,
               f.bonus,
               f.netSalary);

        count++;
    }

    if(count == 0)
    {
        printf("\nNo Salary Records Found!\n");
    }

    fclose(fp);
}

#include <stdio.h>
#include <string.h>


struct Grievance
{
    int grievanceID;
    int employeeID;
    char complaint[100];
    char status[20];
};

void submitGrievance()
{
    struct Grievance g;
    FILE *fp;
    int i;

    fp = fopen("data/grievances.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    printf("\nEnter Grievance ID: ");
    scanf("%d", &g.grievanceID);

    if(g.grievanceID <= 0)
    {
        printf("Invalid Grievance ID!\n");
        fclose(fp);
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &g.employeeID);

    if(g.employeeID <= 0)
    {
        printf("Invalid Employee ID!\n");
        fclose(fp);
        return;
    }

    printf("Enter Your Complaint: ");
    scanf(" %[^\n]", g.complaint);

    for(i = 0; g.complaint[i] != '\0'; i++)
    {
        if(g.complaint[i] == ' ')
        {
            g.complaint[i] = '_';
        }
    }

    strcpy(g.status, "Pending");

    fprintf(fp, "%d %d %s %s\n",g.grievanceID,g.employeeID,g.complaint,g.status);

    fclose(fp);

    printf("\nGrievance Submitted Successfully!\n");
}

void viewGrievances()
{
    struct Grievance g;
    FILE *fp;
    int count = 0;
    int i;
    fp = fopen("data/grievances.txt", "r");
    if(fp == NULL)
    {
        printf("\nNo Grievance Found!\n");
        return;
    }

    printf("\nALL GRIEVANCES\n");
    while(fscanf(fp, "%d %d %s %s",
                 &g.grievanceID,
                 &g.employeeID,
                 g.complaint,
                 g.status) == 4)
    {
        for(i = 0; g.complaint[i] != '\0'; i++)
        {
            if(g.complaint[i] == '_')

                g.complaint[i] = ' ';
        }
        printf("\nGrievance ID: %d\n", g.grievanceID);
        printf("Employee ID: %d\n", g.employeeID);
        printf("Complaint: %s\n", g.complaint);
        printf("Status: %s\n", g.status);

        count++;
    }

    if(count == 0)
        printf("\nNo Records Available!\n");

    fclose(fp);
}

void searchGrievance()
{
    struct Grievance g;
    FILE *fp;
    int id, found = 0;
    int i;

    printf("\nEnter Grievance ID: ");
    scanf("%d", &id);

    fp = fopen("data/grievances.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Grievance Found!\n");
        return;
    }

    while(fscanf(fp, "%d %d %s %s",&g.grievanceID,&g.employeeID,g.complaint,g.status) == 4)
    {
        if(g.grievanceID == id)
        {
            for(i = 0; g.complaint[i] != '\0'; i++)
            {
                if(g.complaint[i] == '_')

                    g.complaint[i] = ' ';
            }

            printf("\nGrievance Found!\n");
            printf("Grievance ID: %d\n", g.grievanceID);
            printf("Employee ID: %d\n", g.employeeID);
            printf("Complaint: %s\n", g.complaint);
            printf("Status: %s\n", g.status);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("\nGrievance Not Found!\n");

    fclose(fp);
}

void updateGrievanceStatus()
{
    struct Grievance g;
    FILE *fp, *temp;
    int id, found = 0, updated = 0;
    char newStatus[20];

    printf("\nEnter Grievance ID: ");
    scanf("%d", &id);

    fp = fopen("data/grievances.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Grievance Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");
    if(temp == NULL)
    {
        printf("File could not be opened!\n");
        fclose(fp);
        return;
    }

    while(fscanf(fp, "%d %d %s %s",&g.grievanceID,&g.employeeID,g.complaint,g.status) == 4)
    {
        if(g.grievanceID == id)
        {
            found = 1;

            printf("Enter New Status (Pending/Resolved): ");
            scanf("%s", newStatus);

            if(strcmp(newStatus, "Pending") == 0 ||
               strcmp(newStatus, "Resolved") == 0)
            {
                strcpy(g.status, newStatus);
                updated = 1;
            }
            else
            {
                printf("Invalid Status!\n");
            }
        }

        fprintf(temp, "%d %d %s %s\n",g.grievanceID,g.employeeID,g.complaint,g.status);
    }

    fclose(fp);
    fclose(temp);

    if(found == 1)
    {
        if(remove("data/grievances.txt") == 0)
        {
            if(rename("data/temp.txt", "data/grievances.txt") == 0)
            {
                if(updated == 1)
                    printf("\nStatus Updated Successfully!\n");
                else
                    printf("\nStatus was not updated!\n");
            }
            else
                printf("\nError renaming file!\n");
        }
        else
            printf("\nError updating file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("\nGrievance Not Found!\n");
    }
}

void deleteGrievance()
{
    struct Grievance g;
    FILE *fp, *temp;
    int id, found = 0;

    printf("\nEnter Grievance ID to Delete: ");
    scanf("%d", &id);

    fp = fopen("data/grievances.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Grievance Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if(temp == NULL)
    {
        printf("File could not be opened!\n");
        fclose(fp);
        return;
    }

    while(fscanf(fp, "%d %d %s %s",&g.grievanceID,&g.employeeID,g.complaint,g.status) == 4)
    {
        if(g.grievanceID == id)
        {
            found = 1;
        }
        else
        {
            fprintf(temp, "%d %d %s %s\n",g.grievanceID,g.employeeID,g.complaint,g.status);
        }
    }

    fclose(fp);
    fclose(temp);

    if(found == 1)
    {
        if(remove("data/grievances.txt") == 0)
        {
            if(rename("data/temp.txt", "data/grievances.txt") == 0)
                printf("\nGrievance Deleted Successfully!\n");
            else
                printf("\nError renaming file!\n");
        }
        else
            printf("\nError deleting file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("\nGrievance Not Found!\n");
    }
}

void grievanceMenu()
{
    int choice;

    do
    {
        printf("\n GRIEVANCE MANAGEMENT \n");
        printf("1. Submit Grievance\n");
        printf("2. View All Grievances\n");
        printf("3. Search Grievance\n");
        printf("4. Update Grievance Status\n");
        printf("5. Delete Grievance\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: submitGrievance();
            break;
            case 2: viewGrievances();
            break;
            case 3: searchGrievance();
            break;
            case 4: updateGrievanceStatus();
            break;
            case 5: deleteGrievance();
            break;
            case 0: printf("Return to Main Menu.\n");
            break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 0);
}

#include <stdio.h>
#include <string.h>


struct Emergency
{
    int emergencyID;
    int employeeID;
    char emergencyType[50];
    char status[20];
};

void submitEmergencyRequest()
{
    struct Emergency e;
    FILE *fp;
    int i;

    fp = fopen("data/emergency.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    printf("\nEnter Emergency ID: ");
    scanf("%d", &e.emergencyID);

    if(e.emergencyID <= 0)
    {
        printf("Invalid Emergency ID!\n");
        fclose(fp);
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.employeeID);

    if(e.employeeID <= 0)
    {
        printf("Invalid Employee ID!\n");
        fclose(fp);
        return;
    }

    printf("Enter Emergency Type: ");
    scanf(" %[^\n]", e.emergencyType);

    for(i = 0; e.emergencyType[i] != '\0'; i++)
    {
        if(e.emergencyType[i] == ' ')
        {
            e.emergencyType[i] = '_';
        }
    }

    strcpy(e.status, "Pending");

    fprintf(fp, "%d %d %s %s\n",e.emergencyID,e.employeeID,e.emergencyType,e.status);

    fclose(fp);

    printf("\nEmergency Request Submitted Successfully.\n");
}

void viewEmergencyRequests()
{
    struct Emergency e;
    FILE *fp;
    int count = 0;
    int i;

    fp = fopen("data/emergency.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Emergency Request Found!\n");
        return;
    }

    printf("\n ALL EMERGENCY REQUESTS \n");

    while(fscanf(fp, "%d %d %s %s",&e.emergencyID,&e.employeeID,e.emergencyType,e.status) == 4)
    {
        for(i = 0; e.emergencyType[i] != '\0'; i++)
        {
            if(e.emergencyType[i] == '_')

                e.emergencyType[i] = ' ';
        }
        printf("\nEmergency ID: %d\n", e.emergencyID);
        printf("Employee ID: %d\n", e.employeeID);
        printf("Emergency Type: %s\n", e.emergencyType);
        printf("Status: %s\n", e.status);

        count++;
    }
    if(count == 0)
        printf("\nNo Records Available!\n");

    fclose(fp);
}

void updateEmergencyStatus()
{
    struct Emergency e;
    FILE *fp, *temp;
    int id, found = 0, updated = 0;
    char newStatus[20];
    printf("\nEnter Emergency ID: ");
    scanf("%d", &id);

    fp = fopen("data/emergency.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Emergency Request Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if(temp == NULL)
    {
        printf("File could not be opened!\n");
        fclose(fp);
        return;
    }

    while(fscanf(fp, "%d %d %s %s",&e.emergencyID,&e.employeeID,e.emergencyType,e.status) == 4)
    {
        if(e.emergencyID == id)
        {
            found = 1;

            printf("Enter New Status (Pending/Resolved): ");
            scanf("%s", newStatus);

            if(strcmp(newStatus, "Pending") == 0 || strcmp(newStatus, "Resolved") == 0)
            {
                strcpy(e.status, newStatus);
                updated = 1;
            }
            else
            {
                printf("Invalid Status!\n");
            }
        }

        fprintf(temp, "%d %d %s %s\n",e.emergencyID,e.employeeID,e.emergencyType,e.status);
    }

    fclose(fp);
    fclose(temp);

    if(found == 1)
    {
        if(remove("data/emergency.txt") == 0)
        {
            if(rename("data/temp.txt", "data/emergency.txt") == 0)
            {
                if(updated == 1)
                    printf("\nEmergency Status Updated Successfully!\n");
                else
                    printf("\nStatus was not updated!\n");
            }
            else
                printf("\nError renaming file!\n");
        }
        else
            printf("\nError updating file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("\nEmergency Request Not Found!\n");
    }
}

void searchEmergencyRequest()
{
    struct Emergency e;
    FILE *fp;
    int id, found = 0;
    int i;

    printf("\nEnter Emergency ID to Search: ");
    scanf("%d", &id);

    fp = fopen("data/emergency.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Emergency Request Found!\n");
        return;
    }

    while(fscanf(fp, "%d %d %s %s",&e.emergencyID,&e.employeeID,e.emergencyType,e.status) == 4)
    {
        if(e.emergencyID == id)
        {
            for(i = 0; e.emergencyType[i] != '\0'; i++)
            {
                if(e.emergencyType[i] == '_')

                    e.emergencyType[i] = ' ';
            }
            printf("\nEmergency Request Found!\n");
            printf("Emergency ID: %d\n", e.emergencyID);
            printf("Employee ID: %d\n", e.employeeID);
            printf("Emergency Type: %s\n", e.emergencyType);
            printf("Status: %s\n", e.status);
            found = 1;
            break;
        }
    }

    if(found == 0)
        printf("\nEmergency Request Not Found!\n");

    fclose(fp);
}

void emergencyMenu()
{
    int choice;

    do
    {
        printf("\n EMERGENCY SUPPORT \n");
        printf("1. Submit Emergency Request\n");
        printf("2. View All Emergency Requests\n");
        printf("3. Update Emergency Status\n");
        printf("4. Search Emergency Request\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: submitEmergencyRequest();
            break;
            case 2: viewEmergencyRequests();
            break;
            case 3: updateEmergencyStatus();
            break;
            case 4: searchEmergencyRequest();
            break;
            case 0: printf("Returning to Main Menu...\n");
            break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 0);
}


#include <stdio.h>
#include <string.h>

struct Skill
{
    int employeeID;
    char skillName[50];
    char progress[20];
};

void addSkill()
{
    struct Skill s;
    FILE *fp;
    int i;

    fp = fopen("data/skills.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    printf("\nEnter Employee ID: ");
    scanf("%d", &s.employeeID);

    if(s.employeeID <= 0)
    {
        printf("Invalid Employee ID!\n");
        fclose(fp);
        return;
    }

    printf("Enter Skill Name: ");
    scanf(" %[^\n]", s.skillName);

    for(i = 0; s.skillName[i] != '\0'; i++)
    {
        if(s.skillName[i] == ' ')
            s.skillName[i] = '_';
    }

    printf("Enter Progress (Beginner/Intermediate/Advanced): ");
    scanf("%s", s.progress);

    if(strcmp(s.progress, "Beginner") != 0 && strcmp(s.progress, "Intermediate") != 0 && strcmp(s.progress, "Advanced") != 0)
    {
        printf("Invalid Progress Level!\n");
        fclose(fp);
        return;
    }
    fprintf(fp, "%d %s %s\n",s.employeeID,s.skillName,s.progress);

    fclose(fp);

    printf("\nSkill Added Successfully!\n");
}

void viewSkills()
{
    struct Skill s;
    FILE *fp;
    int count = 0;
    int i;

    fp = fopen("data/skills.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Skill Found!\n");
        return;
    }

    printf("\n ALL EMPLOYEE SKILLS \n");

    while(fscanf(fp, "%d %s %s",&s.employeeID,s.skillName,s.progress) == 3)
    {
        for(i = 0; s.skillName[i] != '\0'; i++)
        {
            if(s.skillName[i] == '_')
                s.skillName[i] = ' ';
        }

        printf("\nEmployee ID: %d\n", s.employeeID);
        printf("Skill Name: %s\n", s.skillName);
        printf("Progress: %s\n", s.progress);

        count++;
    }

    if(count == 0)
        printf("\nNo Records Available!\n");

    fclose(fp);
}

void updateSkillProgress()
{
    struct Skill s;
    FILE *fp, *temp;
    int id, found = 0, updated = 0;
    int i;
    char name[50];
    char newProgress[20];

    printf("\nEnter Employee ID: ");
    scanf("%d", &id);

    if(id <= 0)
    {
        printf("Invalid Employee ID!\n");
        return;
    }

    printf("Enter Skill Name: ");
    scanf(" %[^\n]", name);

    for(i = 0; name[i] != '\0'; i++)
    {
        if(name[i] == ' ')
            name[i] = '_';
    }

    fp = fopen("data/skills.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Skill Found!\n");
        return;
    }

    temp = fopen("data/temp.txt", "w");

    if(temp == NULL)
    {
        printf("File could not be opened!\n");
        fclose(fp);
        return;
    }

    while(fscanf(fp, "%d %s %s",&s.employeeID,s.skillName,s.progress) == 3)
    {
        if(s.employeeID == id && strcmp(s.skillName, name) == 0)
        {
            found = 1;

            printf("Enter New Progress (Beginner/Intermediate/Advanced): ");
            scanf("%s", newProgress);

            if(strcmp(newProgress, "Beginner") == 0 || strcmp(newProgress, "Intermediate") == 0 || strcmp(newProgress, "Advanced") == 0)
            {
                strcpy(s.progress, newProgress);
                updated = 1;
            }
            else
            {
                printf("Invalid Progress Level!\n");
            }
        }

        fprintf(temp, "%d %s %s\n",s.employeeID,s.skillName,s.progress);
    }

    fclose(fp);
    fclose(temp);

    if(found == 1)
    {
        if(remove("data/skills.txt") == 0)
        {
            if(rename("data/temp.txt", "data/skills.txt") == 0)
            {
                if(updated == 1)
                    printf("\nSkill Progress Updated Successfully!\n");
                else
                    printf("\nSkill Progress was not updated!\n");
            }
            else
                printf("\nError renaming file!\n");
        }
        else
            printf("\nError updating file!\n");
    }
    else
    {
        remove("data/temp.txt");
        printf("\nEmployee Skill Not Found!\n");
    }
}

void searchEmployeeSkills()
{
    struct Skill s;
    FILE *fp;
    int id, found = 0;
    int i;

    printf("\nEnter Employee ID to Search: ");
    scanf("%d", &id);

    fp = fopen("data/skills.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Skill Found!\n");
        return;
    }

    while(fscanf(fp, "%d %s %s",&s.employeeID,s.skillName,s.progress) == 3)
    {
        if(s.employeeID == id)
        {
            for(i = 0; s.skillName[i] != '\0'; i++)
            {
                if(s.skillName[i] == '_')
                    s.skillName[i] = ' ';
            }

            printf("\nEmployee ID: %d\n", s.employeeID);
            printf("Skill Name: %s\n", s.skillName);
            printf("Progress: %s\n", s.progress);

            found = 1;
        }
    }

    if(found == 0)
        printf("\nNo Skills Found for this Employee!\n");

    fclose(fp);
}

void skillMenu()
{
    int choice;

    do
    {
        printf("\n SKILL & GROWTH TRACKER \n");
        printf("1. Add Skill\n");
        printf("2. View All Skills\n");
        printf("3. Update Skill Progress\n");
        printf("4. Search Employee Skills\n");
        printf("0. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addSkill();
            break;
            case 2: viewSkills();
            break;
            case 3: updateSkillProgress();
            break;
            case 4: searchEmployeeSkills();
            break;
            case 0: printf("Returning to Main Menu...\n");
            break;
            default: printf("Invalid Choice!\n");
        }

    } while(choice != 0);
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void employeeReport();
void attendanceReport();
void payrollReport();
void grievanceReport();
void skillReport();

void reportsMenu()
{
    int choice;

    do
    {
        printf("\n REPORTS MANAGEMENT \n");
        printf("1. Employee Report\n");
        printf("2. Attendance Report\n");
        printf("3. Payroll Report\n");
        printf("4. Grievance Report\n");
        printf("5. Skill Report\n");
        printf("0. Back to Main Menu\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                employeeReport();
                break;

            case 2:
                attendanceReport();
                break;

            case 3:
                payrollReport();
                break;

            case 4:
                grievanceReport();
                break;

            case 5:
                skillReport();
                break;

            case 0:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 0);
}

void employeeReport()
{
    FILE *fp, *out;
    int id, age, roleID;
    char name[50], phone[20], email[50];
    int count = 0;

    fp = fopen("data/employees.txt", "r");

    if(fp == NULL)
    {
        printf("\nEmployee file not found!\n");
        return;
    }

    out = fopen("data/reports.txt", "a");

    printf("\n EMPLOYEE REPORT \n");
    printf("%s %s %s %s %s %s\n","ID", "Name", "Age", "Phone", "Email", "RoleID");

    if(out != NULL)
    {
        fprintf(out, "\n========== EMPLOYEE REPORT ==========\n");
        fprintf(out, "ID Name Age Phone Email RoleID\n");
    }

    while(fscanf(fp, "%d|%49[^|]|%d|%19[^|]|%49[^|]|%d",
                 &id, name, &age, phone, email, &roleID) == 6)
    {
        printf("%d %s %d %s %s %d\n",
               id, name, age, phone, email, roleID);

        if(out != NULL)
        {
            fprintf(out, "%d %s %d %s %s %d\n",
                    id, name, age, phone, email, roleID);
        }

        count++;
    }

    printf("\nTotal Employees: %d\n", count);

    if(count == 0)
        printf("No Employee Records Available!\n");

    if(out != NULL)
    {
        fprintf(out, "Total Employees: %d\n", count);
        fclose(out);
    }

    fclose(fp);
}

void attendanceReport()
{
    FILE *fp, *out;
    int employeeID;
    char date[15], status[15];
    int count = 0;

    fp = fopen("data/attendance.txt", "r");

    if(fp == NULL)
    {
        printf("\nAttendance file not found!\n");
        return;
    }

    out = fopen("data/reports.txt", "a");

    printf("\n ATTENDANCE REPORT \n");
    printf("%s %s %s\n", "Employee ID", "Date", "Status");

    if(out != NULL)
    {
        fprintf(out, "\n========== ATTENDANCE REPORT ==========\n");
        fprintf(out, "Employee ID Date Status\n");
    }

    while(fscanf(fp, "%d %14s %14s",
                 &employeeID, date, status) == 3)
    {
        printf("%d %s %s\n", employeeID, date, status);

        if(out != NULL)
        {
            fprintf(out, "%d %s %s\n",
                    employeeID, date, status);
        }

        count++;
    }

    printf("\nTotal Attendance Records: %d\n", count);

    if(count == 0)
        printf("No Attendance Records Available!\n");

    if(out != NULL)
    {
        fprintf(out, "Total Attendance Records: %d\n", count);
        fclose(out);
    }

    fclose(fp);
}

void payrollReport()
{
    FILE *fp, *out;
    int employeeID, absentDays;
    char monthYear[10];
    float basicSalary, absentDeduction;
    float bonus, otherDeduction, netSalary;
    int count = 0;

    fp = fopen("data/payroll.txt", "r");

    if(fp == NULL)
    {
        printf("\nPayroll file not found!\n");
        return;
    }

    out = fopen("data/reports.txt", "a");

    printf("\n PAYROLL REPORT \n");
    printf("%s %s %s %s %s\n",
           "Employee ID", "Month", "Basic Salary",
           "Absent Days", "Net Salary");

    if(out != NULL)
    {
        fprintf(out, "\n========== PAYROLL REPORT ==========\n");
        fprintf(out, "EmployeeID Month BasicSalary AbsentDays AbsentDeduction Bonus OtherDeduction NetSalary\n");
    }

    while(fscanf(fp, "%d %9s %f %d %f %f %f %f",
                 &employeeID, monthYear, &basicSalary,
                 &absentDays, &absentDeduction,
                 &bonus, &otherDeduction, &netSalary) == 8)
    {
        printf("%d %s %.2f %d %.2f\n",
               employeeID, monthYear, basicSalary,
               absentDays, netSalary);

        if(out != NULL)
        {
            fprintf(out, "%d %s %.2f %d %.2f %.2f %.2f %.2f\n",
                    employeeID, monthYear, basicSalary,
                    absentDays, absentDeduction,
                    bonus, otherDeduction, netSalary);
        }

        count++;
    }

    printf("\nTotal Payroll Records: %d\n", count);

    if(count == 0)
        printf("No Payroll Records Available!\n");

    if(out != NULL)
    {
        fprintf(out, "Total Payroll Records: %d\n", count);
        fclose(out);
    }

    fclose(fp);
}

void grievanceReport()
{
    FILE *fp, *out;
    int grievanceID, employeeID;
    char complaint[100], status[20];
    int count = 0;
    int i;

    fp = fopen("data/grievances.txt", "r");

    if(fp == NULL)
    {
        printf("\nGrievance file not found!\n");
        return;
    }

    out = fopen("data/reports.txt", "a");

    printf("\n GRIEVANCE REPORT \n");
    printf("%s %s %s %s\n","Grievance ID", "Employee ID", "Complaint", "Status");

    if(out != NULL)
    {
        fprintf(out, "\n========== GRIEVANCE REPORT ==========\n");
        fprintf(out, "GrievanceID EmployeeID Complaint Status\n");
    }

    while(fscanf(fp, "%d %d %s %s",&grievanceID, &employeeID,complaint, status) == 4)
    {
        for(i = 0; complaint[i] != '\0'; i++)
        {
            if(complaint[i] == '_')
                complaint[i] = ' ';
        }

        printf("%d %d %s %s\n",grievanceID, employeeID, complaint, status);

        if(out != NULL)
        {
            fprintf(out, "%d %d %s %s\n",grievanceID, employeeID, complaint, status);
        }

        count++;
    }

    printf("\nTotal Grievance Records: %d\n", count);

    if(count == 0)
        printf("No Grievance Records Available!\n");

    if(out != NULL)
    {
        fprintf(out, "Total Grievance Records: %d\n", count);
        fclose(out);
    }

    fclose(fp);
}

void skillReport()
{
    FILE *fp, *out;
    int employeeID;
    char skillName[50], progress[20];
    int count = 0;
    int i;

    fp = fopen("data/skills.txt", "r");

    if(fp == NULL)
    {
        printf("\nSkill file not found!\n");
        return;
    }

    out = fopen("data/reports.txt", "a");

    printf("\n SKILL REPORT \n");
    printf("%s %s %s\n","Employee ID", "Skill Name", "Progress");

    if(out != NULL)
    {
        fprintf(out, "\n========== SKILL REPORT ==========\n");
        fprintf(out, "EmployeeID SkillName Progress\n");
    }

    while(fscanf(fp, "%d %s %s",&employeeID, skillName, progress) == 3)
    {
        for(i = 0; skillName[i] != '\0'; i++)
        {
            if(skillName[i] == '_')
                skillName[i] = ' ';
        }

        printf("%d %s %s\n",employeeID, skillName, progress);

        if(out != NULL)
        {
            fprintf(out, "%d %s %s\n",employeeID, skillName, progress);
        }

        count++;
    }

    printf("\nTotal Skill Records: %d\n", count);

    if(count == 0)
        printf("No Skill Records Available!\n");

    if(out != NULL)
    {
        fprintf(out, "Total Skill Records: %d\n", count);
        fclose(out);
    }

    fclose(fp);
}

