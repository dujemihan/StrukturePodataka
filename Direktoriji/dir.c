#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dir.h"

struct directory {
	char* name;
	directory* parent;
	directory* next;
	directory* subdir;
};

directory* createRoot() {
	return createDir("/", NULL);
}

directory* createDir(char const * const name, directory* parent) {
	directory* newDir = (directory*)calloc(1, sizeof(directory));
	newDir->name = _strdup(name);
	newDir->parent = parent;

	if (parent) {
		if (!parent->subdir) {
			parent->subdir = newDir;
		}
		else {
			newDir->next = parent->subdir;
			parent->subdir = newDir;
		}
	}
	return newDir;
}

char* getDirPath(directory* dir) {
	if (!dir)
		return NULL;

	if (!dir->parent)
		return calloc(1, sizeof(char));

	char* parentPath = getDirPath(dir->parent);
	char* path = calloc(strlen(parentPath) + strlen(dir->name) + 2, sizeof(*path));
	sprintf_s(path, strlen(parentPath) + strlen(dir->name) + 2, "%s/%s", parentPath, dir->name);
	free(parentPath);
	return path;
}

int traverseTree(directory* root, int depth)
{
	if (!root) {
		return 0;
	}

	for (int i = 0; i < depth; i++)
		printf("    ");

	printf("%s\n", root->name);

	directory* child = root->subdir;
	while (child) {
		traverseTree(child, depth + 1);
		child = child->next;
	}

	return 0;
}

int freeTree(directory* root)
{
	if (!root) {
		return 0;
	}

	while (root) {
		directory* next = root->next;
		freeTree(root->subdir);
		free(root->name);
		free(root);
		root = next;
	}
	return 0;
}

directory* getParent(directory* dir) {
	if (!dir) {
		return NULL;
	}
	return dir->parent;
}

directory* printChildren(directory* dir) {
	if (!dir || !dir->subdir) {
		return NULL;
	}
	directory* child = dir->subdir;
	while (child) {
		if (child->parent)
			printf("%s\t", child->name);
		child = child->next;
	}
	fputc('\n', stdout);
	return dir->subdir;
}

int findChild(directory* dir, char const* const name, directory** child) {
	if (!dir || !name || !child) {
		return -EINVAL;
	}

	directory* current = dir->subdir;
	while (current) {
		if (strcmp(current->name, name) == 0) {
			*child = current;
			return 0;
		}
		current = current->next;
	}
	return DIR_NOT_FOUND;
}