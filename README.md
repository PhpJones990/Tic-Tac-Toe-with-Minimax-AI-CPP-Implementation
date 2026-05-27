# Tic-Tac-Toe with Minimax AI (C++)

A console-based Tic-Tac-Toe game in C++, featuring an unbeatable AI opponent powered by the Minimax Algorithm.

This project demonstrates state-space search, decision tree evaluation, and C++ object-oriented programming.

## Features

- **Unbeatable AI:** The Minimax AI explores all possible future game states, ensuring it always wins or forces a draw.
- **Robust Input Validation:** Prevents out-of-bounds inputs and overwriting occupied spaces.
- **Clean Console UI:** The board dynamically redraws after each turn for clear readability.
- **Object-Oriented Design:** Logic is encapsulated into `GameState` and `TicTacToe` classes.

## Prerequisites

A C++ compiler is required:

- Windows: MinGW / GCC or MSVC (Visual Studio)
- Mac/Linux: GCC or Clang

## How to Build and Run

Clone the repository:

```bash
git clone https://github.com/yourusername/your-repo-name.git
cd your-repo-name
```

Compile the code (GCC):

```bash
g++ main.cpp -o tictactoe
```

Run the executable:

- Windows: `tictactoe.exe`
- Mac/Linux: `./tictactoe`

## How to Play

- The game uses a standard 3x3 grid.
- The Player (X) always moves first against the AI (O).
- Enter the Row (1-3) and Column (1-3) to place your `X`.
- First to get 3 marks in a row (up, down, across, or diagonally) wins.
- The game is a draw if all 9 squares are filled without a winner.

## Under the Hood: The Minimax Algorithm

The core of this project is its unbeatable artificial intelligence, powered by the Minimax algorithm. This algorithm is a cornerstone of game theory and artificial intelligence, specifically designed for two-player, zero-sum games with perfect information. "Zero-sum" means one player's advantage is exactly equal to the other player's disadvantage. "Perfect information" means both players know everything about the current game state — no hidden cards or random dice rolls.

The Minimax algorithm works by simulating the game forward, creating a decision tree of all valid future moves and counter-moves, continuing until it reaches a terminal state (win, loss, or draw). Once the algorithm maps out these terminal states, it scores them. The crucial aspect of Minimax is that it assumes the opponent will always play perfectly.

- **MAX (The Player):** Tries to maximize the score (+1). MAX wants to reach a board state where Player X wins.
- **MIN (The AI):** Tries to minimize the score (-1). MIN wants to reach a board state where Player O wins. If MIN realizes a -1 is impossible because MAX is playing perfectly, MIN will force a draw (0) to avoid allowing MAX a +1.

Because the game tree for Tic-Tac-Toe is relatively small (only 362,880 possible combinations, and many fewer valid game states), the AI can evaluate every single possibility from the opening move to the end of the game in a fraction of a second. This exhaustive search is what guarantees the AI is unbeatable.

## Core Functions

- **`action(GameState s)`** — Generates valid next moves. Looks at the current board and returns a list of all empty spaces where a player can legally place their next piece.
- **`result(GameState s, GameState next)`** — Returns the board state after a move. Takes the current board and a proposed move, and creates a new `GameState` representing the board after that move — without altering the real game board.
- **`minimax(GameState s)`** — Recursively scores board states. Alternates turns between MAX and MIN, diving deeper into the game tree until a terminal state is reached, then bubbles scores back up to determine the optimal path.
- **`ai_turn(GameState s)`** — Evaluates immediate actions and selects the best Minimax score. Acts as the root of the decision tree for the AI's current turn, generating all possible moves, passing them to `minimax`, and executing the move with the lowest score.
