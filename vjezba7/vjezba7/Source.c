#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

typedef struct directory* dirPosition;
typedef struct stack* stackPosition;

struct directory {
    char name[MAX];
    dirPosition subdir;
    dirPosition next;
};

struct stack {
    dirPosition dirLevel;
    stackPosition next;
};

dirPosition createDir(char* name) {
    dirPosition q = malloc(sizeof(struct directory));

    if (q == NULL) return NULL;

    strcpy(q->name, name);
    q->subdir = NULL;
    q->next = NULL;

    return q;
}

void md(dirPosition current, char* name) {
    dirPosition q = createDir(name);

    if (q == NULL) return;

    if (current->subdir == NULL) {
        current->subdir = q;
    }
    else {
        dirPosition p = current->subdir;

        while (p->next != NULL)
            p = p->next;

        p->next = q;
    }
}

void push(stackPosition* top, dirPosition current) {
    stackPosition q = malloc(sizeof(struct stack));

    if (q == NULL) return;

    q->dirLevel = current;
    q->next = *top;
    *top = q;
}

dirPosition pop(stackPosition* top) {
    if (*top == NULL)
        return NULL;

    stackPosition q = *top;
    dirPosition current = q->dirLevel;

    *top = q->next;
    free(q);

    return current;
}

void printDir(dirPosition current) {
    dirPosition p = current->subdir;

    if (p == NULL) {
        printf("Direktorij je prazan.\n");
        return;
    }

    while (p != NULL) {
        printf("%s\n", p->name);
        p = p->next;
    }
}

dirPosition findDir(dirPosition current, char* name) {
    dirPosition p = current->subdir;

    while (p != NULL) {
        if (strcmp(p->name, name) == 0)
            return p;

        p = p->next;
    }

    return NULL;
}

void freeDir(dirPosition current) {
    if (current == NULL)
        return;

    dirPosition p = current->subdir;

    while (p != NULL) {
        dirPosition temp = p->next;

        freeDir(p);
        p = temp;
    }

    free(current);
}


int main() {
    dirPosition root = createDir("C:");
    dirPosition current = root;

    stackPosition top = NULL;

    int izbor;
    char name[MAX];

    while (1) {
        printf("\nTrenutni direktorij: %s\n", current->name);
        printf("\n1 - md\n");
        printf("2 - cd dir\n");
        printf("3 - cd ..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            printf("Neispravan unos!\n");

            while (getchar() != '\n');

            continue;
        }

        switch (izbor) {
        case 1:
            printf("Naziv direktorija: ");
            scanf("%49s", name);

            if (findDir(current, name) != NULL)
                printf("Direktorij vec postoji!\n");
            else
                md(current, name);

            break;

        case 2:
            printf("Naziv direktorija: ");
            scanf("%49s", name);

            {
                dirPosition q = findDir(current, name);

                if (q == NULL)
                    printf("Direktorij ne postoji!\n");
                else {
                    push(&top, current);
                    current = q;
                }
            }

            break;

        case 3:
            if (top != NULL)
                current = pop(&top);
            else
                printf("Vec ste u glavnom direktoriju!\n");

            break;

        case 4:
            printDir(current);
            break;

        case 5:
            while (top != NULL)
                pop(&top);

            freeDir(root);

            return 0;

        default:
            printf("Neispravan odabir!\n");
        }
    }
}
