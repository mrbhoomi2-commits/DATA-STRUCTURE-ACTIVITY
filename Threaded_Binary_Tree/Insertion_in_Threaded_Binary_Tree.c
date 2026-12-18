
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node* insert(struct node* root, int key)
{
    struct node *ptr = root;
    struct node *parent = NULL;
    struct node *newNode;

    while (ptr != NULL)
    {
        if (key == ptr->data)
        {
            printf("Duplicate key not allowed\n");
            return root;
        }

        parent = ptr;

        if (key < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    newNode = (struct node*)malloc(sizeof(struct node));

    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        return root;
    }

    newNode->data = key;
    newNode->lthread = 1;
    newNode->rthread = 1;

    if (parent == NULL)
    {
        newNode->left = NULL;
        newNode->right = NULL;
        root = newNode;
    }
    else if (key < parent->data)
    {
        newNode->left = parent->left;
        newNode->right = parent;
        parent->lthread = 0;
        parent->left = newNode;
    }
    else
    {
        newNode->left = parent;
        newNode->right = parent->right;
        parent->rthread = 0;
        parent->right = newNode;
    }

    return root;
}

void inorder(struct node* root)
{
    struct node *ptr = root;

    if (ptr == NULL)
        return;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;

            while (ptr != NULL && ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    struct node* root = NULL;
    int n, key, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter element: ");
        scanf("%d", &key);
        root = insert(root, key);
    }

    printf("Inorder traversal: ");
    inorder(root);

    return 0;
}
