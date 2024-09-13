# OSN Mini Project 1

## Hardik Chadha (2023111031)

### General

* The max number of background processes at a time is set to 100.
* Activities stores 100 recently spawned background proccesses at max.
* The max number of input size set to 1023.
* The max number of path length is set to 4095.
* To execute first run the make command and then run the executable ./a.out generated.

* Format of the ./myshrc is very crucial for it to work correctly.
* In ./myshrc I have implmented the $2,$3 etc also.

* Order of tokenization -> ; , | , & , (>,>>,<,).
* The background procceses are only displayed by the activity, not the foreground proccesses as they complete then and there.
* The custom commands can't be run as background procceses.
* The spaces will be given correctly in the piping and redirection commands for it to work correctly.

### Hop

The chdir() function taken from the internet.

### Reveal

The path can be relative but not /code etc.
The command reveal - , will not reveal the previous directory as the - is same for flags as well. For ~ , it work correctly.

### Log

The whole input is stored in the log, even if it is the wrong input.
At max 15 commands are stored in the log.txt.

### Background Process

The signal handler using sigaction is taken from the internet and appropriate changes are made. Background Group id(gpid) to make sure that ctrl+C does'nt end the background process.

### Neonate

How to get the pid, taken from the internet.

### Webpage

The socket setup, is inspired from the internet and modified according to the need.

#### Internet Usage

* Co-Pilot assistance.
* How to handle signals using sigaction.
* Function used scandir, ftw, etc. for various parts.
* The raw mode for the neonate -n - Code taken from online resource.
* Some screenshots have been attached of chat gpt.
