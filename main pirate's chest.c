#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct Chest {
    int id;
    char message[100];
    struct Chest* next;
};

void add_chest(struct Chest **L) {
    struct Chest *P = (struct Chest*)malloc(sizeof(struct Chest));
    if (P == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    
    printf("Enter chest ID: ");
    scanf("%d", &P->id);
    getchar();
    
    printf("Enter message: ");
    fgets(P->message, 100, stdin);
    P->message[strlen(P->message)-1] = '\0';
    
    P->next = *L;
    *L = P;
    printf("Chest added!\n");
}

void removeChest(struct Chest **L, int id) {
    if (*L == NULL) {
        printf("List is empty!\n");
        return;
    }

    struct Chest *current = *L;
    struct Chest *prev = NULL;

    if (current != NULL && current->id == id) {
        *L = current->next;
        free(current);
        printf("Chest %d removed!\n", id);
        return;
    }

    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Chest %d not found!\n", id);
        return;
    }

    prev->next = current->next;
    free(current);
    printf("Chest %d removed!\n", id);
}

void modifyChest(struct Chest **L, int id, char *newMsg) {
    struct Chest *current = *L;
    while (current != NULL) {
        if (current->id == id) {
            strncpy(current->message, newMsg, 99);
            current->message[99] = '\0';
            printf("Chest %d updated!\n", id);
            return;
        }
        current = current->next;
    }
    printf("Chest %d not found!\n", id);
}

void show_chests(struct Chest *L) {
    if (L == NULL) {
        printf("No chests!\n");
        return;
    }
    printf("\nTreasure Chests:\n");
    while (L != NULL) {
        printf("ID: %d | Message: %s\n", L->id, L->message);
        L = L->next;
    }
}

void find_treasure(struct Chest *L) {
    if (L == NULL) {
        printf("No chests to search!\n");
        return;
    }
    
    int total = 0;
    printf("\nTreasure Calculation:\n");
    while (L != NULL) {
        int letters = count_letters(L->message);
        if (is_prime(letters)) {
            int num = extract_number(L->message);
            printf("Chest %d: '%s' ? %d (valid)\n", L->id, L->message, num);
            total += num;
        } else {
            printf("Chest %d: '%s' ? ignored\n", L->id, L->message);
        }
        L = L->next;
    }
    printf("\n? Treasure Combination: %d ?\n", total);
}

void free_chests(struct Chest *L) {
    struct Chest *temp;
    while (L != NULL) {
        temp = L;
        L = L->next;
        free(temp);
    }
}

int is_prime(int n) {
	int i ;
    if (n <= 1) return 0;
    for ( i = 2; i*i <= n; i++ )
    
        if ( n%i  ==  0) return 0;
    return 1;
}

int count_letters(char *msg) {
    int count = 0;
    while (*msg) {
        if ((*msg >= 'A' && *msg <= 'Z') || (*msg >= 'a' && *msg <= 'z'))
            count++;
        msg++;
    }
    return count;
}

int extract_number(char *msg) {
    int num = 0;
    bool found = false;

    while (*msg) {
        if (*msg >= '0' && *msg <= '9') {
            found = true;
            num = num * 10 + (*msg - '0');
            while (*(msg + 1) >= '0' && *(msg + 1) <= '9') {
                msg++;
                num = num * 10 + (*msg - '0');
            }
            break; // Stop after first number
        }
        msg++;
    }

    if (found) {
        return num;
    } else {
        return -1;
    }
}

int main( int argc , char *argv[]) {
    struct Chest *treasure_list = NULL;
    int choice, id;
    char newMsg[100];
    
    printf("????? Pirate Treasure Manager ?????\n");
    
    do {
        printf("\nMenu:\n");
        printf("1. Add Chest\n");
        printf("2. Remove Chest\n");
        printf("3. Modify Chest\n");
        printf("4. View Chests\n");
        printf("5. Find Treasure\n");
        printf("6. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar();
        
        switch(choice) {
            case 1:
                add_chest(&treasure_list);
                break;
            case 2:
                printf("Enter chest ID to remove: ");
                scanf("%d", &id);
                removeChest(&treasure_list, id);
                break;
            case 3:
                printf("Enter chest ID to modify: ");
                scanf("%d", &id);
                getchar();
                printf("Enter new message: ");
                fgets(newMsg, 100, stdin);
                newMsg[strlen(newMsg)-1] = '\0';
                modifyChest(&treasure_list, id, newMsg);
                break;
            case 4:
                show_chests(treasure_list);
                break;
            case 5:
                find_treasure(treasure_list);
                break;
            case 6:
                free_chests(treasure_list);
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 6);
    
    return 0;
} 
