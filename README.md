# OSN Mini Project 1

## Hardik Chadha (2023111031)

### General

1. The max number of background processes at a time is set to 100.
2. The max number of input size set to 1023.
3. The max number of path length is set to 4095.
4. To execute first run the make command and then run the executable ./a.out generated.
5. Format of the ./myshrc is very crucial for it to work correctly.
6. In ./myshrc I have implmented the $2,$3 etc also.
7. Activities stores 100 recently spawnwd proccesses.
8. Order of tokenization -> ; , | , & , (>,>>,<,)
9. The redirection input is not for custom commands and commands like echo,sleep etc.
10. The background procceses are only displayed by the activity, not the foreground proccesses as they complete then and there.
11. The custom commands can't be run as background procceses.

#### Internet Usage

* How to handle background processes using signals.
* Function used scandir, ftw, etc. for various parts.
* Co-Pilot assistance for some part.
* The raw mode for the neonate -n .
