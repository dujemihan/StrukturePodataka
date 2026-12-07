#pragma once

typedef struct directory directory;

#define DIR_NOT_FOUND (-1)

directory* createRoot();
directory* createDir(char const * const name, directory* parent);
char* dirName(directory* dir);
int traverseTree(directory* root, int depth);
int freeTree(directory* root);
char* getDirPath(directory* dir);
directory* getParent(directory* dir);
directory* printChildren(directory* dir);
int findChild(directory* dir, char const* const name, directory** child);