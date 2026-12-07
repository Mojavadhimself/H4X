
#include "user.h"
#include "theme.h"

#define TREE_MAX_DEPTH 6
#define TREE_PREFIX_SIZE 128

static int append_text(char *dst, int cap, const char *src) {
  int n = ustrlen(dst);
  int i = 0;

  while (src[i] && n < cap - 1) {
    dst[n++] = src[i++];
  }

  dst[n] = 0;
  return src[i] ? -1 : 0;
}

static int make_child_path(char *dst, int cap,
                           const char *parent, const char *name) {
  dst[0] = 0;

  if (append_text(dst, cap, parent) < 0)
    return -1;

  int n = ustrlen(dst);

  if (n > 0 && dst[n - 1] != '/') {
    if (append_text(dst, cap, "/") < 0)
      return -1;
  }

  return append_text(dst, cap, name);
}

static void tree_walk(const char *path, const char *prefix, int depth) {
  int fd = open(path, O_RDONLY);

  if (fd < 0) {
    uprintf("%s[cannot open directory]\n", prefix);
    return;
  }

  char name[MAX_NAME];
  int type = 0;
  int inum = 0;

  while (readdir(fd, name, sizeof(name), &type, &inum) > 0) {
    if (!ustrcmp(name, ".") || !ustrcmp(name, ".."))
      continue;

    uprintf("%s|-- ", prefix);

    if (type == FS_DIR)
      uprintf(X4AGE_CYAN "%s/" X4AGE_RESET "\n", name);
    else
      uprintf(X4AGE_WHITE "%s" X4AGE_RESET "\n", name);

    if (type == FS_DIR) {
      if (depth >= TREE_MAX_DEPTH) {
        uprintf("%s    ... (depth limit)\n", prefix);
        continue;
      }

      char child_path[MAX_PATH];
      char next_prefix[TREE_PREFIX_SIZE];

      if (make_child_path(child_path, sizeof(child_path),
                          path, name) < 0) {
        uprintf("%s    [path too long]\n", prefix);
        continue;
      }

      next_prefix[0] = 0;

      if (append_text(next_prefix, sizeof(next_prefix), prefix) < 0 ||
          append_text(next_prefix, sizeof(next_prefix), "|   ") < 0) {
        continue;
      }

      tree_walk(child_path, next_prefix, depth + 1);
    }
  }

  close(fd);
}

int cmd_tree(const char *path) {
  const char *target = path && path[0] ? path : ".";

  uputs("\n");
  uprintf(X4AGE_PURPLE "  X4AGE FILE TREE\n" X4AGE_RESET);
  uprintf(X4AGE_GRAY "  %s\n" X4AGE_RESET, target);

  tree_walk(target, "  ", 0);

  uputs("\n");
  return 0;
}
