#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define BLOCK_SIZE 512

typedef struct {
    char name[32];
    char data[BLOCK_SIZE];
    int used;
} File;

File files[MAX_FILES];

void save_disk() {
    FILE* fp = fopen("disk.img", "wb");

    if (!fp) {
        printf("Error saving disk\n");
        return;
    }

    fwrite(files, sizeof(File), MAX_FILES, fp);
    fclose(fp);
}

void load_disk() {
    FILE* fp = fopen("disk.img", "rb");

    if (!fp) {
        printf("No disk found. Starting new file system.\n");
        return;
    }

    fread(files, sizeof(File), MAX_FILES, fp);
    fclose(fp);
    printf("Loaded disk.img\n");
}

void create_file(char* name) {
    if (!name) {
        printf("Usage: create <filename>\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].name, name) == 0) {
            printf("File already exists\n");
            return;
        }
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].used) {
            strncpy(files[i].name, name, sizeof(files[i].name) - 1);
            files[i].name[sizeof(files[i].name) - 1] = '\0';
            files[i].data[0] = '\0';
            files[i].used = 1;

            save_disk();
            printf("File created: %s\n", name);
            return;
        }
    }

    printf("No space left!\n");
}

void write_file(char* name, char* content) {
    if (!name || !content) {
        printf("Usage: write <filename> <content>\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].name, name) == 0) {
            strncpy(files[i].data, content, BLOCK_SIZE - 1);
            files[i].data[BLOCK_SIZE - 1] = '\0';

            save_disk();
            printf("Written to %s\n", name);
            return;
        }
    }

    printf("File not found\n");
}

void read_file(char* name) {
    if (!name) {
        printf("Usage: read <filename>\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].name, name) == 0) {
            printf("Content: %s\n", files[i].data);
            return;
        }
    }

    printf("File not found\n");
}

void list_files() {
    printf("Files:\n");

    int found = 0;

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used) {
            printf("- %s\n", files[i].name);
            found = 1;
        }
    }

    if (!found) {
        printf("No files found\n");
    }
}

void delete_file(char* name) {
    if (!name) {
        printf("Usage: delete <filename>\n");
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].used && strcmp(files[i].name, name) == 0) {
            files[i].used = 0;
            files[i].name[0] = '\0';
            files[i].data[0] = '\0';

            save_disk();
            printf("Deleted %s\n", name);
            return;
        }
    }

    printf("File not found\n");
}

int main() {
    char command[256];

    load_disk();

    while (1) {
        printf("fs> ");

        if (!fgets(command, sizeof(command), stdin)) {
            break;
        }

        char* cmd = strtok(command, " \n");

        if (!cmd) {
            continue;
        }

        if (strcmp(cmd, "create") == 0) {
            char* name = strtok(NULL, " \n");
            create_file(name);
        }
        else if (strcmp(cmd, "write") == 0) {
            char* name = strtok(NULL, " ");
            char* content = strtok(NULL, "\n");
            write_file(name, content);
        }
        else if (strcmp(cmd, "read") == 0) {
            char* name = strtok(NULL, " \n");
            read_file(name);
        }
        else if (strcmp(cmd, "list") == 0) {
            list_files();
        }
        else if (strcmp(cmd, "delete") == 0) {
            char* name = strtok(NULL, " \n");
            delete_file(name);
        }
        else if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else {
            printf("Unknown command\n");
        }
    }

    return 0;
}