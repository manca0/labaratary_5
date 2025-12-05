#include "lab5.h"
#include <stdio.h>
#include <string.h>

int main() {
    Vector main_arr;
    vector_init(&main_arr);
    
    char filename[NAME_LEN] = {0};
    char temp_name[NAME_LEN];
    char temp_theme[THEME_LEN];
    char search_term[NAME_LEN];
    int temp_sales, min_sales, max_sales;
    int temp_index;
    int press_button = 0;

    printf("=== MAGAZINES DATABASE MANAGEMENT SYSTEM ===\n");
    
    printf("Enter database filename: ");
    scanf("%s", filename);
    
    printf("Loading database from '%s'...\n", filename);
    if (dread(&main_arr, filename)) {
        printf("Database loaded successfully! Found %d magazines.\n", main_arr.size);
    } else {
        printf("Starting with empty database. New file will be created.\n");
    }

    while (press_button != 8) {
        printf("\n=== MAIN MENU ===\n");
        printf("1. Display all magazines\n");
        printf("2. Add new magazine\n");
        printf("3. Search by name\n");
        printf("4. Search by theme\n");
        printf("5. Edit magazine\n");
        printf("6. Delete magazine\n");
        printf("7. Save database\n");
        printf("8. Exit\n");
        
        printf("\nEnter your choice (1-8): ");
        scanf("%d", &press_button);
        
        switch(press_button) {
            case 1:
                print_magazines(&main_arr);
                break;

            case 2:
                printf("\n--- ADD NEW MAGAZINE ---\n");
                printf("Enter magazine name (max %d chars): ", NAME_LEN - 1);
                scanf("%s", temp_name);
                printf("Enter magazine theme (max %d chars): ", THEME_LEN - 1);
                scanf("%s", temp_theme);
                printf("Enter magazine sales (integer): ");
                scanf("%d", &temp_sales);
                
                add_to_db(&main_arr, filename, temp_name, temp_theme, temp_sales);
                printf("Magazine added successfully!\n");
                break;

            case 3:
                printf("\n--- SEARCH BY NAME ---\n");
                printf("Enter name to search: ");
                scanf("%s", search_term);
                search_by_name(&main_arr, search_term);
                break;

            case 4:
                printf("\n--- SEARCH BY THEME ---\n");
                printf("Enter theme to search: ");
                scanf("%s", search_term);
                search_by_theme(&main_arr, search_term);
                break;

            case 5:
                if (main_arr.size == 0) {
                    printf("Database is empty!\n");
                    break;
                }
                
                printf("\n--- EDIT MAGAZINE ---\n");
                printf("Current database size: %d magazines\n", main_arr.size);
                printf("Enter magazine index (0-%d): ", main_arr.size - 1);
                scanf("%d", &temp_index);
                
                if (temp_index < 0 || temp_index >= main_arr.size) {
                    printf("Invalid index!\n");
                    break;
                }
                
                int edit_choice;
                printf("\nWhat do you want to edit?\n");
                printf("1. Name\n");
                printf("2. Theme\n");
                printf("3. Sales\n");
                printf("Enter choice: ");
                scanf("%d", &edit_choice);
                
                switch(edit_choice) {
                    case 1:
                        printf("Enter new name: ");
                        scanf("%s", temp_name);
                        change_name(&main_arr, filename, temp_index, temp_name);
                        printf("Name updated!\n");
                        break;
                    case 2:
                        printf("Enter new theme: ");
                        scanf("%s", temp_theme);
                        change_theme(&main_arr, filename, temp_index, temp_theme);
                        printf("Theme updated!\n");
                        break;
                    case 3:
                        printf("Enter new sales: ");
                        scanf("%d", &temp_sales);
                        change_sales(&main_arr, filename, temp_index, temp_sales);
                        printf("Sales updated!\n");
                        break;
                    default:
                        printf("Invalid choice!\n");
                }
                break;

            case 6:
                if (main_arr.size == 0) {
                    printf("Database is empty!\n");
                    break;
                }
                
                printf("\n--- DELETE MAGAZINE ---\n");
                printf("Current database size: %d magazines\n", main_arr.size);
                printf("Enter magazine index to delete (0-%d): ", main_arr.size - 1);
                scanf("%d", &temp_index);
                
                if (temp_index < 0 || temp_index >= main_arr.size) {
                    printf("Invalid index!\n");
                    break;
                }
                
                printf("Deleting magazine:\n");
                printf("\tName:   %s\n", main_arr.magazines[temp_index].name);
                printf("\tTheme:  %s\n", main_arr.magazines[temp_index].theme);
                printf("\tSales:  %d\n", main_arr.magazines[temp_index].sales);
                
                printf("Are you sure? (1=Yes, 0=No): ");
                int confirm;
                scanf("%d", &confirm);
                
                if (confirm == 1) {
                    delete_element(&main_arr, filename, temp_index);
                } else {
                    printf("Deletion cancelled.\n");
                }
                break;

            case 7:
                if (dwrite(&main_arr, filename)) {
                    printf("Database saved to '%s'! (%d magazines)\n", filename, main_arr.size);
                } else {
                    printf("Error saving database!\n");
                }
                break;

            case 8:
                printf("\nSaving database before exit...\n");
                dwrite(&main_arr, filename);
                printf("Database saved to '%s'. Goodbye!\n", filename);
                break;

            default:
                printf("Invalid choice! Please enter a number from 1 to 8.\n");
                break;
        }
    }

    free_vector(&main_arr);
    return 0;
}
