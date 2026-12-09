#include "noctsh_builtins.h"

#include "noctsh_option.h"
#include "noctsh_string.h"
#include "noctsh_vector.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <dirent.h>

int stringsort(const void *a, const void *b) {
  const noctsh_string_t s1 = *(const noctsh_string_t *)a;
  const noctsh_string_t s2 = *(const noctsh_string_t *)b;

  return strcmp(noctsh_string_c_str(&s1), noctsh_string_c_str(&s2));
}

int dir_impl(noctsh_vector_t args) {
  char *path = NULL;

  if (noctsh_vector_len(args) == 2) {
    path = noctsh_string_c_str(NOCTSH_OPTION_UNWRAP(
        noctsh_vector_get(&args, noctsh_string_t, 1), noctsh_string_t));
  }

  DIR *dir = opendir(path ?: ".");

  if (dir == NULL) {
    fprintf(stderr, "opendir failed: %s\n", strerror(errno));
    return 1;
  }

  noctsh_vector_t dirnames = {};

  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) {
    noctsh_vector_push(&dirnames, noctsh_string_t,
                       NOCTSH_STRING(entry->d_name));
  }

  qsort(dirnames._m_buffer, dirnames._m_length, sizeof(noctsh_string_t),
        stringsort);

  noctsh_vector_iter(&dirnames, noctsh_string_t) {
    printf("%s\n", noctsh_string_c_str(__iter.__element));
  }

  closedir(dir);

  noctsh_vector_free(&dirnames);

  return 0;
}

NOCTSH_INTERNAL_BUILTIN(dir, dir_impl);
