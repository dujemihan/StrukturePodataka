#pragma once

typedef struct tree tree;

tree* insertTree(tree* root, int value);
tree* freeTree(tree* root);
int findMinValue(tree* root);
tree* findElement(tree* root, int value);
int traverseInOrder(tree* root, void (callback)(int));
int traversePreOrder(tree* root, void (callback)(int));
int traversePostOrder(tree* root, void (callback)(int));
int traverseLevelOrder(tree* root, void (callback)(int));
