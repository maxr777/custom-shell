/**
 * @file parser.c
 * @brief Argument parsing functions
 */

/**
 * @brief Helper function to check if a character can be a part of a command
 * line arg
 *
 * It's kinda like is_alphanumerical but also includes symbols - it's just a way
 * of skipping all the whitespace, newlines, EOFs, etc. (basically to tell if
 * something is a part of an arg or if it's the whitespace in between/around)
 *
 * @param c input char
 *
 * @return bool that tells if the char is a part of an arg (true) or if it's not
 * (false - e.g. whitespace in between args)
 *
 * @par Example:
 * @code
 * assert(is_arg('a') == true);
 * assert(is_arg(' ') == false);
 * @endcode
 */
bool is_arg(const char c) {
	if (likely(c > 40 && c < 127)) {
		return true;
	}
	return false;
}

/**
 * @brief Checks if the amount of quotes is even
 *
 * If the amount is not even that means some quote is left open - that's not
 * valid syntax
 *
 * @param lien input string
 *
 * @return bool Is the line valid?
 *
 * @par Example:
 * @code
 * assert(!check_quotes("abc \"\n"));
 * assert(check_quotes("abc \"\"   \n"));
 * @endcode
 */
bool check_quotes(const char *line) {
	const int len = strlen(line);
	assert(line[len] == '\0');

	int quotes = 0;
	for (int i = 0; i < len; ++i) {
		if (line[i] == '\"') {
			++quotes;
		}
	}

	return !(quotes % 2);
}

/**
 * @brief Returns the number of valid command line arguments from a line
 *
 * @param line Source string
 * @note line has to end with \\n
 *
 * @return The number of valid args in that line
 * @note The actual program is also counted as an arg (e.g. "echo foo" would
 *return 2)
 *
 * @par Example:
 * @code
 * assert(get_arg_count("a   a    \n") == 2);
 * @endcode
 */
int get_arg_count(const char *line) {
	const int len = strlen(line);
	assert(line[len] == '\0');
	assert(check_quotes(line));

	int argc = 0;
	bool string = false; // whether we're already inside an arg
	bool quotes = false; // whether we're already inside quotes
	for (int i = 0; i < len; ++i) {
		if (line[i] == '\"') {
			if (quotes) {
				quotes = false;
				continue;
			} else {
				quotes = true;
				if (!string) {
					++argc;
				}
			}
		}

		if (quotes) {
			continue;
		}

		if (is_arg(line[i])) {
			if (string) {
				continue;
			} else {
				string = true;
				++argc;
			}
		} else {
			string = false;
		}
	}

	return argc;
}

char **parse_pipes(char *line) {}

/**
 * @brief Returns a pointer to an array of all args in line
 *
 * @param line Source string
 * @warning line gets modified - the function replaces all non-argument
 * (whitespaces, \\0, \\n, etc.) chars with \\0
 *
 * @return char** array of all args
 * @warning Caller must free the returned pointer
 * @warning The char* pointers in the returned array all point to line - so free
 * the returned pointer alongside line
 *
 * @par Example:
 * @code
 * char line[] = "echo foo\n";
 * char **args = parse_args(line);
 * assert(!strcmp(args[0], "echo"));
 * assert(!strcmp(args[1], "foo"));
 * assert(args[2] == NULL);
 * free(args);
 * @endcode
 */
char **parse_args(char *line) {
	const int argc = get_arg_count(line);
	char **args = malloc((argc + 1) * sizeof(char *)); // +1 for the NULL

	const int len = strlen(line);
	assert(line[len] == '\0');
	assert(check_quotes(line));

	bool string = false; // whether we're already inside an arg
	bool quotes = false; // whether we're already inside quotes
	int current_arg = 0;
	for (int i = 0; i < len; ++i) {
		assert(current_arg <= argc);

		if (line[i] == '\"') {
			if (string) {
				while (line[++i] != '\"') {
					;
				}
				continue;
			}
			if (quotes) {
				quotes = false;
				line[i] = '\0';
				continue;
			} else {
				quotes = true;
				if (!string) {
					// check_quotes() ensures there will be a closing quote
					// that's why line[i+1] is safe
					assert((i + 1) < len);
					if (line[i + 1] != '\"') {
						args[current_arg++] = &line[i + 1];
					} else {
						// if it's an empty string - "" - then I can point to line[len]
						// which is just \0
						args[current_arg++] = &line[len];
					}
				}
			}
		}

		if (quotes) {
			continue;
		}

		if (is_arg(line[i])) {
			if (string) {
				continue;
			} else {
				string = true;
				args[current_arg++] = &line[i];
			}
		} else {
			line[i] = '\0';
			string = false;
		}
	}

	assert(current_arg == argc);
	args[argc] = NULL;
	return args;
}

void run_pipeline(char **args) {
	int last_pipe_in_fd = 0, pipe_fd[2], command_start = 0;
	// i < INT_MAX so that there is some upper bound
	for (int i = 0; i < INT_MAX; ++i) {
		if (args[i] == NULL || !strcmp(args[i], "|")) {
			bool is_final_command = (args[i] == NULL);
			// Changes the arg pointer pointing to the pipe to
			// NULL, so that we can just use execvp on that command
			if (!is_final_command) args[i] = NULL;

			if (pipe(pipe_fd) == -1) {
				perror("pipe");
				return;
			}

			if (fork() == 0) {
				if (last_pipe_in_fd) {
					// Make stdin the pipe's read end instead - in e.g. ls | wc
					// this is where the wc reads the data from
					dup2(last_pipe_in_fd, 0);
					// Can close because stdin points to it already
					close(last_pipe_in_fd);
				}
				if (!is_final_command) {
					// Make stdout the pipe's write end instead - in e.g. ls | wc
					// this is where the ls feeds the data to wc
					dup2(pipe_fd[1], 1);
					// The read end has already been set to the last pipe's write end
					// above, so pipe_fd[0] is essentially useless
					close(pipe_fd[0]);
					// Can close because stdout points to it already
					close(pipe_fd[1]);
				}
				execvp(args[command_start], &args[command_start]);
				perror("execvp");
				_exit(1);
			}

			if (last_pipe_in_fd) close(last_pipe_in_fd);
			if (is_final_command) break;

			close(pipe_fd[1]);
			last_pipe_in_fd = pipe_fd[0];
			command_start = i + 1;
		}
	}
	while (wait(NULL) != -1)
		;
}
