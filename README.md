# Why this repo ?
This repo hosts my solutions for the advent of code 2026, everything will be written in C. I do it to practice my code, in consequences it might not be perfect.\

# Technical considerations
Everything is compiled on a Macbook Air M1 but is gnu compliant since I use [gcc 16](https://gcc.gnu.org/onlinedocs/index.html#current).\
If you try to compile with gcc and it doesn't work you might need to remove the "-16" inside the Makefiles.\
Every program will be checked for possible memory leaks with [leaks](https://keith.github.io/xcode-man-pages/leaks.1.html).

# AI DISCLOSURE
This repo uses AI in the Read standard from [0rwx.com](https://0rwx.com), AI usage will be precised in the day's section of the README by adding "(AI)" to the title.

![AI Read from 0rwx.com](https://github.com/NamtaoProductions/0rwx.com/blob/main/static/50x50/AI-R-50x50.png?raw=true)

# Usage
## Day 1 (AI)
First you need to compile:
```
cd day1 && make
```
Then you can run with this command:
```
./day1 <input> <mode>
```
Modes are:
* *top*: Prints the result of the top numbers,
* *bottom*: Prints the result of the bottom numbers.
## Day 2
First you need to compile:
```
cd day2 && make
```
You can run it by entering:
```
./day2 <input>
```
If you add *long* to the command it will check for the longest distance possible:
```
./day2 <input> long
```