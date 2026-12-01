#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Item {
    int id;
    char name[30];
    float price;
    int qty; // Stock quantity
    struct Item *next; // Linked List
};

struct BST {
    int id;
    struct Item *item;
    struct BST *left, *right; // BST
};

struct Item *head = NULL;
struct BST *root = NULL;

struct BST* insertBST(struct BST *r, struct Item *it) {
    if (!r) {
        struct BST *n = (struct BST*)malloc(sizeof(struct BST));
        n->id = it->id;
        n->item = it;
        n->left = n->right = NULL;
        return n;
    }
    if (it->id < r->id)
        r->left = insertBST(r->left, it);
    else if (it->id > r->id)
        r->right = insertBST(r->right, it);
    return r;
}

// 1. BST Search (ID se)
struct Item* searchID(struct BST *r, int id) {
    if (!r) return NULL;
    if (r->id == id) return r->item;
    return (id < r->id) ? searchID(r->left, id) : searchID(r->right, id);
}

// Product Add (Linked List + BST)
void addItem(int id, char name[], float price, int qty) {
    struct Item *existing = searchID(root, id);
    if (existing != NULL) {
        existing->qty += qty; // Agar ID pehle se hai toh stock badha dega
        printf("ID %d pehle se hai — Stock badhakar %d ho gaya!\n", id, existing->qty);
        return;
    }
    struct Item *n = (struct Item*)malloc(sizeof(struct Item));
    n->id = id;
    strcpy(n->name, name);
    n->price = price;
    n->qty = qty;
    n->next = head;
    head = n;
    root = insertBST(root, n);
    printf("Added: %s (Stock: %d)\n", name, qty);
}

// 2. Linear Search (Naam se - Case Insensitive + Stock status)
void searchName(char key[]) {
    int found = 0;
    char lowerKey[30], lowerName[30];
    int keyLen = (int)strlen(key);

    for (int i = 0; i < keyLen; i++)
        lowerKey[i] = (char)tolower((unsigned char)key[i]);
    lowerKey[keyLen] = '\0';

    for (struct Item *t = head; t != NULL; t = t->next) {
        int nameLen = (int)strlen(t->name);
        for (int i = 0; i < nameLen; i++)
            lowerName[i] = (char)tolower((unsigned char)t->name[i]);
        lowerName[nameLen] = '\0';

        if (strstr(lowerName, lowerKey) != NULL) {
            printf("ID=%d | %s | Rs.%.2f | Stock: %d (%s)\n",
                   t->id, t->name, t->price, t->qty,
                   t->qty > 0 ? "In Stock" : "Out of Stock");
            found = 1;
        }
    }
    if (!found) printf("Not found\n");
}

// 3. Sorting (Price ke hisaab se)
void sortPrice() {
    for (struct Item *i = head; i != NULL; i = i->next) {
        for (struct Item *j = i->next; j != NULL; j = j->next) {
            if (i->price > j->price) {
                int tid = i->id; i->id = j->id; j->id = tid;
                float tp = i->price; i->price = j->price; j->price = tp;
                int tq = i->qty; i->qty = j->qty; j->qty = tq;
                char tn[30]; strcpy(tn, i->name); strcpy(i->name, j->name); strcpy(j->name, tn);
            }
        }
    }
    printf("\n--- Sorted by Price ---\n");
    for (struct Item *t = head; t != NULL; t = t->next) {
        printf("ID=%d | %s | Rs.%.2f | Stock: %d (%s)\n",
               t->id, t->name, t->price, t->qty,
               t->qty > 0 ? "In Stock" : "Out of Stock");
    }
}

// BST In-order (ID ke hisaab se print)
void showByID(struct BST *r) {
    if (!r) return;
    showByID(r->left);
    printf("ID=%d | %s | Rs.%.2f | Stock: %d (%s)\n",
           r->item->id, r->item->name, r->item->price, r->item->qty,
           r->item->qty > 0 ? "In Stock" : "Out of Stock");
    showByID(r->right);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int ch, id, qty;
    float price;
    char name[30];

    // Default items (kuch in-stock aur ek out-of-stock)
    addItem(104, "Mouse", 500, 12);
    addItem(101, "Keyboard", 1200, 0);
    addItem(103, "Cable", 200, 25);

    while (1) {
        printf("\n1.Add  2.Search ID  3.Search Name  4.Show by ID  5.Sort Price  6.Update Stock  7.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) {
            printf("Valid number (1-7) daalein!\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (ch == 1) {
            // Naya saman add karne ka tareeka: ID Name Price Stock
            printf("ID Name Price Stock (e.g. 105 Monitor 7000 5): ");
            if (scanf("%d %29s %f %d", &id, name, &price, &qty) == 4) {
                clearInputBuffer();
                addItem(id, name, price, qty);
            } else {
                printf("Galat format! Example: 105 Monitor 7000 5\n");
                clearInputBuffer();
            }
        } else if (ch == 2) {
            printf("ID: ");
            if (scanf("%d", &id) == 1) {
                clearInputBuffer();
                struct Item *res = searchID(root, id);
                if (res != NULL)
                    printf("Found: %s | Rs.%.2f | Stock: %d (%s)\n",
                           res->name, res->price, res->qty,
                           res->qty > 0 ? "In Stock" : "Out of Stock");
                else
                    printf("Not found\n");
            } else {
                printf("Invalid ID!\n");
                clearInputBuffer();
            }
        } else if (ch == 3) {
            printf("Name: ");
            if (scanf("%29s", name) == 1) {
                clearInputBuffer();
                searchName(name);
            }
        } else if (ch == 4) {
            printf("\n--- All Items (Sorted by ID) ---\n");
            showByID(root);
        } else if (ch == 5) {
            sortPrice();
        } else if (ch == 6) {
            // Kisi product ka naya stock set karna (e.g. 0 = Out of Stock)
            printf("Product ID aur Naya Stock daalein (e.g. 101 10): ");
            if (scanf("%d %d", &id, &qty) == 2) {
                clearInputBuffer();
                struct Item *res = searchID(root, id);
                if (res != NULL) {
                    res->qty = qty;
                    printf("Updated %s -> Stock: %d (%s)\n",
                           res->name, res->qty, res->qty > 0 ? "In Stock" : "Out of Stock");
                } else {
                    printf("Product ID %d nahi mila!\n", id);
                }
            } else {
                printf("Galat input! Example: 101 10\n");
                clearInputBuffer();
            }
        } else if (ch == 7) {
            printf("Exiting...\n");
            break;
        } else {
            printf("1 se 7 ke beech number chunein.\n");
        }
    }
    return 0;
}