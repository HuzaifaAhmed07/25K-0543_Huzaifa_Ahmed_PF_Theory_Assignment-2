#include <stdio.h>

#define ROWS 3
#define COLS 3

void updateSectorStatus(int grid[ROWS][COLS]);
void querySectorStatus(int grid[ROWS][COLS]);
void runSystemDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0};
    int choice;

    do {
        printf("\n===== IESCO Power Grid Monitoring System =====\n");
        printf("1. Update Sector Status\n");
        printf("2. Query Sector Status\n");
        printf("3. Run System Diagnostic\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSectorStatus(grid);
                break;
            case 2:
                querySectorStatus(grid);
                break;
            case 3:
                runSystemDiagnostic(grid);
                break;
            case 4:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void updateSectorStatus(int grid[ROWS][COLS]) {
    int row, col, flag, action;

    printf("Enter sector coordinates (row and column): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("Select status to update:\n");
    printf("0 - Power Status\n");
    printf("1 - Overload Warning\n");
    printf("2 - Maintenance Required\n");
    scanf("%d", &flag);

    if (flag < 0 || flag > 2) {
        printf("Invalid flag.\n");
        return;
    }

    printf("Enter action (1 = Set / 0 = Clear): ");
    scanf("%d", &action);

    if (action == 1)
        grid[row][col] |= (1 << flag);
    else
        grid[row][col] &= ~(1 << flag);

    printf("Sector [%d][%d] updated successfully.\n", row, col);
}

void querySectorStatus(int grid[ROWS][COLS]) {
    int row, col;
    printf("Enter sector coordinates to query (row and column): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates.\n");
        return;
    }

    int status = grid[row][col];

    printf("\n===== Sector [%d][%d] Status =====\n", row, col);
    printf("Power Status: %s\n", (status & 1) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & 2) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (status & 4) ? "YES" : "NO");
}

void runSystemDiagnostic(int grid[ROWS][COLS]) {
    int overloadCount = 0, maintenanceCount = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] & 2)
                overloadCount++;
            if (grid[i][j] & 4)
                maintenanceCount++;
        }
    }

    printf("\n===== System Diagnostic Report =====\n");
    printf("Total overloaded sectors: %d\n", overloadCount);
    printf("Total sectors requiring maintenance: %d\n", maintenanceCount);
}
