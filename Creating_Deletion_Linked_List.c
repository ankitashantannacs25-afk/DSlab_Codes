
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void create(struct Node **head, int value) {
    struct Node *newNode, *temp;

    newNode = (struct Node *)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    temp = *head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

void deleteBeginning(struct Node **head) {
    struct Node *temp;

    if (*head == NULL) {
        printf("List is empty!\n");
        return;
    }

    temp = *head;
    *head = (*head)->next;
    printf("Deleted Element:%d",temp->data);
    free(temp);
}

void deleteEnd(struct Node **head) {
    struct Node *temp, *prev;

    if (*head == NULL) {
        printf("List is empty!\n");
        return;
    }

    if ((*head)->next == NULL) {
        temp = *head;
        *head = NULL;
        printf("Deleted Element:%d",temp->data);
        free(temp);
        return;
    }

    temp = *head;

    while (temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = NULL;
    printf("Deleted Element:%d",temp->data);
    free(temp);
}

void deleteMiddle(struct Node **head, int position) {
    struct Node *temp, *ptr;
    int i;

    if (*head == NULL) {
        printf("List is empty!\n");
        return;
    }

    if (position < 1) {
        printf("Invalid position!\n");
        return;
    }

    if (position == 1) {
        deleteBeginning(head);
        return;
    }

    temp = *head;

    for (i = 1; i < position - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL || temp->next == NULL) {
        printf("Invalid position!\n");
        return;
    }

    ptr = temp->next;
    temp->next = ptr->next;
    printf("Deleted Element:%d",temp->data);
    free(ptr);
}

void display(struct Node *head) {
    struct Node *temp;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    temp = head;

    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main() {
    struct Node *head = NULL;
    int choice, value, position;

    while (1) {
        printf("\n1. Create");
        printf("\n2. Delete at Beginning");
        printf("\n3. Delete at End");
        printf("\n4. Delete at Middle");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                create(&head, value);
                break;

            case 2:
                deleteBeginning(&head);
                break;

            case 3:
                deleteEnd(&head);
                break;

            case 4:
                printf("Enter position: ");
                scanf("%d", &position);
                deleteMiddle(&head, position);
                break;

            case 5:
                display(head);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}


