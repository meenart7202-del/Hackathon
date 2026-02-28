#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 7

struct Book{
    int bookId;
    char title[100];
    char author[100];
    int isAvailable;
    struct Book* next;
};

struct Book* createBook(int id,char title[],char author[],int available){

    struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));

    newBook->bookId = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->isAvailable = available;
    newBook->next = NULL;

    return newBook;
}


struct Book* insertSorted(struct Book* head,struct Book* newBook){

    if(head == NULL || strcmp(newBook->title, head->title) < 0){
        newBook->next = head;
        return newBook;
    }

    struct Book* current = head;

    while(current->next != NULL &&
           strcmp(current->next->title, newBook->title) < 0){
        current = current->next;
    }

    newBook->next = current->next;
    current->next = newBook;

    return head;
}

struct Book* deleteByBookId(struct Book* head, int id){

    if(head == NULL)
        return head;

    
    if(head->bookId == id){
        struct Book* temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    struct Book* current = head;

    while(current->next != NULL &&
           current->next->bookId != id){
        current = current->next;
    }

    if(current->next == NULL){
        printf("Book not found!\n");
        return head;
    }

    struct Book* temp = current->next;
    current->next = temp->next;
    free(temp);

    return head;
}


struct Book* searchByTitle(struct Book* head, char title[]){

    while(head != NULL){
        if(strcmp(head->title, title) == 0)
            return head;

        head = head->next;
    }

    return NULL;
}


void displayList(struct Book* head){

    while (head != NULL) {
        printf("%d | %s | %s | %s\n",
               head->bookId,
               head->title,
               head->author,
               head->isAvailable ? "Available" : "Not Available");

        head = head->next;
    }
}

struct Book* hashTable[TABLE_SIZE];

int hashFunction(char title[]){

    int sum = 0;
    int i;

    for(i = 0; title[i] != '\0'; i++){
        sum += title[i];
    }

    return sum % TABLE_SIZE;
}

void hashInsert(struct Book* book) {

    int index = hashFunction(book->title);

    book->next = hashTable[index];
    hashTable[index] = book;
}

struct Book* hashSearch(char title[]) {

    int index = hashFunction(title);

    struct Book* current = hashTable[index];

    while (current != NULL) {
        if (strcmp(current->title, title) == 0)
            return current;

        current = current->next;
    }

    return NULL;
}

void hashDisplay(){

    int i;

    for(i = 0;i < TABLE_SIZE;i++){

        printf("Bucket %d: ", i);

        struct Book* current = hashTable[i];

        while(current != NULL){
            printf("%s->", current->title);
            current = current->next;
        }

        printf("null\n");
    }
}


void insertionSort(int arr[], int n){

    int i, j, key;

    for(i = 1; i < n; i++){

        key = arr[i];
        j = i - 1;

        while(j >= 0 && arr[j] > key){
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}


int main(){

    struct Book* head = NULL;

    int i;

    for(i = 0;i < TABLE_SIZE;i++)
        hashTable[i] = NULL;

    head = insertSorted(head, createBook(1,"Algorithms","Cormen",1));
    head = insertSorted(head, createBook(2,"Data Structures","Mark",1));
    head = insertSorted(head, createBook(3,"Operating Systems","Silberschatz",1));
    head = insertSorted(head, createBook(4,"C Programming","Dennis",1));
    head = insertSorted(head, createBook(5,"Networking","Andrew",1));
    head = insertSorted(head, createBook(6,"Web Development","John",1));
    head = insertSorted(head, createBook(7,"AI Basics","Tom",1));
    head = insertSorted(head, createBook(8,"Database Systems","Elmasri",1));

    printf("\n--- Sorted Linked List ---\n");
    displayList(head);

    //insert into hash table
    struct Book* temp = head;

    while(temp != NULL){
        hashInsert(temp);
        temp = temp->next;
    }

    printf("\n--- Hash Table ---\n");
    hashDisplay();

    // Search test
    printf("\nSearching for 'AI Basics'...\n");

    if(hashSearch("AI Basics") != NULL)
        printf("Found!\n");
    else
        printf("Not Found!\n");

    printf("\nSearching for 'Physics'...\n");

    if(hashSearch("Physics") != NULL)
        printf("Found!\n");
    else
        printf("Not Found!\n");

    //to delete two books
    head = deleteByBookId(head,3);
    head = deleteByBookId(head,5);

    printf("\n--- After Deletion ---\n");
    displayList(head);

    // Insertion sort example
    int ids[] = {8,3,1,6,2};
    int n = 5;

    insertionSort(ids,n);

    printf("\nSorted IDs using Insertion Sort:\n");
    for(i=0;i<n;i++)
        printf("%d ",ids[i]);

    return 0;
}