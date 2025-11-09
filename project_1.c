#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
    char doctor[50];
    int room;
};
void addPatient();
void displayPatients();
void searchPatient();
void updatePatient();
void deletePatient();
void sortPatients();
int main() {
    int choice;
    while (1) 
    {
        printf("\n HOSPITAL PATIENT MANAGEMENT SYSTEM\n");
        printf("------------------------------------\n");
        printf("1. Add New Patient\n");
        printf("2. Display All Patients\n");
        printf("3. Search Patient\n");
        printf("4. Update Patient\n");
        printf("5. Delete Patient\n");
        printf("6. Sort Patients\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
            addPatient();
            break;
            case 2:
            displayPatients();
            break;
            case 3:
            searchPatient();
            break;
            case 4:
            updatePatient();
            break;
            case 5:
            deletePatient();
            break;
            case 6:
            sortPatients();
            break;
            case 7:
            exit(0);
            default:
            printf("Invalid choice. Try again!\n");
        }
    }
    return 0;
}
void addPatient() {
    FILE *fp = fopen("patients.txt", "a");
    struct Patient p;
    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf("%s", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Disease: ");
    scanf("%s", p.disease);
    printf("Enter Doctor: ");
    scanf("%s", p.doctor);
    printf("Enter Room Number: ");
    scanf("%d", &p.room);
    fprintf(fp, "%d %s %d %s %s %d\n", p.id, p.name, p.age, p.disease, p.doctor, p.room);
    fclose(fp);
    printf("Patient added successfully!\n");
}
void displayPatients() {
    FILE *fp = fopen("patients.txt", "r");
    struct Patient p;
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("\n%-5s %-15s %-5s %-15s %-15s %-5s\n", "ID", "Name", "Age", "Disease", "Doctor", "Room");
    printf("-----------------------------------------------------------------\n");
    while (fscanf(fp, "%d %s %d %s %s %d", &p.id, p.name, &p.age, p.disease, p.doctor, &p.room) != EOF) {
        printf("%-5d %-15s %-5d %-15s %-15s %-5d\n", p.id, p.name, p.age, p.disease, p.doctor, p.room);
    }
    fclose(fp);
}
void searchPatient() {
    FILE *fp = fopen("patients.txt", "r");
    struct Patient p;
    int id, found = 0;
    char name[50], option;
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("Search by (I)D or (N)ame? ");
    scanf(" %c", &option);
    if (option == 'I' || option == 'i') {
        printf("Enter ID to search: ");
        scanf("%d", &id);
        while (fscanf(fp, "%d %s %d %s %s %d", &p.id, p.name, &p.age, p.disease, p.doctor, &p.room) != EOF) {
            if (p.id == id) {
                printf("\nPatient Found:\n");
                printf("ID: %d\nName: %s\nAge: %d\nDisease: %s\nDoctor: %s\nRoom: %d\n",
                       p.id, p.name, p.age, p.disease, p.doctor, p.room);
                found = 1;
                break;
            }
        }
    } else if (option == 'N' || option == 'n') {
        printf("Enter Name to search: ");
        scanf("%s", name);
        while (fscanf(fp, "%d %s %d %s %s %d", &p.id, p.name, &p.age, p.disease, p.doctor, &p.room) != EOF) {
            if (strcmp(p.name, name) == 0) {
                printf("\nPatient Found:\n");
                printf("ID: %d\nName: %s\nAge: %d\nDisease: %s\nDoctor: %s\nRoom: %d\n",
                       p.id, p.name, p.age, p.disease, p.doctor, p.room);
                found = 1;
                break;
            }
        }
    }
    if (!found)
        printf("Patient not found!\n");

    fclose(fp);
}
void updatePatient() {
    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Patient p;
    int id, found = 0;
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("Enter Patient ID to update: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %d %s %s %d", &p.id, p.name, &p.age, p.disease, p.doctor, &p.room) != EOF) {
        if (p.id == id) {
            found = 1;
            printf("Enter new Name: ");
            scanf("%s", p.name);
            printf("Enter new Age: ");
            scanf("%d", &p.age);
            printf("Enter new Disease: ");
            scanf("%s", p.disease);
            printf("Enter new Doctor: ");
            scanf("%s", p.doctor);
            printf("Enter new Room: ");
            scanf("%d", &p.room);
        }
        fprintf(temp, "%d %s %d %s %s %d\n", p.id, p.name, p.age, p.disease, p.doctor, p.room);
    }
    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");
    if (found)
        printf("Patient updated successfully!\n");
    else
        printf("Patient ID not found!\n");
}
void deletePatient() {
    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Patient p;
    int id, found = 0;
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    printf("Enter Patient ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %d %s %s %d", &p.id, p.name, &p.age, p.disease, p.doctor, &p.room) != EOF) {
        if (p.id != id)
            fprintf(temp, "%d %s %d %s %s %d\n", p.id, p.name, p.age, p.disease, p.doctor, p.room);
        else
            found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");
    if (found)
        printf("Patient deleted successfully!\n");
    else
        printf("Patient ID not found!\n");
}
void sortPatients() {
    struct Patient arr[100], temp;
    FILE *fp = fopen("patients.txt", "r");
    int n = 0, i, j, choice;
    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }
    while (fscanf(fp, "%d %s %d %s %s %d", &arr[n].id, arr[n].name, &arr[n].age,
                  arr[n].disease, arr[n].doctor, &arr[n].room) != EOF)
        n++;
    fclose(fp);
    printf("Sort by:\n1. ID\n2. Name\n3. Age\nEnter choice: ");
    scanf("%d", &choice);
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            int swap = 0;
            if (choice == 1 && arr[i].id > arr[j].id)
                swap =1;
            else if (choice==2 && strcmp(arr[i].name,arr[j].name) > 0)
                swap = 1;
            else if (choice==3 && arr[i].age>arr[j].age)
                swap=1;

            if (swap) {
                temp=arr[i];
                arr[i]=arr[j];
                arr[j]=temp;
            }
        }
    }
    fp = fopen("patients.txt", "w");
    for (i = 0; i < n; i++)
        fprintf(fp, "%d %s %d %s %s %d\n",
                arr[i].id,arr[i].name,arr[i].age,arr[i].disease,arr[i].doctor,arr[i].room);
    fclose(fp);
    printf("Patients sorted successfully!\n");
}
