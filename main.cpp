#include <iostream>
#include <vector> 
#include <cstdlib> 
#include <limits> 

// is_terminal(GameState s) -> boolean; 
// value(GameState s) -> -1, 0, 1; 
// player_turn(GameState s) -> MAX, MIN; 
// action(GameState s) -> vector<GameState>; 
// result(GameState s, GameState next) -> GameState; 

// 0 - empty, 1 - O, 2 - X 
// Game Start with X 
// X is MAX, O is MIN 

enum class Turn : short {MIN, MAX}; 

class Pair 
{
    public: 
        int first, second; 
        Pair(int f = 0, int s = 0) : first(f), second(s) {} 
}; 

class GameState 
{
    public: 
        int board[3][3]; 
        GameState() 
        {
            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    board[i][j] = 0; 
                }
            }
        }

        GameState(int i, int j, int turn) : GameState() 
        {
            board[i][j] = turn; 
        }

        GameState(const GameState& s) 
        {
            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    this->board[i][j] = s.board[i][j]; 
                }
            }
        }

        bool four_item_equality(int x, int y, int z, int a) const 
        {
            if (x == y && y == z && z == a) return true; 

            return false; 
        }

        int check_winner() const
        {
            Pair condition_pair[3][8] = {
                {Pair(0, 0), Pair(0, 1), Pair(0, 2), Pair(0, 0), Pair(1, 0), Pair(2, 0), Pair(0, 0), Pair(0, 2)},
                {Pair(1, 0), Pair(1, 1), Pair(1, 2), Pair(0, 1), Pair(1, 1), Pair(2, 1), Pair(1, 1), Pair(1, 1)},
                {Pair(2, 0), Pair(2, 1), Pair(2, 2), Pair(0, 2), Pair(1, 2), Pair(2, 2), Pair(2, 2), Pair(2, 0)}
            }; 

            for (int i = 0; i < 8; i++) 
            {
                int first1 = condition_pair[0][i].first; 
                int first2 = condition_pair[1][i].first; 
                int first3 = condition_pair[2][i].first; 

                int second1 = condition_pair[0][i].second; 
                int second2 = condition_pair[1][i].second; 
                int second3 = condition_pair[2][i].second; 

                if (four_item_equality(board[first1][second1], board[first2][second2], board[first3][second3], 1)) return -1; 

                if (four_item_equality(board[first1][second1], board[first2][second2], board[first3][second3], 2)) return 1;  
            } 
            return 0; 
        }

        bool is_board_full() const
        {
            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    if (board[i][j] == 0) return false; 
                }
            }
            return true;
        }

}; 

class TicTacToe 
{
    private: 
        GameState current_state; 

        
        bool is_terminal(GameState s) 
        {
            return (s.check_winner() != 0) || s.is_board_full();
        } 

        int value(GameState s) 
        {
            return s.check_winner(); 
        }

        Turn player_turn(GameState s) 
        {
            int X_count = 0, O_count = 0; 
            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    if (s.board[i][j] == 1) O_count++; 
                    if (s.board[i][j] == 2) X_count++; 
                }
            }

            if (X_count == O_count) return Turn::MAX; 
            return Turn::MIN; 
        }

        std::vector<GameState> action(GameState s) 
        {
            std::vector<GameState> possible_actions; 
            int turn_value = 0; 
            if (player_turn(s) == Turn::MAX) turn_value = 2; 
            if (player_turn(s) == Turn::MIN) turn_value = 1; 
            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    if (s.board[i][j] == 0) 
                    {
                        possible_actions.push_back(GameState(i, j, turn_value)); 
                    }
                }
            }

            return possible_actions; 
        }

        GameState result(GameState s, GameState next) 
        {
            int x, y; 
            GameState result(s); 

            for (int i = 0; i < 3; i++) 
            {
                for (int j = 0; j < 3; j++) 
                {
                    if (next.board[i][j] == 1) result.board[i][j] = 1; 
                    if (next.board[i][j] == 2) result.board[i][j] = 2; 
                }
            }
            return result; 
        }

        void place_move(int i, int j, int turn) 
        {
            current_state.board[i][j] = turn; 
        }

        void draw() 
        {
            std::system("cls"); 
            std::cout << "  1   2   3 " << std::endl; 
            for (int i = 0; i < 3; i++) 
            {
                std::cout << i + 1 << " ";
                for (int j = 0; j < 3; j++) 
                {
                    if (current_state.board[i][j] == 0) 
                        std::cout << " ";
                    else if (current_state.board[i][j] == 1) 
                        std::cout << "O"; 
                    else if (current_state.board[i][j] == 2) 
                        std::cout << "X"; 

                    if (j != 2) std::cout << " | ";
                }
                std::cout << std::endl;
                if (i != 2)
                {
                    std::cout << "  -----------" << std::endl; 
                } 
            }
        }
        
        int minimax(GameState s, int alpha = std::numeric_limits<int>::min(), int beta = std::numeric_limits<int>::max()) 
        {
            if (is_terminal(s)) return value(s); 

            if (player_turn(s) == Turn::MAX) 
            {
                int value = std::numeric_limits<int>::min(); 
                std::vector<GameState> possible_moves = action(s); 
                for (auto& a : possible_moves) 
                {
                    value = std::max(value, minimax(result(s, a), alpha, beta)); 
                    alpha = std::max(alpha, value); 
                    if (value >= beta) break;
                }
                return value; 
            }

            if (player_turn(s) == Turn::MIN) 
            {
                int value = std::numeric_limits<int>::max(); 
                std::vector<GameState> possible_moves = action(s); 
                for (auto& a : possible_moves) 
                {
                    value = std::min(value, minimax(result(s, a), alpha, beta)); 
                    beta = std::min(beta, value); 
                    if (value <= alpha) break;
                }
                return value; 
            }

            return 0; 
        }

        void ai_turn(GameState s) 
        {
            int best_score = std::numeric_limits<int>::max(); 
            GameState best_action; 
            bool found_move = false; 

            std::vector<GameState> possible_moves = action(s); 

            for (auto& a : possible_moves) 
            {
                GameState next_state = result(s, a); 

                int score = minimax(next_state); 

                if (score < best_score) 
                {
                    best_score = score; 
                    best_action = a; 
                    found_move = true; 
                }
            }

            if (found_move) 
            {
                int best_i = -1; 
                int best_j = -1; 

                for (int i = 0; i < 3; i++) 
                {
                    for (int j = 0; j < 3; j++) 
                    {
                        if (best_action.board[i][j] != 0) 
                        {
                            best_i = i; 
                            best_j = j; 
                        }
                    }
                }

                if (best_i != -1 && best_j != -1) 
                {
                    place_move(best_i, best_j, 1); 
                }
            }
        }

    public: 
        
        void play() 
        {   
            std::string error_msg = "";
            do 
            {
                draw(); 
                std::cout << "Player - X" << std::endl; 
                std::cout << "AI - O" << std::endl; 
                std::cout << std::endl; 
                if (!error_msg.empty()) 
                {
                    std::cout << "Error: " << error_msg << std::endl;
                    error_msg = ""; 
                }
                int player_i, player_j; 
                std::cout << "Enter Row(1-3): "; 
                std::cin >> player_i; 
                player_i--;
                if (player_i < 0 || player_i > 2) 
                {
                    error_msg = "Invalid Row! Must be between 1 and 3."; 
                    continue; 
                }
                std::cout << "Enter Column(1-3): "; 
                std::cin >> player_j; 
                player_j--;
                if (player_j < 0 || player_j > 2) 
                {
                    error_msg = "Invalid Column! Must be between 1 and 3.";  
                    continue; 
                }

                if (current_state.board[player_i][player_j] != 0)
                {
                    error_msg = "That space is already taken! Choose another.";
                    continue;
                }

                place_move(player_i, player_j, 2); 

                if (is_terminal(current_state)) break; 

                ai_turn(current_state); 

                if (is_terminal(current_state)) break; 

            } while (true); 

            draw(); 
            
            int winner = current_state.check_winner(); 

            if (winner == -1) 
            {
                std::cout << "AI Win!" << std::endl; 
            }
            else if (winner == 1) 
            {
                std::cout << "Player Win!" << std::endl; 
            }
            else if (winner == 0) 
            {
                std::cout << "Draw!" << std::endl; 
            }

        }

}; 

int main(void)
{
    TicTacToe T;
    T.play(); 

    std::cout << "Press Enter to exit..."; 
    std::cin.ignore(); 
    std::cin.get(); 
    //std::cout << "Fine!" << std::endl;
    return 0;
}