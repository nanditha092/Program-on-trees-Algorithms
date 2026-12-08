#include <stdio.h>
#include <stdlib.h>
typedef struct Node
{
int data;
struct Node *left;
struct Node *right;
} Node;
Node *createNode(int value)
{
Node *newNode = malloc(sizeof(Node));
if (newNode == NULL)
{
printf("Memory allocation failed.\n");
exit(EXIT_FAILURE);
}
newNode->data = value;
newNode->left = NULL;
newNode->right = NULL;
return newNode;
}
Node *insert(Node *root, int value)
{
if (root == NULL)
return createNode(value);
if (value < root->data)
root->left = insert(root->left, value);
else if (value > root->data)
root->right = insert(root->right, value);
return root;
}
Node *search(Node *root, int target)
{
if (root == NULL || root->data == target)
return root;
if (target < root->data)
return search(root->left, target);
return search(root->right, target);
}
void inorder(Node *root)
{
if (root == NULL)
return;
inorder(root->left);
printf("%d ", root->data);
inorder(root->right);
}
void freeTree(Node *root)
{
if (root == NULL)
return;
freeTree(root->left);
freeTree(root->right);
free(root);
}
int main(void)
{
int values[] = {50, 30, 70, 20, 40, 60, 80};
int n = sizeof(values) / sizeof(values[0]);
Node *root = NULL;
for (int i = 0; i < n; i++)
root = insert(root, values[i]);
int target = 60;
printf("BST Inorder Traversal: ");
inorder(root);
printf("\n");
Node *result = search(root, target);
if (result != NULL)
printf("Element %d found in the BST.\n", target);
else
printf("Element %d not found in the BST.\n", target);
freeTree(root);
return 0;
}