/*
 * Practical work "Linked list": information about the Harry Potter book series.
 *
 * Every book is a node of a singly linked list. A node keeps the title, price,
 * number of pages, language, weight and year of publication. The program builds
 * the list, prints it from head to tail and frees the memory.
 * Pages and years are for the first UK editions (Bloomsbury); price and weight
 * are sample values for a paperback edition.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book
{
    char   title[64];
    double price;       /* USD */
    int    pages;
    char   language[16];
    int    weight;      /* grams */
    int    year;
    struct Book *next;
} Book;

static Book *new_book(const char *title, double price, int pages,
                      const char *language, int weight, int year)
{
    Book *b = (Book *)malloc(sizeof(Book));
    if (b == NULL)
    {
        printf("Out of memory\n");
        exit(1);
    }
    strncpy(b->title, title, sizeof(b->title) - 1);
    b->title[sizeof(b->title) - 1] = '\0';
    strncpy(b->language, language, sizeof(b->language) - 1);
    b->language[sizeof(b->language) - 1] = '\0';
    b->price  = price;
    b->pages  = pages;
    b->weight = weight;
    b->year   = year;
    b->next   = NULL;
    return b;
}

/* Add a node to the end of the list */
static void append(Book **head, Book *b)
{
    if (*head == NULL)
    {
        *head = b;
        return;
    }
    Book *cur = *head;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = b;
}

static void print_list(const Book *head)
{
    int n = 1;
    printf("%-3s %-42s %8s %6s %-9s %7s %5s\n",
           "#", "Title", "Price,$", "Pages", "Language", "Weight", "Year");
    printf("-----------------------------------------------------------------------------------\n");
    for (const Book *cur = head; cur != NULL; cur = cur->next)
    {
        printf("%-3d %-42s %8.2f %6d %-9s %5d g %5d\n",
               n++, cur->title, cur->price, cur->pages, cur->language, cur->weight, cur->year);
    }
}

static void free_list(Book *head)
{
    while (head != NULL)
    {
        Book *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Book *head = NULL;

    append(&head, new_book("Harry Potter and the Philosopher's Stone",  10.99, 223, "English", 240, 1997));
    append(&head, new_book("Harry Potter and the Chamber of Secrets",   10.99, 251, "English", 270, 1998));
    append(&head, new_book("Harry Potter and the Prisoner of Azkaban",  11.99, 317, "English", 330, 1999));
    append(&head, new_book("Harry Potter and the Goblet of Fire",       12.99, 636, "English", 590, 2000));
    append(&head, new_book("Harry Potter and the Order of the Phoenix", 12.99, 766, "English", 690, 2003));
    append(&head, new_book("Harry Potter and the Half-Blood Prince",    12.99, 607, "English", 560, 2005));
    append(&head, new_book("Harry Potter and the Deathly Hallows",      13.99, 607, "English", 570, 2007));

    printf("Harry Potter series (singly linked list)\n\n");
    print_list(head);
    free_list(head);

    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
