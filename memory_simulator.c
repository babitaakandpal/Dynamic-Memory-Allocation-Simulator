#include <stdio.h>
#include <stdlib.h>

#define START_ADDRESS 1000
#define TOTAL_MEMORY 5000

typedef struct Block {
    int id, start, size, free;
    struct Block *next;
} Block;

static Block *head = NULL;
static int next_id = 1;

void initialize(void) {
    head = malloc(sizeof(Block));
    if (!head) { perror("malloc"); exit(EXIT_FAILURE); }
    *head = (Block){0, START_ADDRESS, TOTAL_MEMORY, 1, NULL};
}
void merge_free(void) {
    Block *cur=head;
    while(cur && cur->next) {
        if(cur->free && cur->next->free) {
            Block *dead=cur->next; cur->size+=dead->size; cur->next=dead->next; free(dead);
        } else cur=cur->next;
    }
}
void allocate_block(void) {
    int size; printf("Enter allocation size: ");
    if(scanf("%d",&size)!=1 || size<=0) { puts("Invalid size."); return; }
    Block *cur=head;
    while(cur && !(cur->free && cur->size>=size)) cur=cur->next;
    if(!cur) { puts("Allocation failed: no suitable free block."); return; }
    if(cur->size>size) {
        Block *remainder=malloc(sizeof(Block));
        if(!remainder) { puts("System memory error."); return; }
        *remainder=(Block){0,cur->start+size,cur->size-size,1,cur->next};
        cur->next=remainder; cur->size=size;
    }
    cur->free=0; cur->id=next_id++;
    printf("Allocated block ID %d at address %d (size %d).\n",cur->id,cur->start,cur->size);
}
void free_block(void) {
    int id; printf("Enter allocation ID to free: ");
    if(scanf("%d",&id)!=1) { puts("Invalid ID."); return; }
    for(Block *cur=head;cur;cur=cur->next) if(!cur->free && cur->id==id) {
        cur->free=1; cur->id=0; merge_free(); printf("Block %d freed.\n",id); return;
    }
    puts("Active allocation ID not found.");
}
void display(void) {
    puts("\nID    START    END      SIZE     STATUS");
    for(Block *cur=head;cur;cur=cur->next)
        printf("%-5d %-8d %-8d %-8d %s\n",cur->id,cur->start,cur->start+cur->size-1,cur->size,cur->free?"FREE":"ALLOCATED");
}
void cleanup(void) { while(head){Block *n=head->next;free(head);head=n;} }
int main(void) {
    initialize(); int choice;
    do {
        puts("\n1. Allocate\n2. Free\n3. Display memory map\n0. Exit");
        printf("Choice: ");
        if(scanf("%d",&choice)!=1) { puts("Invalid input."); break; }
        switch(choice) {
            case 1: allocate_block(); break;
            case 2: free_block(); break;
            case 3: display(); break;
            case 0: puts("Exiting simulator."); break;
            default: puts("Choose 0, 1, 2, or 3.");
        }
    } while(choice!=0);
    cleanup(); return 0;
}
