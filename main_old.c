#include <stdio.h>
#include <string.h>
#include "product.h"

int main(void) {
    struct Product *head = NULL;
    const char *names[3] = {"Product1", "Product2", "Product3"};
    int quantity[3] = {1, 2, 3};
    double price[3] = {1.5, 2.5, 3.5};

    for (int i = 0; i < 3; i++) {
        struct Product *p = create_product(i+1, names[i], quantity[i], price[i]);
        if (p == NULL) {
            printf("Malloc failed\n");
            free_products(head);
            return 1;
        }
        append_product(&head, p);
    }

    struct Product *found = find_product(head, 3);
    if (found != NULL) {
        printf("%s\n", found->name);
    } else {
        printf("Product not found\n");
    }

    print_products(head);

    found = find_product(head, 99);
    if (found != NULL) {
        printf("%s\n", found->name);
    } else {
        printf("Product not found\n");
    }

    if (save_products(head, "products.txt") == 0) {
        printf("Saved\n");
    } else {
        printf("Save failed\n");
    }

    struct Product *loaded = load_products("products.txt");
    if (loaded == NULL) {
        printf("Load failed or file empty\n");
    }

    print_products(head);

    if (delete_product(&head, 2) == 0) {
        printf("Product 2 Deleted\n");
    } else {
        printf("Delete failed\n");
    }

    if (delete_product(&head, 1) == 0) {
        printf("Product 1 Deleted\n");
    } else {
        printf("Delete failed\n");
    }

    if (delete_product(&head, 7) == 0) {
        printf("Product 7 Deleted\n");
    } else {
        printf("Delete failed\n");
    }

    print_products(head);

    free_products(head);
    return 0;
}