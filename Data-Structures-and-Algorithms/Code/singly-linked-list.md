# Singly Linked List Notes

## Structure
```c
struct node
{
    int data;           // the data part
    struct node *next;  // the address part
    // (SELF-REFERENTIAL structure — same node type)
};
```

## Insert At Beginning
```text
1. Create new node;
2. set newnode -> data = value;
3. newnode -> next = head;
4. head = newnode;
```

## Insert At End
```text
1. Create new node;
2. set newnode -> data = value;
3. newnode -> next = NULL;
4. IF head = NULL THEN head = newnode; STOP
5. temp = head;
6. WHILE temp -> next != NULL DO temp = temp -> next;
7. temp -> next = newnode;
```

## Insert At Position P
```text
1. IF pos = 1 THEN do "insert at beginning" ; STOP
2. temp = head ; i = 1
3. WHILE i < pos-1 AND temp ≠ NULL DO { temp = temp → next ; i = i + 1 }
4. IF temp = NULL THEN print "Invalid Position" ; STOP
5. Create newNode ; newNode → data = value
6. newNode → next = temp → next     // new node inherits temp's successor
7. temp → next = newNode            // temp now points at the new node
```

## Delete At Beginning
```text
1. IF head = NULL THEN ; print "List is empty" ; STOP
2. temp = head      // remember it
3. head = head → next  // unlink
4. free(temp)       // release
```

## Delete At End
```text
1. IF head = NULL THEN STOP
2. IF head → next = NULL THEN
       free(head) ; head = NULL ; STOP
3. temp = head
4. WHILE temp → next ≠ NULL DO
       { prev = temp ; temp = temp → next }
5. prev → next = NULL
6. free(temp)
```

## Delete At Position P
```text
1. IF head = NULL THEN STOP
2. IF pos = 1 THEN do "delete at beginning" ; STOP
3. temp = head ; i = 1
4. WHILE i < pos AND temp ≠ NULL DO { prev = temp ; temp = temp → next ; i++ }
5. IF temp = NULL THEN print "Invalid Position" ; STOP
6. prev → next = temp → next       // bridge over the doomed node
7. free(temp)
```

## Display
```c
temp = head;
while (temp != NULL)
{
    printf("%d ", temp->data);
    temp = temp->next;
}
```

## Searching
```text
1. SET ptr = head ; SET pos = 1
2. IF ptr = NULL THEN print "List is empty" ; STOP
3. WHILE ptr ≠ NULL DO
       IF ptr → data = KEY THEN
           print "Found at position", pos ; STOP
       END IF
       ptr = ptr → next
       pos = pos + 1
   END WHILE
4. print "Key not found"
```