#include "minifs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

static int write_all(int fd, const void *buf, size_t count)
{
    const char *p_buf = (const char *)buf;
    size_t total_wrote = 0;

    while (total_wrote < count) {
        ssize_t n = write(fd, p_buf + total_wrote, count - total_wrote);
        if (n < 0) {
            if (errno == EINTR) continue;   

            return -1;
        }
        if (n == 0) {                       

            errno = EIO;
            return -1;
        }
        total_wrote += (size_t)n;
    }
    return 0;
}

static ssize_t read_all(int fd, void *buf, size_t count)
{
    char *p_buf = (char *)buf;
    size_t total_read = 0;

    while (total_read < count) {
        ssize_t n = read(fd, p_buf + total_read, count - total_read);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) break;                  

        total_read += (size_t)n;
    }
    return (ssize_t)total_read;
}

static int read_exact(int fd, void *buf, size_t count)
{
    ssize_t got = read_all(fd, buf, count);
    if (got < 0) {
        perror("read failed");
        return -1;
    }
    if ((size_t)got != count) {
        fprintf(stderr, "read failed: unexpected end of file (wanted %zu bytes, got %zd)\n",
                count, got);
        return -1;
    }
    return 0;
}

static int read_metadata(int fd, MiniFSHeader *header, DirectoryEntry entries[])
{
    if (lseek(fd, 0, SEEK_SET) < 0) {
        perror("lseek failed");
        return -1;
    }
    if (read_exact(fd, header, sizeof(MiniFSHeader)) < 0)
        return -1;
    if (read_exact(fd, entries, sizeof(DirectoryEntry) * MAX_FILES) < 0)
        return -1;
    if (header->magic != MINIFS_MAGIC) {
        fprintf(stderr, "Not a MiniFS image (bad magic number)\n");
        return -1;
    }
    return 0;
}

int minifs_create(const char *image)
{
    int image_fd = open(image, O_CREAT | O_TRUNC | O_RDWR, 0644);
    if (image_fd < 0) {
        perror("open failed");
        return -1;
    }

    MiniFSHeader header;
    memset(&header, 0, sizeof(header));
    header.magic = MINIFS_MAGIC;
    header.num_files = 0;

    DirectoryEntry entries[MAX_FILES];
    memset(entries, 0, sizeof(entries));

    if (write_all(image_fd, &header, sizeof(header)) < 0 ||
        write_all(image_fd, entries, sizeof(entries)) < 0) {
        perror("write failed");
        close(image_fd);
        return -1;
    }

    if (close(image_fd) < 0) {
        perror("close failed");
        return -1;
    }

    printf("MiniFS image Created: %s\n", image);
    return 0;
}

int minifs_list(const char *image)
{
    int image_fd = open(image, O_RDONLY);
    if (image_fd < 0) {
        perror("open failed");
        return -1;
    }

    MiniFSHeader header;
    DirectoryEntry entries[MAX_FILES];
    if (read_metadata(image_fd, &header, entries) < 0) {
        close(image_fd);
        return -1;
    }
    close(image_fd);

    printf("Filename                      Size     Offset\n");
    printf("---------------------------------------------\n");
    for (int x = 0; x < MAX_FILES; x++)
        if (entries[x].used == 1)
            printf("%-32.32s%-10d%-12d\n", entries[x].filename, entries[x].size, entries[x].offset);
    return 0;
}

int minifs_add(const char *image, const char *source)
{
    int rc = -1;
    int source_fd = -1, image_fd = -1;
    char *source_buf = NULL;

    if (strlen(source) > MAX_FILENAME - 1) {
        fprintf(stderr, "File name too big!\n");
        return -1;
    }

    source_fd = open(source, O_RDONLY);
    if (source_fd < 0) {
        perror("open failed");
        return -1;
    }

    off_t source_size = lseek(source_fd, 0, SEEK_END);
    if (source_size < 0) {
        perror("lseek failed");
        goto done;
    }

    image_fd = open(image, O_RDWR);
    if (image_fd < 0) {
        perror("open failed");
        goto done;
    }

    MiniFSHeader header;
    DirectoryEntry entries[MAX_FILES];
    if (read_metadata(image_fd, &header, entries) < 0)
        goto done;

    if (header.num_files >= MAX_FILES) {
        fprintf(stderr, "Max files reached!\n");
        goto done;
    }
    for (int x = 0; x < MAX_FILES; x++) {
        if (entries[x].used == 1 && strcmp(entries[x].filename, source) == 0) {
            fprintf(stderr, "file already exists!\n");
            goto done;
        }
    }

    int empty_entry = -1;
    for (int x = 0; x < MAX_FILES; x++) {
        if (entries[x].used == 0) {
            empty_entry = x;
            break;
        }
    }
    if (empty_entry < 0) {
        fprintf(stderr, "No free directory entry!\n");
        goto done;
    }

    if (lseek(source_fd, 0, SEEK_SET) < 0) {
        perror("lseek failed");
        goto done;
    }
    if (source_size > 0) {
        source_buf = malloc((size_t)source_size);
        if (source_buf == NULL) {
            perror("malloc failed");
            goto done;
        }
        if (read_exact(source_fd, source_buf, (size_t)source_size) < 0)
            goto done;
    }

    off_t data_offset = lseek(image_fd, 0, SEEK_END);
    if (data_offset < 0) {
        perror("lseek failed");
        goto done;
    }

    if (source_size > 0 && write_all(image_fd, source_buf, (size_t)source_size) < 0) {
        perror("write failed");
        goto done;
    }

    DirectoryEntry added_entry;
    memset(&added_entry, 0, sizeof(added_entry));
    added_entry.size = source_size;
    added_entry.offset = data_offset;
    added_entry.used = 1;
    strncpy(added_entry.filename, source, MAX_FILENAME - 1);
    added_entry.filename[MAX_FILENAME - 1] = '\0';
    entries[empty_entry] = added_entry;
    header.num_files++;

    if (lseek(image_fd, 0, SEEK_SET) < 0) {
        perror("lseek failed");
        goto done;
    }
    if (write_all(image_fd, &header, sizeof(header)) < 0 ||
        write_all(image_fd, entries, sizeof(entries)) < 0) {
        perror("write failed");
        goto done;
    }

    printf("Added %s (%d bytes)\n", added_entry.filename, added_entry.size);
    rc = 0;

done:
    free(source_buf);
    if (source_fd >= 0) close(source_fd);
    if (image_fd >= 0) close(image_fd);
    return rc;
}

int minifs_extract(const char *image, const char *name, const char *destination)
{
    int rc = -1;
    int dest_fd = -1;
    char *extract_buffer = NULL;

    int image_fd = open(image, O_RDONLY);
    if (image_fd < 0) {
        perror("open failed");
        return -1;
    }

    MiniFSHeader header;
    DirectoryEntry entries[MAX_FILES];
    if (read_metadata(image_fd, &header, entries) < 0)
        goto done;

    int same = -1;
    for (int x = 0; x < MAX_FILES; x++) {
        if (entries[x].used == 1 && strcmp(entries[x].filename, name) == 0) {
            same = x;
            break;
        }
    }
    if (same == -1) {
        fprintf(stderr, "File name not found: %s\n", name);
        goto done;
    }

    size_t size = (size_t)entries[same].size;

    if (lseek(image_fd, entries[same].offset, SEEK_SET) < 0) {
        perror("lseek failed");
        goto done;
    }
    if (size > 0) {
        extract_buffer = malloc(size);
        if (extract_buffer == NULL) {
            perror("malloc failed");
            goto done;
        }
        if (read_exact(image_fd, extract_buffer, size) < 0)
            goto done;
    }

    dest_fd = open(destination, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (dest_fd < 0) {
        perror("open destination failed");
        goto done;
    }
    if (size > 0 && write_all(dest_fd, extract_buffer, size) < 0) {
        perror("write failed");
        goto done;
    }

    printf("Extracted %s to %s\n", name, destination);
    rc = 0;

done:
    free(extract_buffer);
    if (dest_fd >= 0 && close(dest_fd) < 0 && rc == 0) {
        perror("close failed");
        rc = -1;
    }
    close(image_fd);
    return rc;
}

static void usage(const char *prog){
    fprintf(stderr,
        "Usage:\n"
        "  %s create <image>\n"
        "  %s list <image>\n"
        "  %s add <image> <source-file>\n"
        "  %s extract <image> <stored-name> <destination>\n",
        prog, prog, prog, prog);
}

int main(int argc, char *argv[])
{
    if (argc < 3) { usage(argv[0]); return EXIT_FAILURE; }

    int rc = -1;
    if (strcmp(argv[1], "create") == 0 && argc == 3)
        rc = minifs_create(argv[2]);
    else if (strcmp(argv[1], "list") == 0 && argc == 3)
        rc = minifs_list(argv[2]);
    else if (strcmp(argv[1], "add") == 0 && argc == 4)
        rc = minifs_add(argv[2], argv[3]);
    else if (strcmp(argv[1], "extract") == 0 && argc == 5)
        rc = minifs_extract(argv[2], argv[3], argv[4]);
    else { usage(argv[0]); return EXIT_FAILURE; }

    return rc == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}