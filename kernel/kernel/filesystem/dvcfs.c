/* DVCFS Implementation */
#include <kernel/filesystem/dvcfs.h>
#include <kernel/filesystem/vfs.h>
#include <kernel/kdelog.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define DVCFS_MAX_DEVICES 32

typedef struct dvcfs_device {
    char name[32];
    vfs_file_ops_t *ops;
    void *data;
    int used;
} dvcfs_device_t;

static dvcfs_device_t devices[DVCFS_MAX_DEVICES];

// Standard device operations

// /dev/null operations
size_t null_read(vfs_filesystem_t *fs, void *data, void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)buf; (void)size; (void)offset;
    return 0; // EOF
}

size_t null_write(vfs_filesystem_t *fs, void *data, const void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)buf; (void)offset;
    return size; // pretend to write all
}

int null_close(vfs_filesystem_t *fs, void *data) {
    (void)fs; (void)data;
    return 0;
}

static vfs_file_ops_t null_ops = {
    .read = null_read,
    .write = null_write,
    .close = null_close
};

// /dev/zero operations
size_t zero_read(vfs_filesystem_t *fs, void *data, void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)offset;
    memset(buf, 0, size);
    return size;
}

size_t zero_write(vfs_filesystem_t *fs, void *data, const void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)buf; (void)offset;
    return size; // pretend to write all
}

int zero_close(vfs_filesystem_t *fs, void *data) {
    (void)fs; (void)data;
    return 0;
}

static vfs_file_ops_t zero_ops = {
    .read = zero_read,
    .write = zero_write,
    .close = zero_close
};

// /dev/random operations (simple pseudo-random)
static unsigned int random_seed = 12345;

size_t random_read(vfs_filesystem_t *fs, void *data, void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)offset;
    unsigned char *bytes = (unsigned char *)buf;
    for (size_t i = 0; i < size; i++) {
        random_seed = random_seed * 1103515245 + 12345;
        bytes[i] = (unsigned char)(random_seed >> 16);
    }
    return size;
}

size_t random_write(vfs_filesystem_t *fs, void *data, const void *buf, size_t size, size_t *offset) {
    (void)fs; (void)data; (void)buf; (void)offset;
    return size; // pretend to write
}

int random_close(vfs_filesystem_t *fs, void *data) {
    (void)fs; (void)data;
    return 0;
}

static vfs_file_ops_t random_ops = {
    .read = random_read,
    .write = random_write,
    .close = random_close
};

// Initialize DVCFS
void dvcfs_init() {
    dlg_log("dvcfs_init\n");
    for (int i = 0; i < DVCFS_MAX_DEVICES; i++) {
        devices[i].used = 0;
    }

    // Register standard devices
    dvcfs_regdvc("null", &null_ops, NULL);
    dvcfs_regdvc("zero", &zero_ops, NULL);
    dvcfs_regdvc("random", &random_ops, NULL);
}

// Create VFS nodes for registered devices under the given root
void dvcfs_create_nodes(vfs_node_t *root) {
    dlg_log("dvcfs_create_nodes\n");
    if (!root) return;

    for (int i = 0; i < DVCFS_MAX_DEVICES; i++) {
        if (devices[i].used) {
            // Check if a node with this name already exists
            int exists = 0;
            vfs_node_t *child = root->children;
            while (child) {
                if (strcmp(child->name, devices[i].name) == 0) {
                    exists = 1;
                    break;
                }
                child = child->next;
            }
            if (exists) continue; // Skip if already exists

            // Create new node
            vfs_node_t *node = malloc(sizeof(vfs_node_t));
            if (node) {
                strncpy(node->name, devices[i].name, sizeof(node->name) - 1);
                node->name[sizeof(node->name) - 1] = '\0';
                node->type = VFS_TYPE_FILE;
                node->fs = root->fs; // same fs
                node->fs_data = NULL;
                node->fs_fd = (void*)(uintptr_t)i; // device index
                node->parent = root;
                node->children = NULL;
                node->next = NULL;

                // Append to the end of the children list
                if (!root->children) {
                    root->children = node;
                } else {
                    vfs_node_t *last = root->children;
                    while (last->next) last = last->next;
                    last->next = node;
                }
            }
        }
    }
}

// Register a device
int dvcfs_regdvc(const char *dvc_name, vfs_file_ops_t *ops, void *data) {
    dlg_log("dvcfs_regdvc\n");
    if (!dvc_name || !ops) return -1;

    for (int i = 0; i < DVCFS_MAX_DEVICES; i++) {
        if (!devices[i].used) {
            strncpy(devices[i].name, dvc_name, sizeof(devices[i].name) - 1);
            devices[i].name[sizeof(devices[i].name) - 1] = '\0';
            devices[i].ops = ops;
            devices[i].data = data;
            devices[i].used = 1;
            return 0;
        }
    }
    return -1; // no space
}

int dvcfs_unregdvc(const char *dvc_name) {
    dlg_log("dvcfs_unregdvc\n");
    if (!dvc_name) return -1;

    for (int i = 0; i < DVCFS_MAX_DEVICES; i++) {
        if (devices[i].used && strcmp(devices[i].name, dvc_name) == 0) {
            devices[i].used = 0;
            return 0;
        }
    }
    return -1; // not found
}

// Find device by name
static dvcfs_device_t *find_device(const char *name) {
    for (int i = 0; i < DVCFS_MAX_DEVICES; i++) {
        if (devices[i].used && strcmp(devices[i].name, name) == 0) {
            return &devices[i];
        }
    }
    return NULL;
}

// DVCFS operations

int dvcfs_create(vfs_filesystem_t *fs, const char *path) {
    (void)fs;
    (void)path;
    // Device files are not created by users
    return -1;
}

int dvcfs_open(vfs_filesystem_t *fs, const char *path) {
    dlg_log("dvcfs_open\n");
    (void)fs;
    if (!path) return -1;

    // Remove leading /
    if (path[0] == '/') path++;

    dvcfs_device_t *dev = find_device(path);
    if (!dev) return -1;

    // For devices, return the device index as fd
    return (int)(dev - devices);
}

size_t dvcfs_read(vfs_filesystem_t *fs, void *fd, void *buf, size_t size, size_t *offset) {
    dlg_log("dvcfs_read\n");
    (void)fs;
    int idx = (int)(uintptr_t)fd;
    if (idx < 0 || idx >= DVCFS_MAX_DEVICES || !devices[idx].used) return 0;

    dvcfs_device_t *dev = &devices[idx];
    if (!dev->ops->read) return 0;

    // Delegate to device read, but pass device's data
    return dev->ops->read(fs, dev->data, buf, size, offset);
}

size_t dvcfs_write(vfs_filesystem_t *fs, void *fd, const void *buf, size_t size, size_t *offset) {
    dlg_log("dvcfs_write\n");
    (void)fs;
    int idx = (int)(uintptr_t)fd;
    if (idx < 0 || idx >= DVCFS_MAX_DEVICES || !devices[idx].used) return 0;

    dvcfs_device_t *dev = &devices[idx];
    if (!dev->ops->write) return 0;

    return dev->ops->write(fs, dev->data, buf, size, offset);
}

int dvcfs_close(vfs_filesystem_t *fs, void *fd) {
    dlg_log("dvcfs_close\n");
    (void)fs;
    int idx = (int)(uintptr_t)fd;
    if (idx < 0 || idx >= DVCFS_MAX_DEVICES || !devices[idx].used) return -1;

    dvcfs_device_t *dev = &devices[idx];
    if (!dev->ops->close) return 0;

    return dev->ops->close(fs, dev->data);
}

int dvcfs_unlink(vfs_filesystem_t *fs, const char *path) {
    (void)fs;
    (void)path;
    // Device files are not unlinked
    return -1;
}

int dvcfs_mkdir(vfs_filesystem_t *fs, const char *path) {
    (void)fs;
    (void)path;
    // No directories in DVCFS
    return -1;
}

int dvcfs_rmdir(vfs_filesystem_t *fs, const char *path) {
    (void)fs;
    (void)path;
    // No directories
    return -1;
}

int dvcfs_stat(vfs_filesystem_t *fs, const char *path, vfs_stat_t *st) {
    dlg_log("dvcfs_stat\n");
    (void)fs;
    if (!path || !st) return -1;

    if (path[0] == '/') path++;

    dvcfs_device_t *dev = find_device(path);
    if (!dev) return -1;

    st->type = VFS_TYPE_FILE; // devices are files
    st->size = 0; // devices don't have size
    return 0;
}