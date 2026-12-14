# Summary: Strings and the String Library in C

## 1. Statically Allocated Strings

- C has no separate string type. A string is an array of `char` values that ends with the null character `'\0'`.
- Every C string is a char array, but not every char array is a C string.
- To use string functions, include `string.h`.
- Most string functions do not allocate memory. The programmer must provide the space.
- Use `%s` to print a string with `printf`.

```c
char str1[10];
char str2[10];

str1[0] = 'h';
str1[1] = 'i';
str1[2] = '\0';       // add the null terminator by hand

strcpy(str2, str1);   // copies the bytes and null terminates the copy
str2[1] = 'o';
printf("%s %s\n", str1, str2);  // prints: hi ho
```

## 2. Dynamically Allocating Strings

- Char arrays can be allocated with `malloc`.
- Always allocate one extra byte for `'\0'`. For a string of length `size`, ask for `size + 1` bytes.
- Check that `malloc` did not return `NULL`.
- Call `free` when done, then set the pointer to `NULL`.

```c
char str[64];
char *new_str = NULL;

strcpy(str, "Hello");
int size = strlen(str);                      // 5

new_str = malloc(sizeof(char) * (size + 1)); // +1 for '\0'
if (new_str == NULL) {
    printf("Error: malloc failed!  exiting.\n");
    exit(1);
}
strcpy(new_str, str);

free(new_str);
new_str = NULL;
```

### Destination memory warning

Functions like `strcpy` and `strcat` write to a destination pointer. They assume the destination has enough space. If it does not, the result is undefined. It can cause a crash or a serious security problem.

Common mistakes:

```c
// 1. Destination array is too small
char mystr[5];
strcpy(mystr, "hello world");

// 2. Destination is NULL
char *mystr = NULL;
strcpy(mystr, "try again");

// 3. Destination is a read-only string literal
char *mystr = "string literal value";
strcat(mystr, "string literals aren't writable");
```

## 3. Libraries for Strings and Characters

- `string.h` has the main string functions.
- `stdio.h` and `stdlib.h` also have some string functions.
- `ctype.h` has functions for single characters.
- Most library functions do not allocate memory and do not check that the strings are valid. Bad arguments often crash the program.
- The man page for each function says who is responsible for the memory.

### `char[]` and `char *` parameters

- Both static and dynamic char arrays can be passed to a `char *` parameter, because the array name is its base address.
- `char *` is more common than `char []` for string parameters.
- A function that returns `char *` can only be assigned to a `char *` variable. It cannot be assigned to a static array, because the array name is not a valid lvalue.

## 4. Main String Functions

### Length and copying

| Function | What it does |
|---|---|
| `strlen(s)` | Returns the number of characters, not counting `'\0'`. |
| `strcpy(dst, src)` | Copies `src` to `dst` up to the first `'\0'`. Unsafe if `src` can be longer than `dst`. |
| `strncpy(dst, src, size)` | Copies at most `size` characters. Does **not** add `'\0'` if `src` is `size` or longer, so add it yourself. |
| `strlcpy(dst, src, size)` | Copies at most `size - 1` characters and **always** adds `'\0'`. Safer than `strncpy`. |

```c
strncpy(d_str, str, 5);
d_str[5] = '\0';        // needed with strncpy

strlcpy(d_str, str, 6); // adds '\0' by itself
```

`strlcpy` was added to GNU C library version 2.38. It is not on every system yet. The book recommends it when it is available.

### Comparing

- Do not use `==` to compare strings. It only compares the base addresses.
- Use `strcmp` or `strncmp`.

| Function | Result |
|---|---|
| `strcmp(s1, s2)` | `0` if equal, `< 0` if `s1 < s2`, `> 0` if `s1 > s2`. |
| `strncmp(s1, s2, n)` | Same, but compares at most `n` characters. |

`strcmp` uses ASCII values. This can give surprising results. For example, `'a'` is larger than `'Z'`, so `strcmp("aaa", "Zoo")` is positive.

### Joining and searching

| Function | What it does |
|---|---|
| `strcat(dst, src)` | Appends `src` to the end of `dst`. |
| `strncat(dst, src, size)` | Appends at most `size` characters from `src`. Adds `'\0'`. |
| `strstr(string, substr)` | Returns a pointer to the first match of `substr`, or `NULL`. |
| `strchr(s, c)` | Returns a pointer to the first match of character `c`, or `NULL`. |

The caller must make sure `dst` has enough space for `strcat` and `strncat`.

`strstr` and `strchr` return a pointer into the original string. When you print that pointer with `%s`, you see the rest of the string from that point.

```c
strcpy(str, "Zebra fish");
strcat(str, " stripes");
ptr = strstr(str, "trip");   // ptr points to "tripes"
ptr = strchr(str, 'e');      // ptr points to "ebra fish stripes"
```

### Splitting into tokens

- `strtok(str, delim)` and the reentrant `strtok_r(str, delim, saveptr)` split a string into tokens.
- A token is a group of characters separated by delimiter characters.
- The first call passes the string. Later calls pass `NULL` to get the next token.
- `strtok` changes the original string, so the string must be writable.

```c
char *whitespace = " \t\f\r\v\n";
token = strtok(line, whitespace);      // first token
while (token != NULL) {
    printf("Next token is %s\n", token);
    token = strtok(NULL, whitespace);  // next token
}
```

### Printing into a string

`sprintf(s, format, ...)` works like `printf`, but it writes the result into a string.

```c
char str[64];
sprintf(str, "%s is %d years old and in grade %d", "Henry", 12, 7);
// str is "Henry is 12 years old and in grade 7"
```

## 5. Single Character Functions (`ctype.h`)

These return non-zero for true and `0` for false:

- `islower`, `isupper`, `isalpha`, `isdigit`, `isalnum`, `ispunct`, `isspace`

These change case:

- `tolower(ch)` and `toupper(ch)`

```c
for (i = 0; i < len; i++) {
    if (isupper(str[i])) {
        str[i] = tolower(str[i]);
    } else if (isdigit(str[i])) {
        str[i] = 'X';
    }
}
```

## 6. Converting Strings to Numbers (`stdlib.h`)

- `atoi(const char *nptr)` converts a string to an `int`.
- `atof(const char *nptr)` converts a string to a `double`.

```c
printf("%d %g\n", atoi("1234"), atof("4.56"));  // prints: 1234 4.56
```

## Key Points to Remember

1. A C string is a `char` array that ends with `'\0'`.
2. Always allocate `length + 1` bytes for a dynamic string.
3. String functions do not check memory. You must make sure the destination is big enough.
4. Prefer `strlcpy` when available. With `strncpy`, add `'\0'` yourself.
5. Compare strings with `strcmp`, never with `==`.
6. Check `malloc` for `NULL`, and `free` the memory when done.
7. Use the man pages (for example, `man strcpy`) for details.
