#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    char id[20];
    char name[50];
    float importPrice;
    float salePrice;
    int quantity;
};

void inputlist(struct Product a[], int *n);
void display(struct Product a[], int n);
void importProduct(struct Product a[], int n, float *revenue);
void updateProduct(struct Product a[], int n);
void sortProduct(struct Product a[], int n);
void searchProduct(struct Product a[], int n);
void sellProduct(struct Product a[], int n, float *revenue);

int main() {
    struct Product a[MAX];
    int n = 0;
    float revenue = 0;
    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap danh sach san pham ban dau\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap them san pham (tang so luong / them moi)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (tang/giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Xem doanh thu hien tai\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: inputlist(a, &n); break;
            case 2: display(a, n); break;
            case 3: importProduct(a, n, &revenue); break;
            case 4: updateProduct(a, n); break;
            case 5: sortProduct(a, n); break;
            case 6: searchProduct(a, n); break;
            case 7: sellProduct(a, n, &revenue); break;
            case 8: printf("Doanh thu hien tai: %.2f\n", revenue); break;
            case 0: printf("Thoat chuong trinh.\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while(choice != 0);

    return 0;
}

void inputlist(struct Product a[], int *n) {
    printf("Nhap so luong san pham: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\nSan pham thu %d\n", i + 1);

        printf("Ma san pham: ");
        fgets(a[i].id, 20, stdin); a[i].id[strcspn(a[i].id, "\n")] = 0;

        printf("Ten san pham: ");
        fgets(a[i].name, 50, stdin); a[i].name[strcspn(a[i].name, "\n")] = 0;

        printf("Gia nhap: ");
        scanf("%f", &a[i].importPrice);

        printf("Gia ban: ");
        scanf("%f", &a[i].salePrice);

        printf("So luong: ");
        scanf("%d", &a[i].quantity);
        getchar();
    }
}

void display(struct Product a[], int n) {
    printf("\n%-10s %-20s %-10s %-10s %-10s\n",
        "Ma", "Ten SP", "Gia nhap", "Gia ban", "So luong");

    for (int i = 0; i < n; i++) {
        printf("%-10s %-20s %-10.2f %-10.2f %-10d\n",
            a[i].id, a[i].name, a[i].importPrice, a[i].salePrice, a[i].quantity);
    }
}

void importProduct(struct Product a[], int n, float *revenue) {
    char id[20];
    getchar();
    printf("Nhap ma san pham: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    int amount;
    printf("Nhap so luong nhap: ");
    scanf("%d", &amount);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            a[i].quantity += amount;

            *revenue -= amount * a[i].importPrice;

            printf("Da nhap hang. So luong moi: %d\n", a[i].quantity);
            return;
        }
    }

    printf("San pham moi – nhap thong tin:\n");
    strcpy(a[n].id, id);

    getchar();
    printf("Ten san pham: ");
    fgets(a[n].name, 50, stdin); a[n].name[strcspn(a[n].name, "\n")] = 0;

    printf("Gia nhap: ");
    scanf("%f", &a[n].importPrice);

    printf("Gia ban: ");
    scanf("%f", &a[n].salePrice);

    a[n].quantity = amount;

    *revenue -= amount * a[n].importPrice;

    printf("Them san pham moi thanh cong!\n");
}

void updateProduct(struct Product a[], int n) {
    char id[20];
    getchar();
    printf("Nhap ma san pham can cap nhat: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            printf("Ten moi: ");
            fgets(a[i].name, 50, stdin); a[i].name[strcspn(a[i].name, "\n")] = 0;

            printf("Gia nhap moi: ");
            scanf("%f", &a[i].importPrice);

            printf("Gia ban moi: ");
            scanf("%f", &a[i].salePrice);

            printf("So luong moi: ");
            scanf("%d", &a[i].quantity);

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay san pham!\n");
}

void sortProduct(struct Product a[], int n) {
    int choice;
    printf("1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &choice);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int cond = (choice == 1) ? 
                       (a[i].salePrice > a[j].salePrice) :
                       (a[i].salePrice < a[j].salePrice);

            if (cond) {
                struct Product tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

void searchProduct(struct Product a[], int n) {
    char name[50];
    getchar();
    printf("Nhap ten can tim: ");
    fgets(name, 50, stdin); name[strcspn(name, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(a[i].name, name)) {
            printf("%-10s %-20s %-10.2f %-10.2f %-10d\n",
                a[i].id, a[i].name, a[i].importPrice, a[i].salePrice, a[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay san pham!\n");
}

void sellProduct(struct Product a[], int n, float *revenue) {
    char id[20];
    getchar();

    printf("Nhap ma san pham ban: ");
    fgets(id, 20, stdin); id[strcspn(id, "\n")] = 0;

    int amount;
    printf("Nhap so luong ban: ");
    scanf("%d", &amount);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            if (a[i].quantity == 0) {
                printf("Het hang!\n");
                return;
            }
            if (amount > a[i].quantity) {
                printf("Khong du hang!\n");
                return;
            }

            a[i].quantity -= amount;

            *revenue += amount * a[i].salePrice;

            printf("Ban thanh cong! So luong con lai: %d\n", a[i].quantity);
            return;
        }
    }

    printf("Khong tim thay san pham!\n");
}

