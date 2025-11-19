#include <stdio.h>
#include <string.h>
struct Product {
    char code[20];
    char name[100];
    float import_price;
    float sell_price;
    int quantity;
};
struct Product products[100];
int num_products = 0;
float revenue = 0.0;
void displayMenu() {
    printf("\nMENU\n");
    printf("1. Nhap so luong va thong tin san pham.\n");
    printf("2. Hien thi danh sach san pham.\n");
    printf("3. Nhap san pham.\n");
    printf("4. Cap nhat thong tin san pham.\n");
    printf("5. Sap xep san pham theo gia (tang/giam).\n");
    printf("6. Tim kiem san pham.\n");
    printf("7. Ban san pham.\n");
    printf("8. Doanh thu hien tai.\n");
    printf("9. Thoat\n");
    printf("Lua chon cua ban: ");
}
void inputProducts() {
    printf("Nhap so luong san pham: ");
    scanf("%d", &num_products);
    getchar();
    for (int i = 0; i < num_products; i++) {
        printf("San pham %d:\n", i + 1);
        printf("Ma san pham: ");
        fgets(products[i].code, sizeof(products[i].code), stdin);
        products[i].code[strcspn(products[i].code, "\n")] = 0;
        printf("Ten san pham: ");
        fgets(products[i].name, sizeof(products[i].name), stdin);
        products[i].name[strcspn(products[i].name, "\n")] = 0;
        printf("Gia nhap: ");
        scanf("%f", &products[i].import_price);
        printf("Gia ban: ");
        scanf("%f", &products[i].sell_price);
        printf("So luong: ");
        scanf("%d", &products[i].quantity);
        getchar();
        revenue -= products[i].quantity * products[i].import_price;
    }
}
void displayProducts() {
    if (num_products == 0) {
        printf("Khong co san pham nao.\n");
        return;
    }
    for (int i = 0; i < num_products; i++) {
        printf("San pham %d:\n", i + 1);
        printf("Ma san pham: %s\n", products[i].code);
        printf("Ten san pham: %s\n", products[i].name);
        printf("Gia nhap: %.2f\n", products[i].import_price);
        printf("Gia ban: %.2f\n", products[i].sell_price);
        printf("So luong: %d\n", products[i].quantity);
        printf("\n");
    }
}
void importProduct() {
    char code[20];
    int qty;
    printf("Nhap ma san pham can nhap: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;
    printf("Nhap so luong nhap: ");
    scanf("%d", &qty);
    getchar();
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].code, code) == 0) {
            products[i].quantity += qty;
            revenue -= qty * products[i].import_price;
            printf("Da nhap them so luong.\n");
            return;
        }
    }
    if (num_products >= 100) {
        printf("Mang da day.\n");
        return;
    }
    strcpy(products[num_products].code, code);
    printf("Ten san pham: ");
    fgets(products[num_products].name, sizeof(products[num_products].name), stdin);
    products[num_products].name[strcspn(products[num_products].name, "\n")] = 0;
    printf("Gia nhap: ");
    scanf("%f", &products[num_products].import_price);
    printf("Gia ban: ");
    scanf("%f", &products[num_products].sell_price);
    products[num_products].quantity = qty;
    getchar();
    revenue -= qty * products[num_products].import_price;
    num_products++;
    printf("Da them san pham moi.\n");
}
void updateProduct() {
    char code[20];
    printf("Nhap ma san pham can cap nhat: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].code, code) == 0) {
            printf("Nhap thong tin moi cho san pham co ma %s:\n", code);
            printf("Ten san pham: ");
            fgets(products[i].name, sizeof(products[i].name), stdin);
            products[i].name[strcspn(products[i].name, "\n")] = 0;
            printf("Gia nhap: ");
            scanf("%f", &products[i].import_price);
            printf("Gia ban: ");
            scanf("%f", &products[i].sell_price);
            printf("So luong: ");
            scanf("%d", &products[i].quantity);
            getchar();
            printf("Da cap nhat.\n");
            return;
        }
    }
    printf("Khong tim thay ma san pham.\n");
}
void sortProductsByPrice() {
    int order;
    printf("Sap xep theo gia ban: 1. Tang dan, 2. Giam dan: ");
    scanf("%d", &order);
    getchar();
    for (int i = 0; i < num_products - 1; i++) {
        for (int j = i + 1; j < num_products; j++) {
            if ((order == 1 && products[i].sell_price > products[j].sell_price) ||
                (order == 2 && products[i].sell_price < products[j].sell_price)) {
                Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }
    printf("Da sap xep.\n");
}
void searchProduct() {
    char name[100];
    printf("Nhap ten san pham can tim: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;
    int found = 0;
    for (int i = 0; i < num_products; i++) {
        if (strstr(products[i].name, name) != NULL) {
            printf("San pham %d:\n", i + 1);
            printf("Ma san pham: %s\n", products[i].code);
            printf("Ten san pham: %s\n", products[i].name);
            printf("Gia nhap: %.2f\n", products[i].import_price);
            printf("Gia ban: %.2f\n", products[i].sell_price);
            printf("So luong: %d\n", products[i].quantity);
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("Khong tim thay san pham.\n");
    }
}
void sellProduct() {
    char code[20];
    int qty;
    printf("Nhap ma san pham can ban: ");
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;
    printf("Nhap so luong ban: ");
    scanf("%d", &qty);
    getchar();
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].code, code) == 0) {
            if (products[i].quantity == 0) {
                printf("Het hang.\n");
                return;
            }
            if (qty > products[i].quantity) {
                printf("Khong con du hang.\n");
                return;
            }
            products[i].quantity -= qty;
            revenue += qty * products[i].sell_price;
            printf("Da ban san pham.\n");
            return;
        }
    }
    printf("Khong tim thay ma san pham.\n");
}
void displayRevenue() {
    printf("Doanh thu hien tai: %.2f\n", revenue);
}
int main() {
    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // consume newline
        switch (choice) {
            case 1:
                inputProducts();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                importProduct();
                break;
            case 4:
                updateProduct();
                break;
            case 5:
                sortProductsByPrice();
                break;
            case 6:
                searchProduct();
                break;
            case 7:
                sellProduct();
                break;
            case 8:
                displayRevenue();
                break;
            case 9:
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon khong hop le.\n");
        }
    }
    return 0;
}
