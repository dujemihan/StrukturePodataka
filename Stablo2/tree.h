#pragma once

//#define ENABLE_DEBUG
#ifdef ENABLE_DEBUG
#define DEBUG(fmt, ...) fprintf(stderr, "DEBUG: " fmt, __VA_ARGS__)
#else
#define DEBUG(fmt, ...)
#endif

typedef struct tree tree;

tree* insertElement(tree* root, int value);
tree* deleteElement(tree* root, int value);
tree* freeTree(tree* root);
int findMinValue(tree* root);
tree* findElement(tree* root, int value);
int traverseInOrder(tree* root, void* ctx, void (callback)(int, void*));
int traversePreOrder(tree* root, void* ctx, void (callback)(int, void*));
int traversePostOrder(tree* root, void* ctx, void (callback)(int, void*));
int traverseLevelOrder(tree* root, void* ctx, void (callback)(int, void*));
int replace(tree* root);
