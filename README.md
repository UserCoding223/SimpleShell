SimpleShell

This is SimpleShell, a Unix system terminal built on top of the lenguage C.

Let's start by explaining how exactly does a terminal work.

A terminal works in the following way:
- Read the users input from the terminal
- Tokenize his input
- Execute the tokens.

This is the main idea behind a Shell, first we read, then we tokenize finally we execute all.

But let's dive deeper than this general idea and see how SimpleShell was builded.

Let's analyze what the function leerlinea() does exactly. So we start by setting a position variable. We will see why later on. Second we set a buffer_size exactly to 1024 for the initial size. So the magic starts here, we set a variable called c and call the function getchar(), we check if the function is on EOF and 0 to free the memory allocated and prevent any malfunction with the Shell, but if it EOF or \n we simple save that to our buffer on the certain positicion replacing \n to \0. After that I built a dynamic buffer function to reallocate memory.

After this we got the tokenizar() function, this is the second core of the program. We set a position and buffer_size variables, alloacting memory to store the tokens, we use the function strtok, really good function for this specific case, passing in the variable and setting the delimiters in this case \t, \r, \n, \a. And we also got a reallocate memory function.

And the most important one the lanzar() function, lets first understand all the basic.

A shell is not completely built off from absolutely scratch, maybe if someone is crazy enough. But many shells use the system programs such as "ls", "sort", these are external programs from the OS. In my case Unix system. So please don't try to run this from a Windows machine it won't work unless you have a linux subsystem, anyways. So knowing we have external programs and built-in ones, lets see the main key here.

Running a shell is a process right, you may ask why do we use fork(), lets look at this example. Say that we initiate the shell, lets call that MAIN PROCESS, when we call an external programs, such as ls, it replaces our shell for that external program. Effectively killing SimpleShell because it replaced the MAIN PROCESS. This is when fork() appears to save the day. fork() essentially creates a clone of the MAIN PROCESS, and creates. CHILD PROCESS, we also get a pid(Process Identifier), to know which process is the child one. Now with this once we create the CHILD PROCESS, in that child process we execute correctly the ls commands, and other ones because when it finishes, it kills the child one and not the main one, essentially solving this problem.

Also this is why a built-in command doesn't need a child process, because its built-in we are not calling external programs

Now lets get into the built-in functions.

Right off the bat we have shell_cd(), as the name describes it we build cd "folder", this one was is pretty easy we use chdir to change directory if cd and no folder is specified we go directly into the HOME.

Next shell_exit(), simply to kill our shell.

We also have shell_help(), this one brings up the help summary I built into it, so u get some basic description if u need more detaile about a program just run man "program"

One of the last built-in is the "~" this one is a pretty common one around shells, ~ in the world of IT and CS its commonly know as the HOME Directory. So I built a function to replace the HOME with that ~.

Lastly the hardest one for me was effectively creating the ">", "<"
and ">>", for this I needed some time to grasp how it actually worked. Im gonna make a summary on how this is made possible:

Okay so in C we have stdin, stdout and stderr, each one represents a number in the following order which they were wrote: 0,1,2. Lets think of them as tubes, our program to spit out the list of folders such as ls -l, it uses stdout. tube number 1. But here's the key in C the program doesn't have any idea of what tube it is connected to. Letting us effectively manipulating what we want there. using functions such as open() to create a file in general or open a file. and dup2 allow us to manipulate what we want on those tubes it works in the following way: dup2(file, tube) for example dup2(archivo, 1) we successfully connected archivo to stdout. allowing us to write the ls result into a .txt, this is how it is possible to built this.

Alright so this is all the stuff my shell has. Honestly I don't plan to keep building new things at the moment. It was a fun learning process, I learned a lot from this and how the system works. 


