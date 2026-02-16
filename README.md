# COMMANDS TO RUN MAKEFILE

- Make ( this will link and complile and target ( shell.c)).
- Make run ( Run the executables with this command).
- Make clean ( clean up everything you have created eg., .o .exe)

![Make file demo](image.png)

# Shell.c Implementation & Usage

## HOW TO RUN shell.c 

gcc -o shell shell.c
./shell

## custom shell with custom prompt

- Shell will be open with a smiley face prompt :)
- In case of any error it will chnage to :( sad emoji for better UX. ( found this in a YT TUT.)
- shell accepts built-in commands like [ls, cd, help, exit]

![Shell intraction Preview](image-1.png)

- ls command : list all files and folders in current directory
- cd : change directory [PATH]
- help : provides a list of valid command
- exit : exit from the terminal [sayonara!]

## Execution of custom C files

- usage of fork, exec, wait system calls for execution of custom c programs.
- custom c program's executable can be called using shell along with arguments ( ./fact 5 )

### USAGE 

./program <arguments>

![exec of custom c files](image-2.png)

## Input redirection

- keep the input saved in an input.txt file and call it with redirection "<"

### USAGE

./<program> < input.txt

![Input redirection](image-3.png)

## Output redirection

- call command with redirection "> <target.txt>"

### USAGE

./<program> <args> > output.txt

![Output redirection command](image-4.png)

![output.txt](image-5.png)

## VISUALIZATION of process tree

Prints after every command for visualization of where the user currently is.

- Child process ID
- Parent process ID 
- Current working ID 

![alt text](image-6.png)