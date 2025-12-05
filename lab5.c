#include "lab5.h"

int magazine_init(Magazine *obj, char *name, char *theme, int sales) {
    if (!obj || !name || !theme) return 0;

    strncpy(obj->name, name, NAME_LEN - 1);
    obj->name[NAME_LEN - 1] = '\0';

    strncpy(obj->theme, theme, THEME_LEN - 1);
    obj->theme[THEME_LEN - 1] = '\0';

    obj->sales = sales;
    
    return 1;
}

int dwrite(Vector *vec, char *filename) {
    if (!vec || !filename) return 0;

    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for writing!\n");
        return 0;
    }

    fwrite(&vec->size, sizeof(int), 1, file);
    
    fwrite(vec->magazines, sizeof(Magazine), vec->size, file);

    fclose(file);
    return 1;
}

int dread(Vector *vec, char *filename) {
    if (!vec) return 0;
    
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return 0;
    }

    int num_magazines;
    if (fread(&num_magazines, sizeof(int), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    for (int i = 0; i < num_magazines; i++) {
        Magazine mag;
        if (fread(&mag, sizeof(Magazine), 1, file) == 1) {
            vector_pushback(vec, mag);
        }
    }

    fclose(file);
    return 1;
}

void vector_realloc(Vector *vec) {
    if (!vec) return;
    
    int new_capacity = vec->capacity * 2;

    Magazine *new_magazines = (Magazine*)realloc(vec->magazines, sizeof(Magazine) * new_capacity);
    if (!new_magazines) {
        printf("Allocation memory error!\n");
        return;
    }
    vec->magazines = new_magazines;
    vec->capacity = new_capacity;
}

void vector_init(Vector *vec) {
    if (!vec) return;
    
    vec->size = 0;
    vec->capacity = DEFAULT;
    vec->magazines = (Magazine*)malloc(vec->capacity * sizeof(Magazine));

    if (!vec->magazines) {
        printf("Error with allocation memory!\n");
        return;
    }
}

void vector_pushback(Vector *vec, Magazine magazine) {
    if (!vec) return;
    
    if (vec->size >= vec->capacity) {
        vector_realloc(vec);
    }

    vec->magazines[vec->size] = magazine;
    vec->size++;
}

void vector_delete(Vector *vec, int index) {
    if (!vec || index < 0 || index >= vec->size) return;
    
    for (int i = index; i < vec->size - 1; i++) {
        vec->magazines[i] = vec->magazines[i + 1];
    }
    vec->size--;
}

void free_vector(Vector *vec) {
    if (!vec) return;
    
    free(vec->magazines);
    vec->magazines = NULL;
    vec->size = 0;
    vec->capacity = 0;
}

void print_magazines(Vector *vec) {
    if (!vec || vec->size == 0) {
        printf("Database is empty!\n");
        return;
    }

    printf("\n=== MAGAZINES DATABASE ===\n");
    printf("Total magazines: %d\n\n", vec->size);
    for (int i = 0; i < vec->size; i++) {
        printf("Magazine %d:\n", i);
        printf("\tName:   %s\n", vec->magazines[i].name);
        printf("\tTheme:  %s\n", vec->magazines[i].theme);
        printf("\tSales:  %d\n", vec->magazines[i].sales);
        printf("----------------------------\n");
    }
}

void add_to_db(Vector *vec, char *filename, char *name, char *theme, int sales) {
    Magazine temp;
    if (magazine_init(&temp, name, theme, sales)) {
        vector_pushback(vec, temp);
        dwrite(vec, filename);
    } else {
        printf("Failed to initialize magazine!\n");
    }
}

void change_name(Vector *vec, char *filename, int index, char *new_name) {
    if (!vec || index < 0 || index >= vec->size) {
        printf("Invalid index!\n");
        return;
    }
    
    strncpy(vec->magazines[index].name, new_name, NAME_LEN - 1);
    vec->magazines[index].name[NAME_LEN - 1] = '\0';
    dwrite(vec, filename);
}

void change_theme(Vector *vec, char *filename, int index, char *new_theme) {
    if (!vec || index < 0 || index >= vec->size) {
        printf("Invalid index!\n");
        return;
    }
    
    strncpy(vec->magazines[index].theme, new_theme, THEME_LEN - 1);
    vec->magazines[index].theme[THEME_LEN - 1] = '\0';
    dwrite(vec, filename);
}

void change_sales(Vector *vec, char *filename, int index, int new_sales) {
    if (!vec || index < 0 || index >= vec->size) {
        printf("Invalid index!\n");
        return;
    }
    
    vec->magazines[index].sales = new_sales;
    dwrite(vec, filename);
}

void delete_element(Vector *vec, char *filename, int index) {
    if (!vec || index < 0 || index >= vec->size) {
        printf("Invalid index!\n");
        return;
    }
    
    vector_delete(vec, index);
    dwrite(vec, filename);
    printf("Element at index %d deleted successfully!\n", index);
}

void search_by_name(Vector *vec, char *name) {
    if (!vec || vec->size == 0) {
        printf("Database is empty!\n");
        return;
    }
    
    printf("\n=== SEARCH RESULTS BY NAME: '%s' ===\n", name);
    int found = 0;
    for (int i = 0; i < vec->size; i++) {
        if (strcmp(vec->magazines[i].name, name) == 0) {
            printf("Found at index %d:\n", i);
            printf("\tName:   %s\n", vec->magazines[i].name);
            printf("\tTheme:  %s\n", vec->magazines[i].theme);
            printf("\tSales:  %d\n", vec->magazines[i].sales);
            printf("----------------------------\n");
            found = 1;
        }
    }
    
    if (!found) {
        printf("No magazines found with name '%s'\n", name);
    }
}

void search_by_theme(Vector *vec, char *theme) {
    if (!vec || vec->size == 0) {
        printf("Database is empty!\n");
        return;
    }
    
    printf("\n=== SEARCH RESULTS BY THEME: '%s' ===\n", theme);
    int found = 0;
    for (int i = 0; i < vec->size; i++) {
        if (strcmp(vec->magazines[i].theme, theme) == 0) {
            printf("Found at index %d:\n", i);
            printf("\tName:   %s\n", vec->magazines[i].name);
            printf("\tTheme:  %s\n", vec->magazines[i].theme);
            printf("\tSales:  %d\n", vec->magazines[i].sales);
            printf("----------------------------\n");
            found = 1;
        }
    }
    
    if (!found) {
        printf("No magazines found with theme '%s'\n", theme);
    }
}
