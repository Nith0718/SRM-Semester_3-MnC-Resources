# Circular Linked List Notes

## Definition
> "Circular Linked List is a variation of a linked list in which the first element points to the last element and the last element points to the first element."

Two types: Singly Linked List as Circular and Doubly Linked List as Circular.

## Insert At Beginning
*Slides 67–68 — The PPT's own step list*

```text
Step 1 - Create a newNode with the given value.
Step 2 - Check whether the list isEmpty (head == NULL)
Step 3 - If it is Empty then, set head = newNode and newNode → next = head
Step 4 - If it is Not Empty then, define a Node pointer 'temp' and initialize with 'head'
Step 5 - Keep moving 'temp' to its next node until it reaches the last node
         (until temp → next == head)
Step 6 - Set 'newNode → next = head', 'head = newNode' and 'temp → next = head'
```

```c
void insertAtBeginning(int value)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;          // points to ITSELF
    } else {
        struct Node *temp = head;

        while (temp->next != head)     // walk to the LAST node
            temp = temp->next;

        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }
}
```

## Insert At End
*Slides 69–70*

```c
void insertAtEnd(int value)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
    } else {
        struct Node *temp = head;

        while (temp->next != head)
            temp = temp->next;

        temp->next = newNode;       // old last node points at the new node
        newNode->next = head;       // new node closes the ring
    }
}
```

## Deletion
*Slides 74–81*

### Delete From Beginning
*Slides 75–76*

```text
Step 1 - Check whether list is Empty (head == NULL)
Step 2 - If Empty, display 'List is Empty!!! Deletion is not possible' and terminate
Step 3 - If Not Empty, define two Node pointers 'temp1' and 'temp2', both = head
Step 4 - Check whether list has only ONE node (temp1 → next == head)
Step 5 - If TRUE, set head = NULL and delete temp1
Step 6 - If FALSE, move temp1 until it reaches the last node (until temp1 → next == head)
Step 7 - Then set head = temp2 → next, temp1 → next = head, and delete temp2
```

```c
void deleteFromBeginning() {
    struct Node *temp = head;
    struct Node *last = head;

    while (last->next != head)
        last = last->next;                // find the last node

    head = head->next;                    // move head forward
    last->next = head;                    // re-close the ring
    free(temp);
}
```

### Delete From End
*Slides 77–78*

```text
Step 4 - Check whether list has only one node (temp1 → next == head)
Step 5 - If TRUE, set head = NULL, delete temp1, terminate
Step 6 - If FALSE, set temp2 = temp1 and move temp1 to its next node,
         repeating until temp1 reaches the LAST node
Step 7 - Set temp2 → next = head and delete temp1
```

```c
void deleteFromEnd() {
    struct Node *temp = head, *prev = NULL;

    while (temp->next != head) {
        prev = temp;
        temp = temp->next;
    }

    prev->next = head;          // second-last node now closes the ring
    free(temp);
}
```
```C
#Josephus Problem - PSEUDOCODE

1. curr = head
2. prev = last node of the circular list
3. While curr.next != curr                    // more than one passenger remains
        Repeat K - 1 times
              prev = curr
              curr = curr.next                // count K-1 forward
        Print "Removed Passenger:", curr.data
        prev.next = curr.next                 // unlink the K-th passenger
        Free curr
        curr = prev.next                      // resume from the very next one
4. Print "Final Passenger:", curr.data
5. Return curr
```