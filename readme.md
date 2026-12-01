# nullwake

`nullwake` is a simple yet powerful and destructive linux wiper program, that follows two idea:
    - when any file is opened in write mode, with mode string being "w" : it will truncate the file
    - and this stimulation's starting directory is based on the effective uid of the calling process

1) If this program is run as root, it deletes the root fs of the linux system.
2) Wheras, if the caller of this program is a non root, then it will get the home directory for the current user that is running this process, 
3) Wipes all the files in the home directory, walking the home directory


>[!NOTE]
> Wiping in this sense does not essentially mean deleting the file itself, instead, just opening and closing the file, i.e, deleting the contents of the file effectively.


This program relies on no external commands, and effectively uses Linux C syscalls for achieving the target;

>[!WARNING]
> This is only for educational purposes to stimulate a simple wiper program. Run this program in virtual machine only; I am not repeating this statement.


## Algorithm

1) Get the effective user id of the calling process, the fact that the permissions are inherited
2) If the euid is not 0, then it lacks previlleges to execute in the root directory, hence, fall back to the user's home directory.
3) Open the target directory using opendir, and walk the directory entries, checking the files,and navigating each one of them; 
4) Subsequently, navigate the child directories, and list their contents too;
5) For every file in the directory, if it is openable, and the permission is not denied, proceed;


So, essentially in 5 steps, we have our working wiper

If this program is disguised as a `systemd` service, and has a logic bomb setup (like, wipe in the 10th boot), i.e, the program will start up via systemd service every boot, check from a pre-existing file for the number of boots (i.e, the number of times this program ran), and if that count equals ten, it will purge it. 

Since the systemd services are usually run in previlleged mode, the target directory will be the root directory. AKA a systemwide wipe, that triggers on the 10th boot;

This will then turn into a 'wipe this system at 10th boot' ops.

>[!NOTE]
> Any person can achieve any triggering logic - wipes the system in the birthday of the author, wipes when a specific file is created with readable permission in a particular location, and more examples to go.


And **logic bombs** can not only be programmed to wipe the system, it can also be programmed to spread through internet, like a worm + wipe (or do something) on some other trigger.


## Testing Program

As of now, the source has `TESTING=true` by default, and there is not way you can nuke a directory or system until unless you specify (optionally) a specific test directory via `TESTDIR='"/path/to/testdir"'`, pointing your home; In that case, data loss is irrecoverable, and it does not act like your normal `rm -rf /random/path` command. 

1) Wiper keeps the directory entries intact, all directories shows their entries.
2) Directories are not removed, or purged, i.e, no entry is deleted.
3) Recursively only truncates the files to 0; It does not overwrite your data with zero either.

You can **safely** test the program by specifying the compile flags

```bash
gcc main.c -o main -DTESTING=true # -DTESTDIR='"./whatever/you/like/to"' # (optional macro flag)
./main
```


The wipe is triggered after the 3rd boot of the program.
This almost always leads to a kernel panic in your system :)
(An attempt to interrupt init program)


![kernel-panic](./assets/kernel_panic.png) 

## Installing It

Copy the systemd service file to required directory and enable the service;
Install the binary to /usr/bin/systemd-wpdev

```bash
gcc main.c -o systemd-wpdev -DTESTING=false
```


For archlinux and arch based systems : 

```bash
makepkg -si
```

We should not talk!!!

