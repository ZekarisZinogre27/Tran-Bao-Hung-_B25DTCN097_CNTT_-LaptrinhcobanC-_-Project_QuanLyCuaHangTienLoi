#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define MAX 100

typedef struct{
	char productId[10];
	char name[50];
	int quantity;
	char unit[10];
	char status[50];
}Item;
Item items[MAX];
int itemCount = 0;

typedef struct{
    char productId[10];
    int amount;
    char type[5];
} Transaction;
Transaction transactions[MAX];
int transactionCount = 0;

int isLetter(char c){
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
}

void trim(char *str) {
    int start = 0;
    while (isspace((unsigned char)str[start])) start++;
    int end = strlen(str) - 1;
    while (end >= start && isspace((unsigned char)str[end])) end--;
    int i, j = 0;
    for (i = start; i <= end; i++, j++) {
        str[j] = str[i];
    }
    str[j] = '\0';
}

int isValidName(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isLetter(str[i])) return 1;
    }
    return 0;
}

int getNumber(int min, int max){
    int num;
    char buffer[50];
    while(1){
        printf("Nhap lua chon (%d - %d): ", min, max);
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0;
        int valid = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isdigit(buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (!valid || strlen(buffer) == 0) {
            printf("Vui long nhap so hop le.\n");
            continue;
        }
        num = atoi(buffer);
        if (num < min || num > max) {
            printf("Lua chon phai trong khoang %d - %d.\n", min, max);
            continue;
        }
        return num;
    }
}

void CreateNewMaterial() {
    if (itemCount >= MAX) {
        printf("Danh sach kho hang da day.\n");
        return;
    }

    while (1) {
        printf("Nhap ma hang hoa: ");
        fgets(items[itemCount].productId, sizeof(items[itemCount].productId), stdin);
        items[itemCount].productId[strcspn(items[itemCount].productId, "\n")] = 0;

        if (strlen(items[itemCount].productId) == 0) {
            printf("Ma hang hoa khong duoc de trong.\n");
            continue;
        }

        int dup = 0;
        for (int i = 0; i < itemCount; i++) {
            if (strcmp(items[i].productId, items[itemCount].productId) == 0) {
                dup = 1;
                break;
            }
        }
        if (dup) {
            printf("Ma hang hoa da ton tai. Vui long nhap ma khac.\n");
            continue;
        }
        break;
    }

    do {
        printf("Nhap ten hang hoa: ");
        fgets(items[itemCount].name, sizeof(items[itemCount].name), stdin);
        items[itemCount].name[strcspn(items[itemCount].name, "\n")] = 0;
        trim(items[itemCount].name);
        if (!isValidName(items[itemCount].name))
            printf("Ten hang hoa khong hop le. Phai co it nhat mot ky tu chu.\n");
    } while (!isValidName(items[itemCount].name));

    char buffer[20];
    do {
        printf("Nhap so luong (>=0): ");
        fgets(buffer, sizeof(buffer), stdin);
    } while (sscanf(buffer, "%d", &items[itemCount].quantity) != 1 || items[itemCount].quantity < 0);

    do {
        printf("Nhap don vi (Cai/Kg/Hop): ");
        fgets(items[itemCount].unit, sizeof(items[itemCount].unit), stdin);
        items[itemCount].unit[strcspn(items[itemCount].unit, "\n")] = 0;
        trim(items[itemCount].unit);

        if (strlen(items[itemCount].unit) == 0 ||
            (strcmp(items[itemCount].unit, "Cai") != 0 &&
             strcmp(items[itemCount].unit, "Kg") != 0 &&
             strcmp(items[itemCount].unit, "Hop") != 0)) {

            printf("Don vi khong hop le. Chi chap nhan Cai / Kg / Hop.\n");
            items[itemCount].unit[0] = '\0';
        }
    } while (strlen(items[itemCount].unit) == 0);
    
    strcpy(items[itemCount].status, "Con su dung");

    itemCount++;
    printf("Them mat hang thanh cong (status = Con su dung).\n");
}

void UpdateExistedProduct(){
    if (itemCount == 0) {
        printf("Danh sach rong.\n");
        return;
    }

    char id[10];
    printf("Nhap ma don hang can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = -1;
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].productId, id) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Khong tim thay mat hang %s\n", id);
        return;
    }

    do {
        printf("Cap nhat ten hang (hien tai: %s): ", items[index].name);
        fgets(items[index].name, sizeof(items[index].name), stdin);
        items[index].name[strcspn(items[index].name, "\n")] = 0;
        trim(items[index].name);
        if (!isValidName(items[index].name))
            printf("Ten hang hoa khong hop le. Phai co it nhat mot ky tu chu.\n");
    } while (!isValidName(items[index].name));

    char input[50];
    do {
        printf("Cap nhat so luong (hien tai: %d): ", items[index].quantity);
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &items[index].quantity) != 1 || items[index].quantity < 0) {
            printf("So luong phai la so >= 0.\n");
        } else break;
    } while (1);

    do {
        printf("Cap nhat don vi (hien tai: %s): ", items[index].unit);
        fgets(items[index].unit, sizeof(items[index].unit), stdin);
        items[index].unit[strcspn(items[index].unit, "\n")] = 0;
        trim(items[index].unit);

        if(strlen(items[index].unit) == 0 ||
           (strcmp(items[index].unit, "Cai") != 0 &&
            strcmp(items[index].unit, "Kg") != 0 &&
            strcmp(items[index].unit, "Hop") != 0)) {
            printf("Don vi chi hop le: Cai / Kg / Hop.\n");
            items[index].unit[0] = '\0';
   		}
	}while(strlen(items[index].unit) == 0);

    int stus;
    do {
        printf("Cap nhat trang thai (1.Con su dung, 2.Da het han): ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &stus) != 1 || (stus != 1 && stus != 2)) {
            printf("Lua chon khong hop le.\n");
        } else break;
    } while (1);

    if (stus == 1) strcpy(items[index].status, "Con su dung");
    else strcpy(items[index].status, "Da het han");

    printf("Cap nhat thanh cong.\n");
}

void ManagementStatus() {
    if (itemCount == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    char id[10];
    printf("Nhap ma hang hoa can khoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = -1;
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].productId, id) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay mat hang %s.\n", id);
        return;
    }
    strcpy(items[index].status, "Da khoa");

    printf("Mat hang %s da duoc khoa thanh cong.\n", id);
}

void FindMaterial(){
    if (itemCount == 0) {
        printf("Danh sach rong.\n");
        return;
    }
    int choice;
	printf("|=================|\n");
	printf("||Tim kiem theo: ||\n");
	printf("||1.ID           ||\n");
	printf("||2.Ten          ||\n");
	printf("|=================|\n");
	choice = getNumber(1, 2);
    char keyword[50];
    do {
        printf("Nhap tu khoa can tim: ");
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = 0;
        trim(keyword);
        if (strlen(keyword) == 0) {
            printf("Tu khoa khong duoc de trong.\n");
        }
    } while (strlen(keyword) == 0);
    int found = 0;
    for (int i = 0; i < itemCount; i++) {
        int match = 0;
        if (choice == 1) {
            if (strcmp(items[i].productId, keyword) == 0) match = 1;
        } else if (choice == 2) {
            if (strstr(items[i].name, keyword) != NULL) match = 1;
        }
        if(match) {
            found = 1;
            printf("|============================\n");
            printf("||  Thong tin hang hoa  \n");
            printf("||ID: %s\n", items[i].productId);
            printf("||Ten: %s\n", items[i].name);
            printf("||So luong: %d\n", items[i].quantity);
            printf("||Don vi: %s\n", items[i].unit);
            printf("||Trang thai: %s\n", items[i].status);
            printf("|============================\n");
        }
    }
    if (!found) {
        printf("Khong tim thay ket qua phu hop voi tu khoa: %s\n", keyword);
    }
}

void ListMaterials(){
    if (itemCount == 0) {
        printf("Danh sach hang hoa rong.\n");
        return;
    }
    int perPage = 10;
    int totalPages = (itemCount + perPage - 1) / perPage;
    int page = 1;
    char input[10];
    while (1) {
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > itemCount) end = itemCount;
        printf("==================== DANH SACH HANG HOA (Trang %d/%d) ====================\n", page,totalPages);
        printf("%-10s | %-20s | %-10s | %-10s | %-15s\n", 
               "ID ", "Ten hang: ", "So luong: ", "Don vi: ", "Trang thai: ");
        printf("--------------------------------------------------------------------------\n");
        for (int i = start; i < end; i++) {
            printf("%-10s | %-20s | %-10d | %-10s | %-15s\n",
				items[i].productId,
                items[i].name,
           		items[i].quantity,
                items[i].unit,
                items[i].status);
        }
        printf("--------------------------------------------------------------------------\n");
        printf("Nhap 'n' trang sau, 'p' trang truoc, 'e' de thoat: ");
        fgets(input, sizeof(input), stdin);

        if (input[0] == 'n' || input[0] == 'N') {
            if (page < totalPages) page++;
            else printf("Ban dang o trang cuoi.\n");
        }
        else if (input[0] == 'p' || input[0] == 'P') {
            if (page > 1) page--;
            else printf("Ban dang o trang dau.\n");
        }
        else if (input[0] == 'e' || input[0] == 'E') {
            break;
        }
        else {
            printf("Lua chon khong hop le.\n");
        }
    }
}

void SortingMaterials(){
    if (itemCount == 0) {
        printf("Danh sach hang hoa rong.\n");
        return;
    }

    int choice;
    char input[10];
    printf("|======SAP XEP DANH SACH======|\n");
    printf("||1. Theo ten (A-Z)          ||\n");
    printf("||2. Theo so luong (tang dan)||\n");
    printf("|=============================|\n");
    choice = getNumber(1, 2);
    if (choice == 1) {
        for (int i = 0; i < itemCount - 1; i++) {
            for (int j = i + 1; j < itemCount; j++) {
                if (strcmp(items[i].name, items[j].name) > 0) {
                    Item temp = items[i];
                    items[i] = items[j];
                    items[j] = temp;
                }
            }
        }
        printf("Sap xep theo ten thanh cong.\n");
    }
    else if (choice == 2) {
        for (int i = 0; i < itemCount - 1; i++) {
            for (int j = i + 1; j < itemCount; j++) {
                if (items[i].quantity > items[j].quantity) {
                    Item temp = items[i];
                    items[i] = items[j];
                    items[j] = temp;
                }
            }
        }
        printf("Sap xep theo so luong thanh cong.\n");
    }
    else {
        printf("Lua chon khong hop le.\n");
        return;
    }
    ListMaterials();
}

void InOutTransaction(){
    if(itemCount == 0){
        printf("Danh sach rong.\n");
        return;
    }
    char id[10];
    printf("Nhap ma hang hoa: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int index = -1;
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].productId, id) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay mat hang %s\n", id);
        return;
    }

    int choice;
    printf("|===Chon Kieu Giao Dich===|\n");
    printf("||1. Nhap hang (IN)      ||\n");
    printf("||2. Xuat hang (OUT)     ||\n");
    printf("|=========================|\n");
    choice = getNumber(1, 2);

    int amount;
    char buffer[20];
    do {
        printf("Nhap so luong: ");
        fgets(buffer, sizeof(buffer), stdin);
    } while (sscanf(buffer, "%d", &amount) != 1 || amount <= 0);

    if(choice == 1) {
        items[index].quantity += amount;
        strcpy(transactions[transactionCount].productId, id);
        transactions[transactionCount].amount = amount;
        strcpy(transactions[transactionCount].type, "IN");
        transactionCount++;
        printf("Nhap hang hoa %s thanh cong. So luong hien tai: %d\n", id, items[index].quantity);
    } else {
        if (strcmp(items[index].status, "Con su dung") != 0) {
            printf("Hang hoa %s khong Active -> Khong the xuat.\n", id);
            return;
        }
        if (amount > items[index].quantity) {
            printf("So luong xuat lon hon ton kho -> Khong the xuat.\n");
            return;
        }
        items[index].quantity -= amount;
        strcpy(transactions[transactionCount].productId, id);
        transactions[transactionCount].amount = amount;
        strcpy(transactions[transactionCount].type, "OUT");
        transactionCount++;
        printf("Xuat hang hoa %s thanh cong. So luong con lai: %d\n", id, items[index].quantity);
    }
}

void HistoryTransaction(){
    if (transactionCount == 0) {
        printf("Chua co giao dich nao.\n");
        return;
    }
    char id[10];
    printf("Nhap ma hang hoa can xem lich su: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;
    int found = 0;
    printf("=========== Lich su giao dich cua %s ===========\n", id);
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].productId, id) == 0) {
            printf("- %s: %d\n", 
                strcmp(transactions[i].type, "IN") == 0 ? "Nhap (IN)" : "Xuat (OUT)",
			transactions[i].amount);
            found = 1;
        }
    }
    if(!found){
        printf("Vat tu %s chua co giao dich nhap/xuat.\n", id);
    }
}

int main(){
    int choice;
    char input[100];

    do {
        printf("|=========Menu quan ly cua hang tien loi=========|\n");
        printf("||1.Them mat hang moi.                          ||\n");
        printf("||2.Cap nhat thong tin.                         ||\n");
        printf("||3.Quan ly trang thai (Khoa/Xoa).              ||\n");
        printf("||4.Tra cuu (Tim kiem).                         ||\n");
        printf("||5.Danh sach (Phan trang).                     ||\n");
        printf("||6.Sap xep danh sach hang hoa.                 ||\n");
        printf("||7.Giao dich Xuat/nhap.                        ||\n");
        printf("||8.Lich su giao dich.                          ||\n");
        printf("||9.Thoat va ket thuc chuong trinh.             ||\n");
        printf("|================================================|\n");
        choice = getNumber(1, 9);
		switch(choice){
			case 1:
				CreateNewMaterial();
				break;
			case 2:
				UpdateExistedProduct();
				break;
			case 3:
				ManagementStatus();
				break;
			case 4:
				FindMaterial();
				break;
			case 5:
				ListMaterials();
				break;
			case 6:
				SortingMaterials();
				break;
			case 7:
				InOutTransaction();
				break;
			case 8:
				HistoryTransaction();
				break;
			case 9:
				printf("Thoat va ket thuc chuong trinh.\n");
				break;
			default:
				printf("Lua chon khong hop le. Vui long nhap lai.\n");
		}
	}while(choice!=9);
	return 0;
}
