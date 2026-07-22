#include "kernel/fs.h"
#include "kernel/param.h"
#include "kernel/stat.h"
#include "kernel/types.h"
#include "user/user.h"

char *filename(char *path) {
  char *p;

  for (p = path + strlen(path); p >= path && *p != '/'; p--)
    ;
  return p + 1;
}


void runexec(char *cmd, char **cmdargs, int cmdargc, char *file) {
  char *argv[MAXARG];
  if (cmdargc + 2 > MAXARG) {  // + found file_name + terminating NULL fit in MAXARG
    fprintf(2, "find: too many arguments\n");
    return;
  }

  for (int i = 0; i < cmdargc; i++)
    argv[i] = cmdargs[i];

  argv[cmdargc] = file;  // found file_name
  argv[cmdargc + 1] = 0; // terminating NULL fit in MAXARG

  int pid = fork();

  if (pid < 0) {
    fprintf(2, "find: fork failed\n");
    return;
  }

  if (pid == 0) {
    exec(cmd, argv);
    fprintf(2, "find: exec %s failed\n", cmd);
    exit(1);
  }

  wait(0);
}

void find(char *path, char *target, char *cmd, char **cmdargs, int cmdargc) {
  char full_path[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if ((fd = open(path, 0)) < 0) {
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch (st.type) {
  case T_FILE:
    if (strcmp(filename(path), target) == 0) {
      if (cmd)
        runexec(cmd, cmdargs, cmdargc, path);
      else
        printf("%s\n", path);
    }
    break;

  case T_DIR:
    if (strlen(path) + 1 + DIRSIZ + 1 > sizeof(full_path)) {
      fprintf(2, "find: path too long\n");
      break;
    }

    strcpy(full_path, path);
    p = full_path + strlen(full_path);
    *p++ = '/';

    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
      if (de.inum == 0)
        continue;

      if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
        continue;

      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;

      find(full_path, target, cmd, cmdargs, cmdargc);
    }
    break;
  }

  close(fd);
}

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(2, "usage: find path name [-exec cmd args...]\n");
    exit(1);
  }

  if (argc == 3) {
    find(argv[1], argv[2], 0, 0, 0);
    exit(0);
  }

  if (strcmp(argv[3], "-exec") != 0 || argc < 5) {
    fprintf(2, "usage: find path name [-exec cmd args...]\n");
    exit(1);
  }

  // argv[0] = "find"
  // argv[1] = "."
  // argv[2] = "wc"
  // argv[3] = "-exec"
  // argv[4] = "echo" <- command start here
  // argv[5] = "hi"

  find(argv[1], argv[2], argv[4],
       &argv[4],  // cmdargs = aress to argv[4]
       argc - 4); // cmdargc = 6 - 4 = 2

  exit(0);
}
