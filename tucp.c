#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <libgen.h>
#include <errno.h>
#include <limits.h>

int copyFile(const char *src, const char *dest) {
    int in_fd, out_fd;
    char buffer[4096];
    ssize_t bytesRead;

    // Open source file
    in_fd = open(src, O_RDONLY);
    if (in_fd < 0) {
        perror("Error opening source file");
        return -1;
    }

    // Open/create destination file (overwrite if exists)
    out_fd = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        perror("Error opening/creating destination file");
        close(in_fd);
        return -1;
    }

    // Copy loop
    while ((bytesRead = read(in_fd, buffer, sizeof(buffer))) > 0) {
        if (write(out_fd, buffer, bytesRead) != bytesRead) {
            perror("Error writing to destination file");
            close(in_fd);
            close(out_fd);
            return -1;
        }
    }

    if (bytesRead < 0) {
        perror("Error reading source file");
    }

    close(in_fd);
    close(out_fd);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s source... destination\n", argv[0]);
        exit(1);
    }

    struct stat st;
    char *dest = argv[argc - 1];

    // Check if destination is a directory
    if (stat(dest, &st) == 0 && S_ISDIR(st.st_mode)) {
        // Copy all sources into directory
        for (int i = 1; i < argc - 1; i++) {
            char destPath[PATH_MAX];
            snprintf(destPath, sizeof(destPath), "%s/%s", dest, basename(argv[i]));
            if (copyFile(argv[i], destPath) != 0) {
                fprintf(stderr, "Failed to copy %s → %s\n", argv[i], destPath);
            }
        }
    } else {
        // Destination is a file
        if (argc > 3) {
            fprintf(stderr, "Error: Multiple sources but destination is not a directory.\n");
            exit(1);
        }
        if (copyFile(argv[1], dest) != 0) {
            fprintf(stderr, "Failed to copy %s → %s\n", argv[1], dest);
            exit(1);
        }
    }

    return 0;
}
