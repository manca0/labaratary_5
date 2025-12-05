#ifndef LAB5_H
#define LAB5_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT 3
#define NAME_LEN 16
#define THEME_LEN 16

typedef struct Magazine {
    char name[NAME_LEN];
    char theme[THEME_LEN];
    int sales;
} Magazine;

typedef struct Vector {
    int size;
    int capacity;
    Magazine *magazines;  
} Vector;

void vector_init(Vector *vec);
void vector_realloc(Vector *vec);
void vector_pushback(Vector *vec, Magazine magazine);
void vector_delete(Vector *vec, int index);
void free_vector(Vector *vec);

int magazine_init(Magazine *obj, char *name, char *theme, int sales);
int dwrite(Vector *vec, char *filename);  
int dread(Vector *vec, char *filename);   

void print_magazines(Vector *vec);
void add_to_db(Vector *vec, char *filename, char *name, char *theme, int sales);
void change_name(Vector *vec, char *filename, int index, char *new_name);
void change_theme(Vector *vec, char *filename, int index, char *new_theme);
void change_sales(Vector *vec,  char *filename, int index, int sales);
void delete_element(Vector *vec, char *filename, int index);

void search_by_name(Vector *vec, char *name);
void search_by_theme(Vector *vec, char *theme);
void search_by_sales_range(Vector *vec, int min_sales, int max_sales);

#endif
