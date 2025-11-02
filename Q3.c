#include <stdio.h>

void update_Sector(int grid[3][3], int row, int col, int bit, int action);
void query_Sector(int grid[3][3], int row, int col);
void system_Diagnostic(int grid[3][3], int rows, int cols);

int main() {
    int grid[3][3] = {0};  
    int choice, row, col, bit, action;
    int check = 1;

    printf("-----------------------------------\n");
    printf(" IESCO Power Grid Monitoring System\n");
    printf("-----------------------------------\n");

    while (check) {
        printf("\nMenu:\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEnter row (0-2): ");
                scanf("%d", &row);
                printf("Enter column (0-2): ");
                scanf("%d", &col);
                printf("\nSelect flag to modify:\n");
                printf("0 - Power\n1 - Overload\n2 - Maintenance\n");
                printf("Enter flag number: ");
                scanf("%d", &bit);
                printf("Enter action (1 = Set & 0 = Clear): ");
                scanf("%d", &action);
                update_Sector(grid, row, col, bit, action);
                break;

            case 2:
                printf("\nEnter row (0-2): ");
                scanf("%d", &row);
                printf("Enter column (0-2): ");
                scanf("%d", &col);
                query_Sector(grid, row, col);
                break;

            case 3:
                system_Diagnostic(grid, 3, 3);
                break;

            case 4:
                printf("Exiting system. Goodbye!\n");
                check = 0;
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

void update_Sector(int grid[3][3], int row, int col, int bit, int action) {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        printf("Invalid coordinates!\n");
        return;
    }

    int mask = 1 << bit;  

    if (action == 1) {
        grid[row][col] |= mask;   
    } else {
        grid[row][col] &= ~mask;  
    }

    printf("Sector [%d][%d] updated successfully.\n", row, col);
}

void query_Sector(int grid[3][3], int row, int col) {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        printf("Invalid coordinates!\n");
        return;
    }

    int value = grid[row][col];

    printf("\n--- Sector [%d][%d] Status ---\n", row, col);
    printf("Power: %s\n", (value & 1) ? "ON" : "OFF");
    printf("Overload: %s\n", (value & 2) ? "OVERLOADED" : "Normal");
    printf("Maintenance: %s\n", (value & 4) ? "Required" : "Not Required");
    printf("-----------------------------\n");
}

void system_Diagnostic(int grid[3][3], int rows, int cols) {
    int overload = 0;
    int maintenance = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] & 2)  
                overload++;
            if (grid[i][j] & 4)  
                maintenance++;
        }
    }

    printf("\n--- SYSTEM DIAGNOSTIC REPORT ---\n");
    printf("Overloaded sectors: %d\n", overload);
    printf("Sectors needing maintenance: %d\n", maintenance);
    printf("-----------------------------------\n");
}
