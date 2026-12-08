
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    char designation[50];
    float salary;
    struct Employee *next;
};

// Structure for storing data in file
struct EmployeeData
{
    int id;
    char name[50];
    char designation[50];
    float salary;
};

struct Employee *head = NULL;

// Add Employee
void addEmployee()
{
    struct Employee *newNode, *temp;

    newNode = (struct Employee *)malloc(sizeof(struct Employee));

    if(newNode == NULL)
    {
        printf("Memory Allocation Failed\n");
        return;
    }

    printf("Enter Employee ID: ");
    if(scanf("%d", &newNode->id) != 1)
    {
        printf("Invalid ID\n");
        free(newNode);
        return;
    }

    temp = head;

    while(temp != NULL)
    {
        if(temp->id == newNode->id)
        {
            printf("Employee ID Already Exists\n");
            free(newNode);
            return;
        }

        temp = temp->next;
    }

    printf("Enter Employee Name: ");
    scanf(" %49[^\n]", newNode->name);

    printf("Enter Designation: ");
    scanf(" %49[^\n]", newNode->designation);

    printf("Enter Salary: ");
    if(scanf("%f", &newNode->salary) != 1 ||
       newNode->salary < 0)
    {
        printf("Invalid Salary\n");
        free(newNode);
        return;
    }

    newNode->next = NULL;

    if(head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    printf("Employee Added Successfully\n");
}

// Display Employees
void displayEmployees()
{
    struct Employee *temp;

    if(head == NULL)
    {
        printf("No Employee Records\n");
        return;
    }

    temp = head;

    printf("\nEmployee Payroll Details\n");

    while(temp != NULL)
    {
        printf("\nID: %d", temp->id);
        printf("\nName: %s", temp->name);
        printf("\nDesignation: %s", temp->designation);
        printf("\nSalary: %.2f\n", temp->salary);

        temp = temp->next;
    }
}

// Search Employee
void searchEmployee()
{
    int id, found = 0;

    struct Employee *temp = head;

    printf("Enter Employee ID to Search: ");
    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID\n");
        return;
    }

    while(temp != NULL)
    {
        if(temp->id == id)
        {
            printf("\nEmployee Found\n");
            printf("Name: %s\n", temp->name);
            printf("Designation: %s\n", temp->designation);
            printf("Salary: %.2f\n", temp->salary);

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if(found == 0)
    {
        printf("Employee Not Found\n");
    }
}

// Update Salary
void updateSalary()
{
    int id, found = 0;
    float newSalary;

    struct Employee *temp = head;

    printf("Enter Employee ID: ");
    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID\n");
        return;
    }

    while(temp != NULL)
    {
        if(temp->id == id)
        {
            printf("Enter New Salary: ");

            if(scanf("%f", &newSalary) != 1 ||
               newSalary < 0)
            {
                printf("Invalid Salary\n");
                return;
            }

            temp->salary = newSalary;

            printf("Salary Updated Successfully\n");

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if(found == 0)
    {
        printf("Employee Not Found\n");
    }
}

// Delete Employee
void deleteEmployee()
{
    int id;

    struct Employee *temp = head;
    struct Employee *prev = NULL;

    if(head == NULL)
    {
        printf("No Records Available\n");
        return;
    }

    printf("Enter Employee ID to Delete: ");
    if(scanf("%d", &id) != 1)
    {
        printf("Invalid ID\n");
        return;
    }

    if(head->id == id)
    {
        head = head->next;
        free(temp);

        printf("Employee Deleted Successfully\n");
        return;
    }

    while(temp != NULL && temp->id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Employee Not Found\n");
        return;
    }

    prev->next = temp->next;

    free(temp);

    printf("Employee Deleted Successfully\n");
}

// Total Payroll
void totalPayroll()
{
    struct Employee *temp = head;

    float total = 0;

    while(temp != NULL)
    {
        total += temp->salary;
        temp = temp->next;
    }

    printf("Total Payroll = %.2f\n", total);
}

// Save Data to File
void saveToFile()
{
    FILE *fp;
    struct Employee *temp = head;
    struct EmployeeData data;

    fp = fopen("employees.dat", "wb");

    if(fp == NULL)
    {
        printf("File Error!\n");
        return;
    }

    while(temp != NULL)
    {
        data.id = temp->id;
        strcpy(data.name, temp->name);
        strcpy(data.designation, temp->designation);
        data.salary = temp->salary;

        if(fwrite(&data, sizeof(struct EmployeeData), 1, fp) != 1)
        {
            printf("Error Saving Data!\n");
            fclose(fp);
            return;
        }

        temp = temp->next;
    }

    fclose(fp);

    printf("Data Saved Successfully!\n");
}

// Load Data from File
void loadFromFile()
{
    FILE *fp;
    struct EmployeeData data;
    struct Employee *newNode, *temp;

    fp = fopen("employees.dat", "rb");

    if(fp == NULL)
        return;

    while(fread(&data, sizeof(struct EmployeeData), 1, fp) == 1)
    {
        newNode = (struct Employee *)malloc(sizeof(struct Employee));

        if(newNode == NULL)
        {
            printf("Memory Allocation Failed\n");
            break;
        }

        newNode->id = data.id;
        strcpy(newNode->name, data.name);
        strcpy(newNode->designation, data.designation);
        newNode->salary = data.salary;
        newNode->next = NULL;

        if(head == NULL)
            head = newNode;
        else
        {
            temp = head;

            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newNode;
        }
    }

    fclose(fp);
}

// Free Memory
void freeList()
{
    struct Employee *temp;

    while(head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main Function
int main()
{
    int choice;

    loadFromFile();

    do
    {
        printf("\n\n===== PAYROLL MANAGEMENT SYSTEM =====");
        printf("\n1. Add Employee");
        printf("\n2. Display Employees");
        printf("\n3. Search Employee");
        printf("\n4. Update Salary");
        printf("\n5. Delete Employee");
        printf("\n6. Total Payroll");
        printf("\n7. Save Records");
        printf("\n8. Exit");
        printf("\nEnter Choice: ");

        if(scanf("%d", &choice) != 1)
        {
            printf("Invalid Choice!\n");
            break;
        }

        switch(choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateSalary();
                break;

            case 5:
                deleteEmployee();
                break;

            case 6:
                totalPayroll();
                break;

            case 7:
                saveToFile();
                break;

            case 8:
                saveToFile();
                printf("Exiting Program...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 8);

    freeList();

    return 0;
}
