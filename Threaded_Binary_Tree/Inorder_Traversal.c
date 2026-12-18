
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node* insert(struct node *root, int key) {
    struct node *ptr = root, *par = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) {
            printf("Duplicate value not allowed\n");
            return root;
        }

        par = ptr;

        if (key < ptr->data) {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        } else {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct node *tmp = (struct node*)malloc(sizeof(struct node));
    tmp->data = key;
    tmp->lthread = 1;
    tmp->rthread = 1;

    if (par == NULL) {
        tmp->left = NULL;
        tmp->right = NULL;
        root = tmp;
    }
    else if (key < par->data) {
        tmp->left = par->left;
        tmp->right = par;
        par->lthread = 0;
        par->left = tmp;
    }
    else {
        tmp->left = par;
        tmp->right = par->right;
        par->rthread = 0;
        par->right = tmp;
    }

    return root;
}

void inorder(struct node *root) {
    struct node *ptr = root;

    if (root == NULL) {
        printf("Tree is empty");
        return;
    }

    // Find the leftmost node
    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL) {
        printf("%d ", ptr->data);

        // Follow the inorder successor
        if (ptr->rthread == 1)
            ptr = ptr->right;
        else {
            ptr = ptr->right;

            while (ptr != NULL && ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main() {
    struct node *root = NULL;
    int n, i, key;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter node values:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        root = insert(root, key);
    }

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}
