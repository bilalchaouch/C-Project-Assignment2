#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 100
#define MAX_LIST 100
#define TITLE_SIZE 80
#define DESC_SIZE 200

typedef struct {
    int id;
    char title[TITLE_SIZE];
    char description[DESC_SIZE];
    int duration;
} Movie;

Movie movies[MAX_MOVIES];
Movie watchedList[MAX_LIST];
Movie toWatchList[MAX_LIST];

int movieCount = 0;
int watchedCount = 0;
int toWatchCount = 0;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}

void removeNewLine(char text[]) {
    text[strcspn(text, "\n")] = '\0';
}

void createDefaultMoviesFile() {
    FILE *file = fopen("movies.txt", "r");

    if (file != NULL) {
        fclose(file);
        return;
    }

    file = fopen("movies.txt", "w");

    fprintf(file, "1|Inception|A science fiction movie about dreams|148\n");
    fprintf(file, "2|Interstellar|A space travel movie about time and family|169\n");
    fprintf(file, "3|The Matrix|A hacker discovers a simulated reality|136\n");
    fprintf(file, "4|Avatar|A fantasy and science fiction movie on Pandora|162\n");
    fprintf(file, "5|Titanic|A romantic drama based on the famous ship|195\n");
    fprintf(file, "6|Joker|A psychological drama about Arthur Fleck|122\n");
    fprintf(file, "7|Coco|An animated movie about music and family|105\n");
    fprintf(file, "8|The Lion King|An animated movie about a young lion prince|88\n");
    fprintf(file, "9|The Dark Knight|Batman faces the Joker in Gotham City|152\n");
    fprintf(file, "10|Toy Story|Toys come to life when humans are away|81\n");

    fclose(file);
}

Movie parseMovie(char line[]) {
    Movie m;
    char *token;

    token = strtok(line, "|");
    m.id = atoi(token);

    token = strtok(NULL, "|");
    strcpy(m.title, token);

    token = strtok(NULL, "|");
    strcpy(m.description, token);

    token = strtok(NULL, "|");
    m.duration = atoi(token);

    return m;
}

void loadMoviesFromFile(const char filename[], Movie list[], int *count) {
    FILE *file = fopen(filename, "r");
    char line[400];

    *count = 0;

    if (file == NULL) {
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && *count < MAX_MOVIES) {
        removeNewLine(line);

        if (strlen(line) > 0) {
            list[*count] = parseMovie(line);
            (*count)++;
        }
    }

    fclose(file);
}

void saveMoviesToFile(const char filename[], Movie list[], int count) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%s|%d\n",
                list[i].id,
                list[i].title,
                list[i].description,
                list[i].duration);
    }

    fclose(file);
}

void showMovie(Movie m) {
    printf("ID: %d\n", m.id);
    printf("Title: %s\n", m.title);
    printf("Description: %s\n", m.description);
    printf("Duration: %d minutes\n", m.duration);
    printf("-------------------------------------\n");
}

void showMovieList(Movie list[], int count) {
    if (count == 0) {
        printf("No movies found.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        showMovie(list[i]);
    }
}

int findMovieIndexById(Movie list[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return i;
        }
    }

    return -1;
}

int existsInList(Movie list[], int count, int id) {
    return findMovieIndexById(list, count, id) != -1;
}

void searchMovie() {
    char keyword[TITLE_SIZE];
    int found = 0;

    clearScreen();
    printf("========== Search Movie ==========\n\n");

    printf("Enter movie title: ");
    fgets(keyword, sizeof(keyword), stdin);
    removeNewLine(keyword);

    printf("\nSearch results:\n");
    printf("-------------------------------------\n");

    for (int i = 0; i < movieCount; i++) {
        if (strstr(movies[i].title, keyword) != NULL) {
            showMovie(movies[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No movie found with this title.\n");
    }

    pauseScreen();
}

void addMovieToList(Movie destination[], int *destinationCount, const char filename[], const char listName[]) {
    int id;
    int index;

    clearScreen();
    printf("========== Add Movie to %s ==========\n\n", listName);

    showMovieList(movies, movieCount);

    printf("\nEnter movie ID: ");
    scanf("%d", &id);
    getchar();

    index = findMovieIndexById(movies, movieCount, id);

    if (index == -1) {
        printf("\nMovie not found.\n");
        pauseScreen();
        return;
    }

    if (existsInList(destination, *destinationCount, id)) {
        printf("\nThis movie already exists in %s.\n", listName);
        pauseScreen();
        return;
    }

    destination[*destinationCount] = movies[index];
    (*destinationCount)++;

    saveMoviesToFile(filename, destination, *destinationCount);

    printf("\nMovie added successfully to %s.\n", listName);
    pauseScreen();
}

void deleteMovieFromList(Movie list[], int *count, const char filename[], const char listName[]) {
    int id;
    int index;

    clearScreen();
    printf("========== Delete Movie from %s ==========\n\n", listName);

    showMovieList(list, *count);

    if (*count == 0) {
        pauseScreen();
        return;
    }

    printf("\nEnter movie ID to delete: ");
    scanf("%d", &id);
    getchar();

    index = findMovieIndexById(list, *count, id);

    if (index == -1) {
        printf("\nMovie not found in %s.\n", listName);
        pauseScreen();
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        list[i] = list[i + 1];
    }

    (*count)--;

    saveMoviesToFile(filename, list, *count);

    printf("\nMovie deleted successfully from %s.\n", listName);
    pauseScreen();
}

void allMoviesSubMenu() {
    int choice;

    do {
        clearScreen();
        printf("========== All Movies Menu ==========\n\n");
        printf("1. Display all movies\n");
        printf("2. Search for a movie\n");
        printf("0. Back to main menu\n");
        printf("\nChoose an option: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            clearScreen();
            printf("========== All Movies ==========\n\n");
            showMovieList(movies, movieCount);
            pauseScreen();
        } else if (choice == 2) {
            searchMovie();
        } else if (choice != 0) {
            printf("\nInvalid option.\n");
            pauseScreen();
        }

    } while (choice != 0);
}

void watchedSubMenu() {
    int choice;

    do {
        clearScreen();
        printf("========== Watched List Menu ==========\n\n");
        printf("1. Display watched list\n");
        printf("2. Add movie to watched list\n");
        printf("3. Delete movie from watched list\n");
        printf("0. Back to main menu\n");
        printf("\nChoose an option: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            clearScreen();
            printf("========== Watched List ==========\n\n");
            showMovieList(watchedList, watchedCount);
            pauseScreen();
        } else if (choice == 2) {
            addMovieToList(watchedList, &watchedCount, "watched.txt", "Watched List");
        } else if (choice == 3) {
            deleteMovieFromList(watchedList, &watchedCount, "watched.txt", "Watched List");
        } else if (choice != 0) {
            printf("\nInvalid option.\n");
            pauseScreen();
        }

    } while (choice != 0);
}

void toWatchSubMenu() {
    int choice;

    do {
        clearScreen();
        printf("========== To Watch List Menu ==========\n\n");
        printf("1. Display to-watch list\n");
        printf("2. Add movie to to-watch list\n");
        printf("3. Delete movie from to-watch list\n");
        printf("0. Back to main menu\n");
        printf("\nChoose an option: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            clearScreen();
            printf("========== To Watch List ==========\n\n");
            showMovieList(toWatchList, toWatchCount);
            pauseScreen();
        } else if (choice == 2) {
            addMovieToList(toWatchList, &toWatchCount, "towatch.txt", "To Watch List");
        } else if (choice == 3) {
            deleteMovieFromList(toWatchList, &toWatchCount, "towatch.txt", "To Watch List");
        } else if (choice != 0) {
            printf("\nInvalid option.\n");
            pauseScreen();
        }

    } while (choice != 0);
}

void mainMenu() {
    int choice;

    do {
        clearScreen();
        printf("========== Watched Movies Management System ==========\n\n");
        printf("1. Movies menu\n");
        printf("2. Watched list menu\n");
        printf("3. To-watch list menu\n");
        printf("0. Exit application\n");
        printf("\nChoose an option: ");

        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            allMoviesSubMenu();
        } else if (choice == 2) {
            watchedSubMenu();
        } else if (choice == 3) {
            toWatchSubMenu();
        } else if (choice == 0) {
            clearScreen();
            printf("Application closed.\n");
        } else {
            printf("\nInvalid option.\n");
            pauseScreen();
        }

    } while (choice != 0);
}

int main() {
    createDefaultMoviesFile();

    loadMoviesFromFile("movies.txt", movies, &movieCount);
    loadMoviesFromFile("watched.txt", watchedList, &watchedCount);
    loadMoviesFromFile("towatch.txt", toWatchList, &toWatchCount);

    mainMenu();

    return 0;
}
