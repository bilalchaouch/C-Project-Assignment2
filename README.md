# Watched Movies Management System

First Assignment - Interactive Menu

## Student Information

- Year: First year
- Specialization: Artificial Intelligence
- Group: Group 1

## Project Description

This is a C console application for managing movies.

The user can:
- display movies
- search for a movie
- add movies to a watched list
- add movies to a to-watch list
- delete movies from these lists

## Requirements Implemented

### Interactive Menu
- The application displays a main menu.
- The user can select options from the menu using the keyboard.
- The application contains submenus:
  - Movies menu
  - Watched list menu
  - To-watch list menu
- When the user enters a submenu, the previous menu is cleared.
- Each submenu has a clear header.
- When the user exits a submenu, the screen is cleared and the user returns to the previous menu.

### Files
The application uses files to store and read data:
- movies.txt
- watched.txt
- towatch.txt

### Data Structures
The application uses:
- struct Movie
- arrays of Movie

## How to Compile

```bash
gcc main.c -o app
```

## How to Run

On Windows:

```bash
app
```

or:

```bash
./app
```

## File Format

Each movie is stored like this:

```text
id|title|description|duration
```

Example:

```text
1|Inception|A science fiction movie about dreams|148
```
