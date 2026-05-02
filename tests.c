/**
 * @file tests.c
 * @brief Every test
 */

void test_parse_args() {
  fprintf(stderr, "running test_parse_args()\n");

  {
    fprintf(stderr, "test 1\n");
    char line[] = "echo foo\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "echo"));
    assert(!strcmp(args[1], "foo"));
    assert(args[2] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 2\n");
    char line[] = "foo \"\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "foo"));
    assert(!strcmp(args[1], ""));
    assert(args[2] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 3\n");
    char line[] = "  a   b     c   \n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "a"));
    assert(!strcmp(args[1], "b"));
    assert(!strcmp(args[2], "c"));
    assert(args[3] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 4\n");
    char line[] = "git commit -m \"test message\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "git"));
    assert(!strcmp(args[1], "commit"));
    assert(!strcmp(args[2], "-m"));
    assert(!strcmp(args[3], "test message"));
    assert(args[4] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 5\n");
    char line[] = "abc \"def\" \"ghi\" jkl\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "abc"));
    assert(!strcmp(args[1], "def"));
    assert(!strcmp(args[2], "ghi"));
    assert(!strcmp(args[3], "jkl"));
    assert(args[4] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 6\n");
    char line[] = "cd /abcd/a/\"a b\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "cd"));
    assert(!strcmp(args[1], "/abcd/a/\"a b\""));
    assert(args[2] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 7 - single arg\n");
    char line[] = "hello\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "hello"));
    assert(args[1] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 8 - empty quoted string alone\n");
    char line[] = "\"\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], ""));
    assert(args[1] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 9 - consecutive empty quoted strings\n");
    char line[] = "\"\"\"\"\"\" \n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], ""));
    assert(!strcmp(args[1], ""));
    assert(!strcmp(args[2], ""));
    assert(args[3] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 10 - quoted string with only spaces\n");
    char line[] = "\"   \"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "   "));
    assert(args[1] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 11 - path with slashes\n");
    char line[] = "cd /path/to/directory\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "cd"));
    assert(!strcmp(args[1], "/path/to/directory"));
    assert(args[2] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 12 - quoted path with spaces\n");
    char line[] = "cd \"/path/to/my directory\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "cd"));
    assert(!strcmp(args[1], "/path/to/my directory"));
    assert(args[2] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 13 - special characters in args\n");
    char line[] = "echo -n \"test@file.txt\"\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "echo"));
    assert(!strcmp(args[1], "-n"));
    assert(!strcmp(args[2], "test@file.txt"));
    assert(args[3] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 14 - mixed quoted and unquoted\n");
    char line[] = "grep \"error\" file.txt\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "grep"));
    assert(!strcmp(args[1], "error"));
    assert(!strcmp(args[2], "file.txt"));
    assert(args[3] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 15 - pipe tokenization\n");
    char line[] = "ls | grep .c\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "ls"));
    assert(!strcmp(args[1], "|"));
    assert(!strcmp(args[2], "grep"));
    assert(!strcmp(args[3], ".c"));
    assert(args[4] == NULL);
    free(args);
  }
  {
    fprintf(stderr, "test 16 - multiple pipes\n");
    char line[] = "cat file | grep foo | wc -l\n";
    char **args = parse_args(line);
    assert(!strcmp(args[0], "cat"));
    assert(!strcmp(args[1], "file"));
    assert(!strcmp(args[2], "|"));
    assert(!strcmp(args[3], "grep"));
    assert(!strcmp(args[4], "foo"));
    assert(!strcmp(args[5], "|"));
    assert(!strcmp(args[6], "wc"));
    assert(!strcmp(args[7], "-l"));
    assert(args[8] == NULL);
    free(args);
  }

  fprintf(stderr, "\n");
}
