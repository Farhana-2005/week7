/* 5 Write a program to delete a node from a BST. */

#include <stdio.h>
#include <stdlib.h>

struct Node{ int data; struct Node *left, *right; };
struct Node* newNode(int v){ struct Node *n = malloc(sizeof *n); n->data=v; n->left=n->right=NULL; return n; }
struct Node* insert(struct Node* root, int key){
    if(!root) return newNode(key);
    if(key < root->data) root->left = insert(root->left, key);
    else root->right = insert(root->right, key);
    return root;
}

struct Node* findMin(struct Node* r){ while(r->left) r = r->left; return r; }

struct Node* deleteNode(struct Node* root, int key){
    if(!root) return NULL;
    if(key < root->data) root->left = deleteNode(root->left, key);
    else if(key > root->data) root->right = deleteNode(root->right, key);
    else {
        // node found
        if(!root->left){
            struct Node* tmp = root->right; free(root); return tmp;
        } else if(!root->right){
            struct Node* tmp = root->left; free(root); return tmp;
        } else {
            // two children: replace with inorder successor
            struct Node* succ = findMin(root->right);
            root->data = succ->data;
            root->right = deleteNode(root->right, succ->data);
        }
    }
    return root;
}

void inorder(struct Node *r){ if(!r) return; inorder(r->left); printf("%d ", r->data); inorder(r->right); }

int main(){
    int vals[] = {50,30,20,40,70,60,80};
    struct Node *root = NULL;
    for(int i=0;i<7;i++) root = insert(root, vals[i]);
    printf("Before delete: "); inorder(root); printf("\n");
    root = deleteNode(root, 50); // delete root with two children
    printf("After delete 50: "); inorder(root); printf("\n");
    root = deleteNode(root, 20); // delete leaf
    printf("After delete 20: "); inorder(root); printf("\n");
    return 0;
}