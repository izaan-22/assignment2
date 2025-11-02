#include <stdio.h>
#include <string.h>
#include <stdbool.h>

void addbook(int isbn[],char titles[][50],float prices[],int quantities[],int *count, int limit);
void processSale(int isbn[],char titles[][50],float prices[],int quantities[],int count);
void lowStockReport(int isbn[],char titles[][50],float prices[],int quantities[],int count);

int main(){
    int limit = 100;
    int isbn[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count = 0;
    int choice;

    do {
        printf("------------------------\n");
        printf("Liberty Books Management \n");
        printf("------------------------\n");
        printf("1. Add new book\n");
        printf("2. Process a sale \n");
        printf("3. Generate low Stock Report \n");
        printf("4. Exit \n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        switch (choice){
            case 1:
                addbook(isbn,titles,prices,quantities,&count,limit);
                break;
            case 2:
                processSale(isbn,titles,prices,quantities,count);
                break;
            case 3:
                lowStockReport(isbn,titles,prices,quantities,count);
                break;
            case 4:
                printf("Exiting...Thank You for visting\n");
                break;
            default:
                printf("Invalid Choice, please try again\n");
        }
    }
    while (choice != 4);
    return 0;
}

void addbook(int isbn[],char titles[][50],float prices[],int quantities[],int *count, int limit){
    if (*count >= limit){
        printf("Inventory full, cannot add more books\n");
        return;
    }
    int isbn2;
    printf("Enter ISBN : ");
    scanf("%d",&isbn2);

    for (int i = 0; i < limit; i++){
        if (isbn[i] == isbn2){
            printf("a book with this ISBN already exists\n");
        }
    }
    isbn[*count] = isbn2;
    printf("Enter Book Title : ");
    getchar();
    fgets(titles[*count],sizeof(titles[*count]),stdin);
    titles[*count][strcspn(titles[*count],"\n")] = '\0';

    printf("Enter Price : ");
    scanf("%f",&prices[*count]);

    printf("Enter Quantity : ");
    scanf("%d",&quantities[*count]);

    (*count)++;
    printf("Book added successfully\n");
}
void processSale(int isbn[],char titles[][50],float prices[],int quantities[],int count){
    if (count == 0){
        printf("No books available in inventory\n");
        return;
    }
    int isbn3, copies;
    printf("Enter ISBN of the book to sell : ");
    scanf("%d",&isbn3);

    for (int i = 0; i < count; i++){
        if (isbn[i] == isbn3){
            printf("Book found : %s\n",titles[i]);
            printf("Copies Available : %d\n", quantities[i]);
            printf("Enter number of copies sold : ");
            scanf("%d",&copies);
            
            if (copies > quantities[i]){
                printf("Insufficent stock to complete the sale!\n");
                return;
            }
            quantities[i] -= copies;
            printf("Sale processed! Remaining quantity : %d\n",quantities[i]);
            return;
        }
    }
    printf("Book not found with that ISBN\n");
}

void lowStockReport(int isbn[],char titles[][50],float prices[],int quantities[],int count){
    if (count == 0){
        printf("No books available in inventory\n");
        return;
    }
    printf("\nBooks with inventory less than 5 : \n");
    bool found = false;

    for (int i = 0; i < count; i++){
        if (quantities[i] < 5){
            printf("ISBN : %d\n",isbn[i]);
            printf("Title : %s\n",titles[i]);
            printf("Price : $ %.2f\n",prices[i]);
            printf("Quantity : %d\n",quantities[i]);
            found = true;
        }
    }
    if (found == false){
        printf("All books are stocked \n");
    }
}