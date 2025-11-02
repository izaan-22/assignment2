#include <stdio.h>
#include <string.h>
#include <ctype.h>

void customer_Info(char name[], char cnic[], int nameSize, int cnicSize);
void display_Inventory(char code[][10], int quantity[], float price[], int size);
void addToCart(char code[][10], int quantity[], float price[], int size, float *total);
void Invoice(char name[], char cnic[], float total);

int main(){
    char code[10][10] = {"001","002","003","004","005","006","007","008","009","010"};
    int quantity[10] = {50,10,20,8,22,18,32,42,45,11};
    float price[10] = {100,200,300,150,120,410,170,250,220,280};
    char name[50];
    char cnic[50];
    int choice;
    float total = 0;
    char discount[20];
    int check = 1;

    printf("-----------------------------\n");
    printf("SUPERMARKET INVENTORY SYSTEM\n");
    printf("-----------------------------\n");

    while (check){
        printf("\nMenu:\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Create Invoice\n");
        printf("6. Exit\n");
        printf("Enter your Choice : ");
        scanf("%d",&choice);
        getchar();

        switch (choice){
            case 1:
                customer_Info(name,cnic,sizeof(name),sizeof(cnic));
                break;
            case 2:
                display_Inventory(code,quantity,price,10);
                break;
            case 3:
                addToCart(code,quantity,price,10,&total);
                break;
            case 4:
                printf("Do You have a voucher for Eid2025? (Enter Yes or No): ");
                fgets(discount,sizeof(discount),stdin);
                discount[strcspn(discount,"\n")] = '\0';

                if (strcasecmp(discount,"yes") == 0){
                    printf("Promocode Applied! 25%% discount given.\n");
                    printf("Final bill : $ %.2f\n",total - (total *0.25));
                }
                else {
                    printf("No valid discount voucher available.\n");
                    printf("Final bill : $%.2f\n",total);
                }
                break;
            case 5:
                Invoice(name,cnic,total);
                break;
            case 6:
                printf("Exiting system...Thank You.\n");
                check = 0;
                break;
            default:
                printf("Invalid Input, please try again!\n");
        }
    }
    return 0;
}

void customer_Info(char name[], char cnic[], int nameSize, int cnicSize){
    printf("\nEnter Customer Name : ");
    fgets(name, nameSize, stdin);
    name[strcspn(name,"\n")] = '\0';

    printf("Enter CNIC Number : ");
    fgets(cnic, cnicSize, stdin);
    cnic[strcspn(cnic,"\n")] = '\0';
}

void display_Inventory(char code[][10], int quantity[], float price[], int size){
    printf("\nProduct Code\tQuantity\tPrice\n");
    for (int i = 0; i < size; i++){
        printf("%s\t\t%d\t\t%.2f\n",code[i],quantity[i],price[i]);
    }
}

void addToCart(char code[][10], int quantity[], float price[], int size, float *total){
    char inputCode[10];
    int quant, found = 0;

    printf("\nEnter product code to buy : ");
    scanf("%s",inputCode);
    printf("Enter the quantity : ");
    scanf("%d",&quant);

    for (int i = 0; i < size; i++){
        if (strcmp(code[i],inputCode) == 0){
            found = 1;
            if (quant <= quantity[i]){
                quantity[i] -= quant;
                *total += quant * price[i];
                printf("Item added successfully. \n");
            }
            else {
                printf("Item not in stock. \n");
            }
            break;
        }
    }
    if (!found){
        printf("Item not found. \n");
    }
}

void Invoice(char name[], char cnic[], float total){
    printf("\n------ INVOICE ------\n");
    printf("Customer Name : %s\n",name);
    printf("Customer CNIC : %s\n",cnic);
    printf("Total Bill : $ %.2f\n",total);
    printf("---------------------\n");
}
