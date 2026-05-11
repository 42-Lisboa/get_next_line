*This project has been created as part of the 42 curriculum by jcosta-a*

# get_next_line
![Language](https://img.shields.io/badge/Language-C-blue)
![Norm](https://img.shields.io/badge/Norm-42-black)
![Grade](https://img.shields.io/badge/Grade-100%2F100-brightgreen)

This repository contains my implementation of **get_next_line**, a project from the 42 common core curriculum at **42 Lisboa**, completed in 2026.

---

<details open>
<summary><h2 id="summary">Summary</h2></summary>

| <a href="#description">Description</a> | <a href="#tech-stack--rules">Tech Stack & Rules</a> | <a href="#function-reference">Function Reference</a> | <a href="#instructions">Instructions</a> | <a href="#resources">Resources</a>

</details>

---

<details open>
<summary><h2 id="description">Description</h2></summary>

**get_next_line** is a function that reads and returns one line at a time from a file descriptor, including the terminating newline character `\n` when present. Repeated calls to the function allow the caller to iterate through an entire file line by line, until `NULL` is returned — either at end of file or on error.

The project's core challenge is managing persistent state across multiple calls without global variables, using a single `static` pointer to accumulate data between reads.

### Algorithm & Design Choices

The implementation is split across three internal helper functions, each with a single, clear responsibility.

#### 🔍`read2store`
handles all interaction with the file descriptor. It reads from `fd` in chunks of `BUFFER_SIZE` bytes, appending each chunk to a growing `storage` string until a newline character is found or the file ends.

#### ⭐`extract2line`
receives the current static variable `storage` and returns a newly allocated string containing exactly one line — including the `\n` if present. If no newline character exists, it extracts whatever remains, handling the last line of files that do not end with a newline.

#### 🔃`up2store`
advances `storage` past the extracted line, freeing the old buffer and returning only the leftover content for the next call. If nothing remains, it returns `NULL`, cleanly resetting state.

**Key behaviours:**

| Scenario | Behaviour |
| :--- | :--- |
| Line ending with `\n` | Returns line including `\n` |
| Last line without `\n` | Returns line without `\n` |
| Empty file | Returns `NULL` |
| Read error | Frees all memory, returns `NULL` |
| Invalid `fd` or `BUFFER_SIZE` | Returns `NULL` immediately |

The `static` variable in `get_next_line` persists between calls, carrying unconsumed data forward. It is explicitly set to `NULL` whenever all content has been consumed or an error occurs, ensuring no memory is leaked across calls.

<sub>*[back to summary](#summary)*</sub>
</details>

---

<details open>
<summary><h2 id="tech-stack--rules">Tech Stack & Rules</h2></summary>

* **Language:** C
* **Compiler:** `cc` with `-Wall -Wextra -Werror` flags
* **Standard:** All files must follow the **42 Norm**
* **Header:** Every `.c` file includes the mandatory 42 header
* **Authorized Functions:** `malloc`, `free`, `read`, `open`, `close`
* **No global variables allowed**
* **`BUFFER_SIZE` can be also defined at compile time via `-D` flag**

</details>

---

<details open>
<summary><h2 id="function-reference">Function Reference</h2></summary>

### get_next_line

| Function | Prototype | Description |
| :--- | :--- | :--- |
| `get_next_line` | `char *get_next_line(int fd)` | Reads from `fd` and returns the next line. Returns `NULL` at EOF or on error. The caller is responsible for freeing the returned string. |

### Internal Helpers

| Function | Prototype | Description |
| :--- | :--- | :--- |
| `read2store` | `char *read2store(char *storage, int fd)` | Reads from `fd` in `BUFFER_SIZE` chunks, appending to `storage` until a newline is found or EOF is reached. |
| `extract2line` | `char *extract2line(char *storage)` | Extracts and returns the first line from `storage`, including `\n` if present. |
| `up2store` | `char *up2store(char *storage, char *line)` | Advances `storage` past the extracted line and returns the remainder, or `NULL` if nothing is left. |

### Utility Functions <sub>(`get_next_line_utils.c`)</sub>

| Function | Prototype | Description |
| :--- | :--- | :--- |
| `ft_strlen` | `size_t ft_strlen(const char *str)` | Returns the length of a string. |
| `ft_strchr` | `char *ft_strchr(const char *s, int c)` | Locates the first occurrence of `c` in `s`. |
| `ft_strdup` | `char *ft_strdup(const char *s)` | Returns a newly allocated copy of `s`. |
| `ft_strjoin` | `char *ft_strjoin(char const *s1, char const *s2)` | Returns a newly allocated string that is the concatenation of `s1` and `s2`. |
| `ft_substr` | `char *ft_substr(char const *s, unsigned int start, size_t len)` | Returns a newly allocated substring of `s` starting at `start` with at most `len` characters. |

<sub>*[back to summary](#summary)*</sub>
</details>

---

<details open>
<summary><h2 id="instructions">Instructions</h2></summary>

### Compilation

Clone the repository:

```bash
git clone https://gitlab.com/ja-de_42-lisboa/1-common-core/get_next_line
cd get_next_line
```

Compile with a chosen `BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl
./gnl
```

> `BUFFER_SIZE` controls how many bytes are read per `read()` call. Test with extreme values like `1` or `10000` to stress-test the implementation.

### Usage Example

Source main code:
```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
    int		fd;
    char	*line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (printf("Error: could not open file\n"), 1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

Create a test file:
```bash
echo -e "Hello, World!\nThis is line 2\nNo newline at end" > test.txt
```

Expected output:
```bash
Hello, World!
This is line 2
No newline at end
```

<sub>*[back to summary](#summary)*</sub>
</details>

---

<details open>
<summary><h2 id="resources">Resources</h2></summary>

### Documentation & References

- [**man7.org — Linux man pages**](https://man7.org/linux/man-pages/) — Manual pages for `read`, `open`, `close`, and `malloc` (e.g. `man 2 read`, `man 2 open`).
- [**42 Norm — norminette**](https://github.com/42School/norminette) — The official 42 coding style enforcer. Every file must pass norminette before submission.


### Video Tutorials & Foundations
 
| Video | Topic |
| :--- | :--- |
| [Variáveis Globais Estáticas em Linguagem C e C++ — Judson Santiago](https://youtu.be/zPy12AKhYIg?si=u72MjM3gAemW0Zv9) | Understanding static global variables in C — key to grasping the difference of using a static global or local variable in GNL. |
| [Variáveis Locais Estáticas na Linguagem C e C++ — Judson Santiago](https://youtu.be/ji1dq8cklyU?si=vh4MAKJR2rZQDjEn) | Deep dive into static local variables in C — the exact mechanism behind GNL's persistent `storage` pointer. |

### AI Usage

AI was used during this project for the following purposes:

- **Concept clarification:** understanding edge cases such as files without a trailing newline, empty files, and correct memory management across multiple calls.
- **Code review:** verifying that memory is correctly freed in all error paths and that the static variable is properly reset.
- **README writing:** Drafting and structuring this README document.

AI was **not** used to generate or write any C source code submitted as part of this project.

<sub>*[back to summary](#summary)*</sub>
</details>

---

Developed by [Jonathan Alves](https://gitlab.com/ja-de_42-lisboa) — 42 Lisboa, 2026