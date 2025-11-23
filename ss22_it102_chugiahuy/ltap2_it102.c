#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define EMAIL_LENGTH 50

typedef struct{
    char name[NAME_LENGTH];
    char phoneNumber[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

void clear_input();
void hienThiMenu();
void add_contact(Contact contacts[], int *n);
void display_all_contacts(const Contact contacts[], int n);
int find_index_by_name(const Contact contacts[], int n, const char *search_name);
void search_contact(const Contact contacts[], int n);
void delete_contact(Contact contacts[], int *n);

int main(){
    Contact contact_list[MAX_CONTACTS];
    int num_contacts = 0; 
    int choice;
    bool running = true;

    while (running){
        hienThiMenu();
        printf("Nhap lua chon cua ban: ");
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5){
            printf("\n[Loi] Vui long nhap mot so hop le.\n");
            clear_input();
            continue;
        }
        clear_input(); 

        switch (choice) {
            case 1:
                add_contact(contact_list, &num_contacts);
                break;
            case 2:
                display_all_contacts(contact_list, num_contacts);
                break;
            case 3:
                search_contact(contact_list, num_contacts);
                break;
            case 4:
                delete_contact(contact_list, &num_contacts);
                break;
            case 5:
                printf("Da thoat chuong trinh Quan ly Danh Ba. Tam biet!\n");
                running = false;
                break;
        }
    }
    return 0;
}

void clear_input(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void hienThiMenu(){
    printf ("\n+---------------------MENU---------------------+\n");
    printf ("|1. Them lien he moi                           |\n");
    printf ("|2. Hien thi tat ca lien he                    |\n");
    printf ("|3. Tim kiem theo ten                          |\n");
    printf ("|4. Xoa lien he theo ten                       |\n");
    printf ("|5. Thoat chuong trinh                         |\n");
    printf ("+----------------------------------------------+\n");
}

void add_contact(Contact contacts[], int *n){
    if (*n >= MAX_CONTACTS){
        printf("Danh ba da day. Khong the them lien he moi.\n");
        return;
    }

    printf("\n=== THEM LIEN HE MOI ===\n");

    char temp_name[NAME_LENGTH];
    printf("  Nhap Ten: ");
    fgets(temp_name, NAME_LENGTH, stdin);
    temp_name[strcspn(temp_name, "\n")] = 0;

    if (find_index_by_name(contacts, *n, temp_name) != -1){
        printf("Lien he '%s' da ton tai. Khong the them.\n", temp_name);
        return;
    }

    strcpy(contacts[*n].name, temp_name);

    printf("  Nhap So dien thoai: ");
    fgets(contacts[*n].phoneNumber, PHONE_LENGTH, stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = 0;

    printf("  Nhap Email: ");
    fgets(contacts[*n].email, EMAIL_LENGTH, stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = 0;

    (*n)++;
    printf("=> Da them thanh cong!\n");
}

void display_all_contacts(const Contact contacts[], int n){
    if (n == 0){
        printf("\nDanh ba rong.\n");
        return;
    }

    printf("\n| %-4s | %-20s | %-15s | %-35s |\n",
           "STT", "TEN", "SO DIEN THOAI", "EMAIL");
    
    for (int i = 0; i < n; i++){
        printf("| %-4d | %-20s | %-15s | %-35s |\n",
               i + 1,
               contacts[i].name,
               contacts[i].phoneNumber,
               contacts[i].email);
    }
}

int find_index_by_name(const Contact contacts[], int n, const char *search_name){
    char lower_search[NAME_LENGTH];
    int len_s = strlen(search_name);

    for (int i = 0; i <= len_s; i++)
        lower_search[i] = tolower(search_name[i]);

    char lower_current[NAME_LENGTH];

    for (int i = 0; i < n; i++){
        int len_c = strlen(contacts[i].name);

        for (int j = 0; j <= len_c; j++)
            lower_current[j] = tolower(contacts[i].name[j]);

        if (strcmp(lower_current, lower_search) == 0)
            return i;
    }
    return -1;
}

void search_contact(const Contact contacts[], int n){
    char search_name[NAME_LENGTH];

    printf("\nNhap ten can tim: ");
    fgets(search_name, NAME_LENGTH, stdin);
    search_name[strcspn(search_name, "\n")] = 0;

    int index = find_index_by_name(contacts, n, search_name);

    if (index == -1){
        printf("Khong tim thay lien he '%s'.\n", search_name);
        return;
    }

    printf("\n=== THONG TIN LIEN HE ===\n");
    printf("Ten: %s\n", contacts[index].name);
    printf("So dien thoai: %s\n", contacts[index].phoneNumber);
    printf("Email: %s\n", contacts[index].email);
}

void delete_contact(Contact contacts[], int *n){
    if (*n == 0){
        printf("Danh ba rong.\n");
        return;
    }

    char name_to_delete[NAME_LENGTH];

    printf("\nNhap ten lien he can xoa: ");
    fgets(name_to_delete, NAME_LENGTH, stdin);
    name_to_delete[strcspn(name_to_delete, "\n")] = 0;

    int index = find_index_by_name(contacts, *n, name_to_delete);

    if (index == -1){
        printf("Khong tim thay lien he '%s'.\n", name_to_delete);
        return;
    }

    for (int i = index; i < *n - 1; i++){
        contacts[i] = contacts[i + 1];
    }

    (*n)--;
    printf("=> Da xoa thanh cong!\n");
}

