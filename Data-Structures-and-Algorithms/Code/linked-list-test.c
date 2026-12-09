#include <stdio.h>
int n, i, pos, key;
int data[100];

void create() {
    printf("Enter no. of nodes: ");
    scanf("%d", &n);
    for(i=0;i<n;i++) {
        printf("Enter data for node %d: ", i+1);
        scanf("%d", &data);
    }
    printf("Nodes created successfully.\n");
}

void display() {
    printf("The data in the nodes are:\n");
    for(i=0;i<n;i++) {
        printf("%d ", data);    
    }
    printf("\n");
}

void insert() {
printf("Enter the position to insert you need to insert: ");
scanf("%d", &pos);
if (pos >=n) {
    printf("Invalid position.\n");
} else {
    for(i=n-1;i>=pos;i--) {
        data[i+1] = data[i];
        printf("Enter data to insert at position %d: ", pos);
        scanf("%d", &data[pos]);
        data[pos] = data;
        n++;
    }
    printf("Node inserted successfully.\n");
    }
}

void deletion() {
    printf("Enter the position to delete: ");
    scanf("%d", &pos);
    if (pos >= n) {
        printf("Invalid position.\n");
    } else {
        for(i=pos;i<n-1;i++) {
            data[i] = data[i+1];
        }
        n--;
        printf("Node deleted successfully.\n");
    }
}

void search() {
    printf("Enter the data to search: ");
    scanf("%d", &key);
    for(i=0;i<n;i++) {
        if(data[i] == key) {
            printf("Data found at position %d.\n", i);
            return;
        }
    }
    printf("Data not found.\n");
}