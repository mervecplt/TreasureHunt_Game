#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 5
#define TREASURES 3
#define TRAPS 3
#define MAX_NAME 50
#define MAX_MOVES 100

// Game board
char grid[SIZE][SIZE];
char visibleGrid[SIZE][SIZE];
int playerX = 0, playerY = 0;
int collectedTreasures = 0;
int moves = 0;
char playerName[MAX_NAME];

// Function to place random treasures and traps on the grid
void placeItems(char item, int count) {
    int placed = 0;
    while (placed < count) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y] == ' ') { // Place on empty space
            grid[x][y] = item;
            placed++;
        }
    }
}

// Function to initialize the game board
void initializeGame() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = ' ';
            visibleGrid[i][j] = '?';
        }
    }
    grid[playerX][playerY] = 'P';
    srand(time(NULL));
    placeItems('T', TREASURES);  // Place treasures
    placeItems('X', TRAPS);      // Place traps
}

// Function to print the game board to the screen
void printBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", visibleGrid[i][j]);
        }
        printf("\n");
    }
    printf("\nCollected Treasures: %d\n", collectedTreasures);
}

// Function to count nearby treasures or traps around the player's position
int countNearby(char item) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {  // Check the 3 cells in the Y direction
        for (int j = -1; j <= 1; j++) {  // Check the 3 cells in the X direction
            int nx = playerX + i, ny = playerY + j;  // New position
            // Ensure the cell is valid (within grid bounds)
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny] == item) {
                count++;  // Increment count if the item (treasure or trap) is found
            }
        }
    }
    return count;  // Return the result
}

// Function to move the player in the grid
void movePlayer(char direction) {
    int newX = playerX, newY = playerY;
    if (direction == 'u') newX--;  // Move up
    if (direction == 'd') newX++;  // Move down
    if (direction == 'l') newY--;  // Move left
    if (direction == 'r') newY++;  // Move right

    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        printf("Invalid move! Stay within the grid.\n");
        return;
    }

    // Clear the previous position
    grid[playerX][playerY] = ' ';
    visibleGrid[playerX][playerY] = '=';

    playerX = newX;
    playerY = newY;

    // Update the new position
    if (grid[playerX][playerY] == 'T') {
        collectedTreasures++;
        printf("You found a treasure! 🏆\n");
        grid[playerX][playerY] = '='; // Mark the treasure as collected
    }
    else if (grid[playerX][playerY] == 'X') {
        printf("You hit a trap! Game Over. \n");
        exit(0); // Game over
    }

    grid[playerX][playerY] = 'P'; // Place the player at the new position
    visibleGrid[playerX][playerY] = 'P';
    moves++;

    // Calculate and display nearby treasures and traps
    printf("Nearby Treasures: %d, Nearby Traps: %d\n", countNearby('T'), countNearby('X'));
}

// Function to save the current game state to a file
void saveGame() {
    char filename[100];
    printf("Enter save file name: ");
    scanf("%s", filename);  // Get the name of the file to save to

    // Open the file for writing
    FILE *file = fopen(filename, "w");
    if (!file) {  // If the file cannot be opened, show an error message
        printf("Error saving game! Could not open file for writing.\n");
        return;
    }

    // Save the player data to the file
    fprintf(file, "%s %d %d %d %d\n", playerName, playerX, playerY, collectedTreasures, moves);

    // Save the game board to the file
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == ' ') {
                fprintf(file, "? ");  // Save empty cells as ?
            } else {
                fprintf(file, "%c ", grid[i][j]);  // Save the other cells as they are
            }
        }
        fprintf(file, "\n");  // Add a newline after each row
    }

    // Close the file
    fclose(file);
    printf("Game saved successfully to %s!\n", filename);
}

// Function to load a saved game from a file
void loadGame(char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error loading game! \n");
        return;
    }

    char savedPlayerName[MAX_NAME];
    fscanf(file, "%s %d %d %d", savedPlayerName, &playerX, &playerY, &collectedTreasures);

    // Check if the player loading the game matches the saved player's name
    if (strcmp(savedPlayerName, playerName) != 0) {
        printf("This game is not yours! Only the game owner can load this game.\n");
        fclose(file);
        exit(0);  // Exit the program immediately if it's not the owner's game
    }

    // Load the game if the player matches
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fscanf(file, " %c", &grid[i][j]);
        }
    }

    fclose(file);
    printf("Game loaded successfully! 🎮\n");

    // Fix the visibleGrid array
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == playerX && j == playerY) {
                visibleGrid[i][j] = 'P';  // Mark the player's position
            } 
            else if (visibleGrid[i][j] == '-') {
                // Keep previously visited spaces marked with '-'
                visibleGrid[i][j] = '-';
            }
            else {
                visibleGrid[i][j] = '?';  // Unknown spaces remain '?'
            }
        }
    }
}

// Function to update the leaderboard with the player's score
void updateLeaderboard() {
    FILE *file = fopen("leaderboard.txt", "a");
    if (!file) {
        printf("Error updating leaderboard! \n");
        return;
    }

    fprintf(file, "%s %d\n", playerName, moves);
    fclose(file);
}

// Function to display the leaderboard
void displayLeaderboard() {
    FILE *file = fopen("leaderboard.txt", "r");
    if (!file) {
        printf("No leaderboard found! \n");
        return;
    }

    char name[MAX_NAME];
    int score;
    printf("\n Leaderboard \n");
    while (fscanf(file, "%s %d", name, &score) != EOF) {
        printf("%s: %d moves\n", name, score);
    }

    fclose(file);
}

// Game loop function
void gameLoop() {
    char command;
    while (collectedTreasures < TREASURES) {
        printBoard();
        printf("Enter move (u/d/l/r) or 's' to save: ");
        scanf(" %c", &command);

        if (command == 's') {
            saveGame();
        } else {
            movePlayer(command);
        }
    }

    printf("Congratulations, you found all the treasures! 🏆\n");
    updateLeaderboard();
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 3 || strcmp(argv[1], "p") != 0) {
        printf("Usage: ./treasureHunt.exe p <player_name> [load <filename>] [leaders]\n");
        return 1;
    }

    strcpy(playerName, argv[2]);

    // Check if the player is the game owner before allowing them to load their saved game
    if (argc == 5 && strcmp(argv[3], "load") == 0) {
        loadGame(argv[4]);  // Load the game only if the player is the owner
    } else {
        initializeGame();  // Initialize the game if no load command is provided
    }

    // Handle leaderboard display if requested
    if (argc == 4 && strcmp(argv[3], "leaders") == 0) {
        displayLeaderboard();
    } else {
        gameLoop();  // Start the game loop
    }

    return 0;
}
