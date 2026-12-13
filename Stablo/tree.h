#pragma once

typedef struct tree tree;

tree* insertTree(tree* root, int value);
tree* freeTree(tree* root);
int findMinValue(tree* root);
tree* findElement(tree* root, int value);