#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dir.h"

int main() {
	directory* root = createRoot();
	directory* subdir1 = createDir("subdir1", root);
	directory* subdir2 = createDir("subdir2", root);
	directory* subsubdir1 = createDir("subsubdir1", subdir1);
	directory* current = root;

	while (1) {
		fputs("> ", stdout);
		char command[256];
		char* ctx = NULL;
		if (!fgets(command, sizeof(command), stdin)) {
			continue;
		}
		
		command[strcspn(command, "\n")] = '\0';
		char* cmd = strtok_s(command, " \t", &ctx);
		char* arg = strtok_s(NULL, " \t", &ctx);

		if (!cmd)
			continue;

		if (strncmp(cmd, "help", 4) == 0) {
			fputs("Available commands:\n", stdout);
			fputs("  help - Show this help message\n", stdout);
			fputs("  exit - Exit the program\n", stdout);
			fputs("  md <dir> - Create a new directory\n", stdout);
			fputs("  cd <dir> - Change to a child directory\n", stdout);
			fputs("  cd.. - Change to the parent directory\n", stdout);
			fputs("  pwd - Print the current directory path\n", stdout);
			fputs("  dir - List child directories\n", stdout);
			fputs("  tree - Print the directory tree from the current directory\n", stdout);
		}
		else if (strncmp(cmd, "exit", 4) == 0) {
			break;
		}
		else if (strncmp(cmd, "md", 2) == 0) {
			if (!arg) {
				fputs("Usage: md <dir>\n", stdout);
				continue;
			}

			createDir(arg, current);
		}
		else if (strncmp(cmd, "cd..", 4) == 0) {
			directory* parent = getParent(current);
			if (parent)
				current = parent;
		}
		else if (strncmp(cmd, "cd", 2) == 0) {
			if (!arg) {
				fputs("Usage: cd <dir>\n", stdout);
				continue;
			}

			directory* child;
			switch (findChild(current, arg, &child)) {
			case 0:
				current = child;
				break;
			case DIR_NOT_FOUND:
				printf("Directory not found: %s\n", arg);
				break;
			default:
				printf("findChild(): Unexpected error\n");
			}
		}
		else if (strncmp(cmd, "pwd", 3) == 0) {
			char* path = getDirPath(current);
			if (path != NULL) {
				printf("%s\n", path);
				free(path);
			}
		}
		else if (strncmp(cmd, "dir", 3) == 0) {
			printChildren(current);
		}
		else if (strncmp(cmd, "tree", 4) == 0) {
			traverseTree(current, 0);
		}
		else {
			printf("Unknown command: %s\n", cmd);
		}
	}

	freeTree(root);
	return 0;
}