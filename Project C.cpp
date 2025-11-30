#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>
#include <ctype.h>
typedef struct {
	char matId[10];
	char name [100];
	char unit [100];
	int quantity;
	int status;
}Material;
typedef struct {
	char stranId[20];
	char matId[10];
	char type[5];
	char date[20];
}Transaction;
void trim(char *str) {
    char *end;
    while(*str && isspace((unsigned char)*str)) str++;
    if(*str == 0) return;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end+1) = '\0';
}

void getstringletteronly(char *string, char title[], int size) {
    int valid;
    do {
        printf("%s", title);
        fgets(string, size, stdin);
        string[strcspn(string, "\n")] = '\0';
        if (strlen(string) == 0) {
            printf("Khong duoc de rong, vui long nhap lai.\n");
            valid = 0;
            continue;
        }
        valid = 1;
        for (int i = 0; i < strlen(string); i++) {
            if (!((string[i] >= 'A' && string[i] <= 'Z') || 
                  (string[i] >= 'a' && string[i] <= 'z') ||
                  string[i] == ' ')) {
                valid = 0;
                printf("Chi duoc nhap chu cai va khoang trang. Vui long nhap lai.\n");
                break;
            }
        }
    } while (!valid);
}
void getstring(char *string,char title[],int size){
	int i;
	do{
		printf("%s",title);
		fgets(string,size,stdin);
		string[strcspn(string,"\n")] = '\0';
		if (strlen(string) == 0){
			printf("Khong duoc de rong,vui long nhap ten\n");
		}
	}while (strlen(string)==0);
}
int isDuplicateId(Material array[], int size, char matId[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(array[i].matId, matId) == 0)
            return 1;
    }
    return 0;
}
int getInt(char *msg) {
    char input[100];
    int number;
    while (1) {
        printf("%s", msg);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            printf("Khong duoc de rong,Vui long nhap lai\n");
            continue;
        }
        int valid = 1;
        for (int i = 0; i < strlen(input); i++) {
            if (input[i] < '0' || input[i] > '9') {
                valid = 0;
                break;
            }
        }
        if (!valid) {
            printf("khong hop le\n");
            continue;
        }
        number = atoi(input);
        if (number < 0) {
            printf("So luong phai >= 0. Vui long nhap lai!\n");
            continue;
        }

        return number;
    }
}
void statusmateri(Material array[], int pos) {
    char input[100];
    while (1) {
        printf("Nhap trang thai (0:het han/1:con su dung): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            printf("Khong duoc de rong, vui long nhap lai\n");
            continue;
        }
        if (strcmp(input, "0") != 0 && strcmp(input, "1") != 0) {
            printf("Chi duoc nhap 0 hoac 1!\n");
            continue;
        }
        array[pos].status = atoi(input);
        if (array[pos].status == 0)
            printf("Het han\n");
        else
            printf("Con su dung\n");

        break;
    }
}
void NewMateri(Material array[],int *size){
	int index;
	int currentindex = *size;
	printf("Nhap so luong hang muon them:");
	scanf("%d",&index);
	getchar();
	for (int i=*size;i<*size+index;i++){
		int pos = i;
		printf("vat tu thu:%d\n",pos +1);
	do {
		getstring(array[pos].matId,"Nhap ID:",sizeof(array[pos].matId));
		if(isDuplicateId(array,pos,array[pos].matId)){
			printf("Id vat tu da ton tai,vui long nhap lai\n");
		}
	}while (isDuplicateId(array,pos,array[pos].matId));
	getstring(array[pos].name,"Nhap ten vat tu:",sizeof(array[pos].name));
	getstringletteronly(array[pos].unit,"nhap don vi vat tu:",sizeof(array[pos].unit));
	array[pos].quantity = getInt ("Nhap so luong hang:");
	statusmateri(array,pos);
}
	(*size)+= index;
	printf("them hang thanh cong!");
}
void updatemateri(Material array[], int *size) {
    char id[10];
    printf("Nhap ID san pham muon cap nhat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int found = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(array[i].matId, id) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay vat tu!\n");
        return;
    }

    printf(" Cap nhat vat tu %s\n", array[found].matId);
    getstring(array[found].name, "Nhap ten moi: ", sizeof(array[found].name));
    getstring(array[found].unit, "Nhap don vi moi: ", sizeof(array[found].unit));
    do {
        printf("Nhap so luong moi: ");
        scanf("%d", &array[found].quantity);
        if (array[found].quantity < 0)
            printf("So luong khong hop le!\n");
    } while (array[found].quantity < 0);

    getchar();
    statusmateri(array, found);

    printf("Cap nhat thanh cong!\n");
}
void deletemateri(Material array[],int *size){
	char index[100];
	while (getchar() != '\n');
	printf("Nhap id vat tu muon xoa:");
	fgets(index,sizeof(index),stdin);
	index[strcspn(index,"\n")]='\0';
	int found = -1;
	for (int i=0;i<*size;i++){
		if(strcmp(array[i].matId,index)==0){
			found = i;
			break;	
		}
	}
	if (found == -1){
		printf("Khong tim thay san pham\n");
		return;
	}
	for(int i=found;i<*size-1;i++){
		array[i] = array[i+1];
	}
	(*size)--;
	printf("\nvat tu da bi xoa");
}
void lockmateri(Material array[], int *size) {
    char id[20];
    while (getchar() != '\n'); 
    printf("Nhap ID vat tu muon khoa:");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id,"\n")] ='\0';
    int found = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(array[i].matId, id) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        printf("Khong tim thay vat tu!\n");
        return;
    }
    if (array[found].status == 1) {
        array[found].status = 0;
        printf("da khoa\n");
    } else {
        array[found].status = 1;
        printf("da bo khoa\n");
    }
    printf("ID: %s|Name: %s|Unit: %s|Quantity: %d|Status: %s\n",array[found].matId,array[found].name,array[found].unit,array[found].quantity,array[found].status? "bo Khoa" : "khoa");
}
void searchmateriid(Material array[], int *size) {
    char id[20];
    printf("Nhap ID vat tu can tim:");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    for (int i = 0; i < *size; i++) {
        if (strcmp(array[i].matId, id) == 0) {
printf("\n--------------------------------------------------------------------\n");
printf("ID: %s|Name: %s|Unit: %s|Quantity: %d|Status: %s\n",array[i].matId,array[i].name,array[i].unit,array[i].quantity,array[i].status? "Con su dung" : "Het han");
            return;
        }
    }
    printf("Khong tim thay vat tu\n");
}
void searchnamemateri(Material array[],int *size){
	char materinamesearch[100];
	int i;
	int valid = 0;
	while (getchar() != '\n');
	do{
	printf("Nhap ten vat tu can tim:");
	fgets(materinamesearch,sizeof(materinamesearch),stdin);
	materinamesearch[strcspn(materinamesearch,"\n")]='\0';
	if(strlen(materinamesearch)==0){
		printf("Khong hop le,vui long nhap lai");
	}
	valid = 1;
        for (int i = 0; i < strlen(materinamesearch); i++) {
            if (!((materinamesearch[i] >= 'A' && materinamesearch[i] <= 'Z') || 
                  (materinamesearch[i] >= 'a' && materinamesearch[i] <= 'z'))) {
                  	valid =0;
                  	printf("vui long nhap lai\n");
        }
        }
    }while(!valid);
	int found =0;
	for(int i=0;i<*size;i++){
		if(_stricmp(array[i].name,materinamesearch)==0){
			found = 1;
			printf("----------------------------\n");
			printf("Tim thay vat tu\n");
			printf("ID :%s|Name:%s|Quantity:%d|status:%s\n",array[i].matId,array[i].name,array[i].quantity,array[i].status?"con su dung":"het han");
		}
	}
	if(!found){
		printf("Khong tim thay vat tu\n");
	}
}
void listmateri(Material array[], int *size) {
    if (*size == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int perPage = 5;
    int totalPages = (*size + perPage - 1) / perPage;
    int page = 1;
    while (1) {
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > *size) end = *size;
        printf("\n----- Trang %d / %d -----\n", page, totalPages);
        for (int i = start; i < end; i++) {
            printf("ID: %s | Name: %s | Unit: %s | Quantity: %d | Status: %s\n",array[i].matId,array[i].name,array[i].unit,array[i].quantity,array[i].status ? "Con su dung" : "Het han");
            printf("--------------------------------------------------------------------\n");
        }
        printf("\nNhan N de xem trang sau|Nhan P de xem trang truoc|Nhan Q de thoat\n");
        char c = getch();
        if (c == 'n' || c == 'N') {
            if (page < totalPages)
                page++;
        }
        else if (c == 'p' || c == 'P') {
            if (page > 1)
                page--;
        }
        else if (c == 'q' || c == 'Q') {
            break;
        }
    }
}
void sortmateridecrease(Material array[], int *size) {
    int i, j;
    for (i = 0; i < *size - 1; i++) {
        for (j = i + 1; j < *size; j++) {
            if (strcmp(array[i].matId, array[j].matId) < 0) {
                Material temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    printf("danh sach sap xep theo thu tu giam dan\n");
    for (i = 0; i < *size; i++) {
        printf("ID: %s|Name: %s|Unit: %s|Quantity: %d|Status: %s\n",array[i].matId,array[i].name,array[i].unit,array[i].quantity,array[i].status? "Con su dung" : "Het han");
        printf("\n--------------------------------------------------------------------\n");
    }
}
void sortmateriincrease(Material array[], int *size) {
    int i, j;
    for (i = 0; i < *size - 1; i++) {
        for (j = i + 1; j < *size; j++) {
            if (strcmp(array[i].matId, array[j].matId) > 0) {
                Material temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    printf("danh sach sap xep theo thu tu tang dan\n");
    for (i = 0; i < *size; i++) {
        printf("ID: %s|Name: %s|Unit: %s|Quantity: %d|Status: %s\n",array[i].matId,array[i].name,array[i].unit,array[i].quantity,array[i].status? "Con su dung" : "Het han");
        printf("\n--------------------------------------------------------------------\n");
    }
}
void addtransin(Material array[], int *size, Transaction Transarray[], int *transsize) {
    char id[10];
    int quantity;
    while (getchar() != '\n');
    printf("Nhap ID vat tu can nhap: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int pos = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(array[i].matId, id) == 0) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        printf("Khong tim thay vat tu!\n");
        return;
    }
    if (array[pos].status == 0) {
        printf("Vat tu da bi khoa, khong the thuc hien giao dich\n");
        return;
    }
    quantity = getInt("Nhap so luong nhap: ");
    array[pos].quantity += quantity;
    strcpy(Transarray[*transsize].matId, id);
    strcpy(Transarray[*transsize].type, "IN");
    sprintf(Transarray[*transsize].stranId, "T%03d",*transsize + 1);
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(Transarray[*transsize].date, sizeof(Transarray[*transsize].date), "%d/%m/%Y %H:%M", t);
    (*transsize)++;
    printf("Thong tin vat tu sau khi nhap-----------------\n");
    printf("ID: %s | Name: %s | Unit: %s | Quantity: %d | Status: %s\n",array[pos].matId,array[pos].name,array[pos].unit,array[pos].quantity,array[pos].status ? "Con su dung" : "Het han");
    printf("-----------------------------------------------------------------\n");
    printf("Nhap vat tu thanh cong!\n");
}

void addtransout(Material array[], int *size, Transaction Transarray[], int *transsize) {
    char id[10];
    int quantity;
    while (getchar() != '\n');
    printf("Nhap ID vat tu can xuat: ");
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = '\0';
    int pos = -1;
    for (int i = 0; i < *size; i++) {
        if (strcmp(array[i].matId, id) == 0) {
            pos = i;
            break;
        }
    }
    if (pos == -1) {
        printf("Khong tim thay vat tu!\n");
        return;
    }
    if (array[pos].status == 0) {
        printf("Vat tu da bi khoa, khong the thuc hien giao dich\n");
        return;
    }
    quantity = getInt("Nhap so luong xuat: ");
    if (quantity > array[pos].quantity) {
        printf("Khong du so luong de xuat!\n");
        return;
    }
    array[pos].quantity -= quantity;
    strcpy(Transarray[*transsize].matId, id);
    strcpy(Transarray[*transsize].type, "OUT");
    sprintf(Transarray[*transsize].stranId, "T%03d", *transsize + 1);
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(Transarray[*transsize].date, sizeof(Transarray[*transsize].date), "%d/%m/%Y %H:%M", t);
    (*transsize)++;
    printf("Thong tin vat tu sau khi xuat\n");
    printf("id: %s | Name: %s | Unit: %s | Quantity: %d | Status: %s\n",array[pos].matId, array[pos].name,array[pos].unit,array[pos].quantity,array[pos].status ? "Con su dung" : "Het han");
    printf("-----------------------------------------------------------------\n");
    printf("Xuat vat tu thanh cong!\n");
}
void historytrade(Material array[], int *size, Transaction Transarray[], int *transsize) {
    printf(" lich su giao dich vat tu\n");
    for (int i = 0; i < *transsize; i++) {
		printf("\n---------------------------------------------------------------------\n");
        printf("date: %s|loai giao dich: %s|id: %s\n",Transarray[i].date,strcmp(Transarray[i].type, "IN") == 0 ? "Nhap vat tu" : "Xuat vat tu",Transarray[i].stranId);
        }
    }
void minimenu(Material array[],int *size){
	int minichoice =0;
	int managechoice =0;
	int sortchoice = 0;
	int searchchoice = 0;
	int found;
	do {
		printf("\n---------------Menu---------------");
		printf("\n1.Them ma hang moi");
		printf("\n2.Cap nhat thong tin");
		printf("\n3.Quan ly trang thai(Khoa/xoa)");
		printf("\n4.Tra cuu (tim kiem)");
		printf("\n5.Danh sach(Phan trang)");
		printf("\n6.Sap xep danh sach");
		printf("\n7.thoat chuong trinh");
		printf("\nNhap lua chon:");
		if (scanf("%d", &minichoice)!= 1) {
    		printf("Vui long nhap lai.\n");
    		while (getchar() != '\n');	
   	 		continue;
   	 	}
   	 	if (minichoice <1 || minichoice > 7){
   	 		printf("vui long nhap lai\n");
   	 		continue;
			}
		while (getchar() != '\n');
		switch (minichoice){
			case 1:{
				NewMateri(array,size);
				break;
			}
			case 2:{
				updatemateri(array,size);
				break;
			}
			case 3:{
				do{
				printf("\nMenu khoa/xoa vat tu");
				printf("\n1.Khoa vat tu");
				printf("\n2.Xoa vat tu");
				printf("\n3.Quay lai mini menu");
				printf("\nNhap lua chon:");
				if (scanf("%d", &managechoice)!=1) {
    		printf("Vui long nhap lai.\n");
    			while (getchar() != '\n');
    				continue;
    			if (managechoice < 1 || managechoice >3){
    				printf("vui long nhap tu 1-3");
    				while (getchar() != '\n');
    				continue;
}
}
				switch(managechoice){
					case 1:{
						lockmateri(array,size);
						break;
					}
					case 2:{
						deletemateri(array,size);
						break;
					}
					case 3:{
						return minimenu(array,size);
						break;
					}
					default:{
						printf("vui long nhap tu 1-3");
						break;
					}
				}	
			}while(managechoice!=3);
				break;
			}
			case 4:{
				do{
					printf("-------menu tim kiem-------");
					printf("\n1.tim kiem theo id vat tu");
					printf("\n2.tim kiem theo ten vat tu");
					printf("\n3.quay ve menu");
					printf("\n.Nhap lua chon:");
					if (scanf("%d", &searchchoice)!=1) {
    					printf("Vui long nhap lai.\n");
   						 while (getchar() != '\n');
    					continue;
    				if (searchchoice < 1 || searchchoice >3){
    					printf("vui long nhap tu 1-3");
    					while (getchar() != '\n');
    					continue;
}
				}
					switch(searchchoice){
						case 1:{
							searchmateriid(array,size);
							break;
						}
						case 2:{
							searchnamemateri(array,size);
							break;
						}
						case 3:{
							return minimenu(array,size);
							break;
						}
					}
			}while(searchchoice <1 || searchchoice >3);
				break;
			}
			case 5:{
				listmateri(array,size);
				break;
			}
			case 6:{
				do{
				printf("\nMenu sap xep vat tu");
				printf("\n1.sap xep thu tu giam dan");
				printf("\n2.sap xep thu tu tang dan");
				printf("\n3.Quay lai mini menu");
				printf("\nNhap lua chon:");
				if (scanf("%d", &sortchoice)!=1) {
    		printf("Vui long nhap lai.\n");
    			while (getchar() != '\n');
    				continue;
    			if (sortchoice < 1 || sortchoice >3){
    				printf("vui long nhap tu 1-3");
    				while (getchar() != '\n');
    				continue;
}
}
				switch (sortchoice){
					case 1:{
						sortmateridecrease(array,size);
						break;
					}
					case 2:{
						sortmateriincrease(array,size);
						break;
					}
					case 3:{
						return minimenu(array,size);
						break;
					}

}
}while (sortchoice <1 || sortchoice >3);
				break;
			}
			case 7:{
				return;
				break;
			}
			default:{
				printf("Vui long nhap tu 1-7");
				break;
			}
		}
	}while(1);
}
void managemoneymenu(Material array[],int *size,Transaction Transarray[],int *transsize){
	int managemoneychoice;
	int tradechoice;
	do {
		printf("\n1.Giao dich xuat/nhap vat tu");
		printf("\n2.Lich su xuat/nhap vat tu");
		printf("\n3.Quay lai menu chinh");
		printf("\nNhap lua chon:");
		if (scanf("%d",&managemoneychoice)!=1) {
    printf("\nVui long nhap lai\n");
    while (getchar() != '\n');
    continue;
    if (managemoneychoice < 1 || managemoneychoice >3){
    	printf("\nvui long nhap tu 1-3");
    	while (getchar() != '\n');
    	continue;
}
}
	switch (managemoneychoice) {
		case 1:{
			do{
				printf("\n1.Giao dich nhap");
				printf("\n2.Giao dich xuat");
				printf("\nquay lai menu Quan ly giao dich");
				printf("\nNhap lua chon:");
				if (scanf("%d", &tradechoice)!=1) {
    printf("Vui long nhap lai.\n");
    while (getchar() != '\n');
    continue;
    if (tradechoice < 1 || tradechoice >3){
    	printf("vui long nhap tu 1-3");
    	while (getchar() != '\n');
    	continue;
}
}	
switch (tradechoice) {
	case 1:{
		addtransin(array,size,Transarray,transsize);
		break;
	}
	case 2:{
		addtransout(array,size,Transarray,transsize);
		break;
	}
	case 3:{
		return managemoneymenu(array,size,Transarray,transsize);
		break;
	}
}
}while(1);
}
		case 2:{
			historytrade(array,size,Transarray,transsize);
			break;
		}
		case 3:{
			return;
			break;
		}
}
}while(managemoneychoice<1 || managemoneychoice>3);
}
int main () {
	int choice = 0;
	int i =0;
	int transsize = 0;
	Transaction Transarray[100];
	int size=20;
	Material array[20]={
	{"01","Gao","kg",200,1},
    {"02","Duong","kg",304,1},
    {"03","Muoi","kg",534,0},
    {"04","Banh mi","hop",154,1},
    {"05","Sua","hop",430,1},
    {"06","Ca phe","kg",225,0},
    {"07","Tra","kg",335,1},
    {"08","Bim bim","hop",140,1},
    {"09","Nuoc ngot","hop",160,1},
    {"10","Dau an","kg",1458,0},
    {"11","Thit","kg",252,1},
    {"12","Ca","kg",126,1},
    {"13","Rau","kg",304,1},
    {"14","Qua","kg",28,0},
    {"15","Kem","hop",14,1},
    {"16","Banh","hop",16,1},
    {"17","Pho mai","kg",19,1},
    {"18","Bot","kg",33,0},
    {"19","Nuoc mam","hop",21,1},
    {"20","Mi goi","hop",50,1}
};
do{
		printf("\n--------Menu chinh---------\n");
		printf("\n1.Quan ly vat tu");
		printf("\n2.Quan ly xuat/nhap");
		printf("\n3.Thoat chuong trinh");
		printf("\nNhap lua chon:");
	if (scanf("%d", &choice)!=1) {
    printf("Vui long nhap lai.");
    while (getchar() != '\n');
    continue;
    if (choice < 1 || choice >3){
    	printf("vui long nhap tu 1-3");
    	while (getchar() != '\n');
    	continue;
}
}	
		switch(choice){
			case 1:{
				minimenu(array,&size);
				break;
			}
			case 2:{
				managemoneymenu(array,&size,Transarray,&transsize);
				break;
			}
			case 3:{
				printf("Tam biet!");
				return 0;
				break;
			}
			default:{
				printf("vui long nhap tu 1-3");
				break;
			}
		}
	}while (choice < 1|| choice >3);
}
