
#include <SFML/Graphics.hpp>
#include <iostream>

using namespace std;

// Constants
const int SIZE = 3;
const int CELL_SIZE = 150;
const int WIDTH = CELL_SIZE * SIZE;
const int HEIGHT = CELL_SIZE * SIZE;

// Board and game variables
char board[SIZE][SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
char currentPlayer = 'X';
bool gameOver = false;

// Function to check for a win
char checkWin() {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') return board[0][i];
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') return board[0][2];

    // Check for draw
    bool isDraw = true;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == ' ') isDraw = false;
    
    if (isDraw) return 'D';  // Draw
    
    return ' ';  // Game still ongoing
}

// Function to handle player moves
void makeMove(int row, int col) {
    if (board[row][col] == ' ' && !gameOver) {
        board[row][col] = currentPlayer;
        char result = checkWin();
        
        if (result == 'X' || result == 'O') {
            cout << "Player " << result << " wins!\n";
            gameOver = true;
        } else if (result == 'D') {
            cout << "It's a draw!\n";
            gameOver = true;
        } else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

// Main function
int main() {
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Tic-Tac-Toe");

    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Error loading font!\n";
        return -1;
    }

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(100);
    text.setFillColor(sf::Color::Black);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // Handle mouse click
            if (event.type == sf::Event::MouseButtonPressed && !gameOver) {
                int x = event.mouseButton.x / CELL_SIZE;
                int y = event.mouseButton.y / CELL_SIZE;
                makeMove(y, x);
            }
        }

        // Draw board
        window.clear(sf::Color::White);

        // Draw grid
        sf::RectangleShape line(sf::Vector2f(WIDTH, 5));
        for (int i = 1; i < SIZE; i++) {
            line.setPosition(0, i * CELL_SIZE);
            window.draw(line);
        }
        line.setSize(sf::Vector2f(5, HEIGHT));
        for (int i = 1; i < SIZE; i++) {
            line.setPosition(i * CELL_SIZE, 0);
            window.draw(line);
        }

        // Draw X and O
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] != ' ') {
                    text.setString(board[i][j]);
                    text.setPosition(j * CELL_SIZE + 50, i * CELL_SIZE + 25);
                    window.draw(text);
                }
            }
        }

        window.display();
    }

    return 0;
}
