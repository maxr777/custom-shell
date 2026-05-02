/*
 * @file main.c
 * @brief Main file (unity build)
 *
 * @mainpage Custom Shell Parser
 * @brief Basic shell that can execute programs, handle pipes, and control jobs.
 *
 * Project from https://csprimer.com/courses/operating-systems/
 *
 * I thought I'd also learn doxygen alongside it.
 */

#include <assert.h>
#include <limits.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)

#include "parser.c"

#ifndef NDEBUG
#include "tests.c"
#endif

int main() {
#ifndef NDEBUG
	test_parse_args();
#endif

	{
		struct sigaction s = {};
		s.sa_handler = SIG_IGN;
		if (sigaction(SIGINT, &s, NULL)) {
			perror("sigaction()");
			return 1;
		}
	}

	while (1) {
		char cwd[PATH_MAX];
		getcwd(cwd, sizeof(cwd));
		printf("%s sh> ", cwd);

		char *line = NULL;
		size_t len = 0; // this is just how much space is allocated
		getline(&line, &len, stdin);

		if (!strcmp(line, "exit\n")) {
			return 0;
		}

		if (!check_quotes(line)) {
			fprintf(stderr, "syntax error: unclosed quotes\n");
			continue;
		}

		char **commands = parse_pipes(line);

		int arg_count = get_arg_count(line);
		char **args = parse_args(line);

		if (arg_count > 0) {
			if (!strcmp(args[0], "cd")) {
				if (arg_count == 2) {
					chdir(args[1]);
				} else {
					fprintf(stderr, "cd can only have 2 arguments\n");
				}
			}
		} else {
			continue;
		}

		int pid = fork();
		if (pid == -1) {
			perror("fork()");
			return 1;
		} else if (pid == 0) {
			{
				struct sigaction s = {};
				s.sa_handler = SIG_DFL;
				if (sigaction(SIGINT, &s, NULL)) {
					perror("sigaction()");
					_exit(1);
				}
			}
			run_pipeline(args);
			_exit(0);
		} else {
			wait(NULL);
		}

		free(args);
		free(line);
	}
}
