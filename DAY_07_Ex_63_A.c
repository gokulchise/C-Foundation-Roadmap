
#include <stdio.h>
#include <stdint.h>

/* Linked list node structure */
typedef struct Node
{
    uint16_t data;
    struct Node *next;
} Node_t;

/* Display all nodes */
void DisplayList(const Node_t *head)
{
    const Node_t *current = head;

    while (current != NULL)
    {
        printf("%u -> ", (unsigned int)current->data);

        current = current->next;
    }

    printf("NULL\n");
}

/* Count the number of nodes */
uint16_t CountNodes(const Node_t *head)
{
    const Node_t *current = head;
    uint16_t count = 0U;

    while (current != NULL)
    {
        count++;

        current = current->next;
    }

    return count;
}

/* Calculate the sum of all node values */
uint32_t SumNodes(const Node_t *head)
{
    const Node_t *current = head;
    uint32_t sum = 0U;

    while (current != NULL)
    {
        sum += current->data;

        current = current->next;
    }

    return sum;
}

/* Search for a particular value */
uint8_t SearchNode(const Node_t *head,
                   uint16_t value)
{
    const Node_t *current = head;

    while (current != NULL)
    {
        if (current->data == value)
        {
            return 1U;
        }

        current = current->next;
    }

    return 0U;
}

/* Main function */
int main(void)
{
    /* Create individual nodes */
    Node_t node1 = {10U, NULL};
    Node_t node2 = {20U, NULL};
    Node_t node3 = {30U, NULL};
    Node_t node4 = {40U, NULL};

    /* Connect the nodes */
    node1.next = &node2;
    node2.next = &node3;
    node3.next = &node4;
    node4.next = NULL;

    /* Initialize head pointer */
    Node_t *head = &node1;

    /* Display linked list */
    printf("Singly Linked List:\n");
    DisplayList(head);

    /* Count nodes */
    printf("\nTotal Nodes : %u\n",
           (unsigned int)CountNodes(head));

    /* Calculate sum */
    printf("Sum of Nodes: %lu\n",
           (unsigned long)SumNodes(head));

    /* Search for an existing value */
    uint16_t search_value = 30U;

    printf("\nSearch Value : %u\n",
           (unsigned int)search_value);

    printf("Search Status: %s\n",
           SearchNode(head, search_value)
           ? "FOUND" : "NOT FOUND");

    /* Search for a non-existing value */
    search_value = 50U;

    printf("\nSearch Value : %u\n",
           (unsigned int)search_value);

    printf("Search Status: %s\n",
           SearchNode(head, search_value)
           ? "FOUND" : "NOT FOUND");

    return 0;
}

