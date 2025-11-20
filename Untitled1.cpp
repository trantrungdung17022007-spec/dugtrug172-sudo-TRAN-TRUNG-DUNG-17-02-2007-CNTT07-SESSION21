#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    char id[20];
    char name[50];
    char author[50];
    float price;
    char category[30];
};

void inputBooks(struct Book a[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar(); // xoá \n

    for (int i = 0; i < *n; i++) {
        printf("\nNhap sach thu %d\n", i+1);

        printf("Ma sach: ");
        fgets(a[i].id, 20, stdin); a[i].id[strcspn(a[i].id, "\n")] = 0;

        printf("Ten sach: ");
        fgets(a[i].name, 50, stdin); a[i].name[strcspn(a[i].name, "\n")] = 0;

        printf("Tac gia: ");
        fgets(a[i].author, 50, stdin); a[i].author[strcspn(a[i].author, "\n")] = 0;

        printf("Gia: ");
        scanf("%f", &a[i].price);
        getchar();

        printf("The loai: ");
        fgets(a[i].category, 30, stdin); a[i].category[strcspn(a[i].category, "\n")] = 0;
    }
}

void display(struct Book a[], int n) {
    printf("\n%-10s %-20s %-20s %-10s %-15s\n",
           "Ma", "Ten sach", "Tac gia", "Gia", "The loai");

    for (int i = 0; i < n; i++) {
        printf("%-10s %-20s %-20s %-10.2f %-15s\n",
               a[i].id, a[i].name, a[i].author, a[i].price, a[i].category);
    }
}

void displayOne(struct Book b) {
    printf("%-10s %-20s %-20s %-10.2f %-15s\n",
           b.id, b.name, b.author, b.price, b.category);
}

void insertAt(struct Book a[], int *n) {
    int pos;
    printf("Nhap vi tri chen (0 -> %d): ", *n);
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        a[i] = a[i-1];
    }

    printf("Nhap thong tin sach moi:\n");

    printf("Ma sach: ");
    fgets(a[pos].id, 20, stdin); a[pos].id[strcspn(a[pos].id, "\n")] = 0;

    printf("Ten sach: ");
    fgets(a[pos].name, 50, stdin); a[pos].name[strcspn(a[pos].name, "\n")] = 0;

    printf("Tac gia: ");
    fgets(a[pos].author, 50, stdin); a[pos].author[strcspn(a[pos].author, "\n")] = 0;

    printf("Gia: ");
    scanf("%f", &a[pos].price);
    getchar();

    printf("The loai: ");
    fgets(a[pos].category, 30, stdin); a[pos].category[strcspn(a[pos].category, "\n")] = 0;

    (*n)++;
}

void deleteById(struct Book a[], int *n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can xoa: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    int found = -1;

    for (int i = 0; i < *n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }

    for (int i = found; i < *n - 1; i++) {
        a[i] = a[i+1];
    }

    (*n)--;
    printf("Da xoa thanh cong!\n");
}

void updateById(struct Book a[], int n) {
    char id[20];
    getchar();
    printf("Nhap ma sach can cap nhat: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            printf("Cap nhat thong tin sach:\n");

            printf("Ten sach moi: ");
            fgets(a[i].name, 50, stdin); a[i].name[strcspn(a[i].name, "\n")] = 0;

            printf("Tac gia moi: ");
            fgets(a[i].author, 50, stdin); a[i].author[strcspn(a[i].author, "\n")] = 0;

            printf("Gia moi: ");
            scanf("%f", &a[i].price);
            getchar();

            printf("The loai moi: ");
            fgets(a[i].category, 30, stdin); a[i].category[strcspn(a[i].category, "\n")] = 0;

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay sach!\n");
}

void sortByPrice(struct Book a[], int n) {
    int c;
    printf("1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &c);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((c == 1 && a[i].price > a[j].price) ||
                (c == 2 && a[i].price < a[j].price)) {
                struct Book tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
        }
    }

    printf("Da sap xep xong!\n");
}

void searchByName(struct Book a[], int n) {
    char name[50];
    getchar();
    printf("Nhap ten can tim: ");
    fgets(name, 50, stdin); name[strcspn(name, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(a[i].name, name) != NULL) {
            displayOne(a[i]);
            found = 1;
        }
    }

    if (!found) printf("Khong tim thay sach!\n");
}

int main() {
    struct Book a[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Nhap danh sach sach\n");
        printf("2. Hien thi\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat thong tin sach\n");
        printf("6. Sap xep theo gia\n");
        printf("7. Tim kiem theo ten\n");
        printf("0. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputBooks(a, &n); break;
            case 2: display(a, n); break;
            case 3: insertAt(a, &n); break;
            case 4: deleteById(a, &n); break;
            case 5: updateById(a, n); break;
            case 6: sortByPrice(a, n); break;
            case 7: searchByName(a, n); break;
            case 0: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    return 0;
}

