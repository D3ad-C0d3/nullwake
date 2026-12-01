
### The basic idea

`openat(dirfd, name, flags, mode)` opens `name` relative to `dirfd`.

- `AT_FDCWD` means “relative to the current working directory.”
- A directory file descriptor means “relative to this specific open directory.”
- `fstatat(dirfd, name, ..., AT_SYMLINK_NOFOLLOW)` is the `*at` counterpart to `lstat()`.
- `fdopendir()` can turn an opened directory descriptor into a `DIR *` for `readdir()`.



1. **Add a dry-run mode.** Print the relative paths the walker would affect; don’t open them for writing. Verify that the result is limited to a disposable test tree.

2. **Open the starting directory.** Use `open()` with `O_RDONLY | O_DIRECTORY | O_CLOEXEC`, then pass that descriptor to `walk_dir(int dirfd, ...)`.

3. **Use `fdopendir()` and `readdir()`.** `fdopendir()` takes ownership of the descriptor if it succeeds, so close it with `closedir()`; don’t also call `close()` on it.

4. **Inspect entries relative to their parent.** Use `fstatat(dirfd, name, &st, AT_SYMLINK_NOFOLLOW)` instead of building `child` and calling `lstat(child, ...)`.

5. **Open child directories with `openat()`.** Use `O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC`, then recurse using the returned descriptor. This avoids following a symlink as a child directory.

6. **Open target entries with `openat()`, then verify the opened object.** Path inspection and opening are separate operations, so an entry can change between them. After opening, use `fstat(fd, &st)` to check what I actually opened. If the intent is to operate only on regular files, check `S_ISREG(st.st_mode)` there. If other file types are intentional, decide which ones are safe to open and whether opening could block or have device-specific effects.


- **File descriptors are capabilities:** an open descriptor refers to an already-resolved object and remains usable even if its name changes.
- **Directory-relative lookup:** `openat()` resolves a name under a directory descriptor, reducing dependence on the process’s working directory and long path strings.
- **Race resistance:** descriptor-relative traversal narrows time-of-check/time-of-use races, especially when combined with `O_NOFOLLOW` and post-open `fstat()`. It doesn’t automatically make every traversal race-free.
- **Resource ownership:** every successful `open()` needs a matching `close()`; `fdopendir()` changes who owns the directory descriptor.
- **Flag semantics:** `O_TRUNC` changes a file as part of opening it; `O_NOFOLLOW` generally applies to the final path component; `O_DIRECTORY` requires a directory on Linux and many Unix systems.
- **Portability:** `openat()` and these flags are POSIX/Linux interfaces, but details vary


