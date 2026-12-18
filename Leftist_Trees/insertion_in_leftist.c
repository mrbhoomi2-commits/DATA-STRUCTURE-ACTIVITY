
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    int npl;
    struct node *left, *right;
};

struct node* createNode(int value) {
    struct node *newNode;

    newNode = (struct node*)malloc(sizeof(struct node));

    newNode->data = value;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int getNPL(struct node *root) {
    if (root == NULL)
        return -1;

    return root->npl;
}

struct node* merge(struct node *h1, struct node *h2) {
    struct node *temp;

    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->data > h2->data) {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (getNPL(h1->left) < getNPL(h1->right)) {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    h1->npl = getNPL(h1->right) + 1;

    return h1;
}

struct node* insert(struct node *root, int value) {
    struct node *newNode = createNode(value);

    return merge(root, newNode);
}

void inorder(struct node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct node *root = NULL;
    int n, i, value;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}
