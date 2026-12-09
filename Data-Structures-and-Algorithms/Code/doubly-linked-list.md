# Structure
```c
struct node
{
    struct node *prev;       // address of the PREVIOUS node
    int data;                 // the payload
    struct node *next;       // address of the NEXT node

};
```
# Insert At Beginning
```text
Step 1: Create newNode ; newNode → data = value
Step 2: newNode → prev = NULL
Step 3: newNode → next = head
Step 4: IF head ≠ NULL THEN head → prev = newNode   // the line people forget!
Step 5: head = newNode
```
# Insert At End
```text
Step 1: Create newNode ; newNode → data = value ; newNode → next = NULL
Step 2: IF head = NULL THEN { newNode → prev = NULL ; head = newNode ; STOP }
Step 3: temp = head
Step 4: WHILE temp → next ≠ NULL DO temp = temp → next
Step 5: temp → next = newNode          // forward link
Step 6: newNode → prev = temp          // BACKWARD link
```

# Insert At Position P
```text
Step 1: IF pos = 1 THEN do "insert at beginning" ; STOP
Step 2: temp = head ; walk forward to the node AFTER which to insert
Step 3: IF temp = NULL THEN print "Invalid position" ; STOP
Step 4: Create newNode ; newNode → data = value

        FOUR links must be set:
Step 5: newNode → next = temp → next                  // 1 new -> right neighbour
Step 6: newNode → prev = temp                         // 2 new -> left  neighbour
Step 7: IF temp → next ≠ NULL THEN temp → next → prev = newNode  // 3 right -> new
Step 8: temp → next = newNode                         // 4 left  -> new
```

# Delete At Beginning
```text
Step 1: IF head = NULL THEN STOP
Step 2: temp = head
Step 3: head = head → next
Step 4: IF head ≠ NULL THEN head → prev = NULL   // new first node has no predecessor
Step 5: free(temp)
```

# Delete At End
```text
Step 1: IF head = NULL THEN STOP
Step 2: temp = head
Step 3: WHILE temp → next ≠ NULL DO temp = temp → next     // walk to the tail
Step 4: IF temp → prev ≠ NULL THEN temp → prev → next = NULL
        ELSE head = NULL                                   // only one node existed
Step 5: free(temp)
```

# Delete At Position P
```text
Step 1: IF temp → prev ≠ NULL THEN temp → prev → next = temp → next
        ELSE head = temp → next                            // deleting the head
Step 2: IF temp → next ≠ NULL THEN temp → next → prev = temp → prev
Step 3: free(temp)
```

# Display
```c
**FORWARD**
temp = head;
while (temp != NULL)
{
    printf("%d ", temp->data);
    temp = temp->next;
}

**BACKWARD**
temp = head;
while (temp -> next != NULL) 
    temp = temp -> next;
while (temp != NULL) 
    printf("%d ", temp->data);
    temp = temp->prev;
```

# Searching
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