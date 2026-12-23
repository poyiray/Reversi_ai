#include "board.hpp"
#include <chrono>
#include <string>
#include <vector>
#include <random>

uint64_t dfs(const Board &board, int d)
{
    if(d == 0) return 1;
    uint64_t moves = board.get_legal_moves();
    if(!moves)
    {
        Board next = board.pass();
        if(!next.get_legal_moves()) return 1;
        return dfs(next, d - 1);
    }
    uint64_t cnt = 0;
    while(moves)
    {
        int pos = std::countr_zero(moves);
        cnt += dfs(board.make_move(pos), d - 1);
        moves &= moves - 1;
    }
    return cnt;
};

void perft()
{
    constexpr uint64_t expected[] = { 0, 4, 12, 56, 244, 1396, 8200, 55092, 390216, 3005288, 24571284 };
    Board start;
    for(int i = 1; i <= 10; i++)
    {
        auto t0 = std::chrono::steady_clock::now();
        uint64_t num_node = dfs(start, i);
        auto t1 = std::chrono::steady_clock::now();

        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        std::cout << "Depth " << i 
        << " | nodes = " << num_node << (num_node == expected[i] ? " [OK]" : " [MISMATCH!]") 
        << " |  time = " << ms << "ms" << '\n';
    }
}

int random_bot_move(uint64_t moves)
{
    static std::mt19937 rng(std::random_device{}());
    std::vector<int> list;
    while(moves)
    {
        int pos = std::countr_zero(moves);
        list.push_back(pos);
        moves &= moves - 1;
    }
    std::uniform_int_distribution<int> dist(0, list.size() - 1);
    return list[dist(rng)];
}

int main()
{
    Board board;
    board.print();
    while(!board.is_game_over())
    {
        uint64_t moves = board.get_legal_moves();
        int pos = -1;
        if(!moves)
        {
            std::cout << "THE TURN HAS BEEN PASSED\n";
            board = board.pass();
            board.print();
            continue;
        }
        if(board.black_turn)
        {
            std::string opt;
            while(1)
            {
                if(!(std::cin >> opt)) return 0;
                if(opt.size() != 2 || opt[0] > 'h' || opt[0] < 'a' || opt[1] < '1' || opt[1] > '8')
                {
                    std::cout << "INVALID INPUT, TRY AGAIN\n";
                    continue;
                }
                pos = (opt[1] - '1') * 8 + (opt[0] - 'a');
                if(!(moves & (1ULL << pos)))
                {
                    std::cout << "ILLEGAL MOVE, TRY AGAIN\n";
                    continue;
                }
                break;
            }
        }
        else
        {
            pos = random_bot_move(moves);
            std::cout << "BOT PLAYS: " << char(pos % 8 + 'a') << char(pos / 8 + '1') << '\n';
        }
        board = board.make_move(pos);
        board.print();
    }

    int diff = board.score_diff();
    diff = (board.black_turn ? diff : -diff);
    if(diff > 0) std::cout << "GAME OVER: BLACK(X) WINS!\n";
    else if(diff < 0) std::cout << "GAME OVER: WHITE(O) WINS!\n";
    else std::cout << "GAME OVER: DRAW!\n";

    return 0;
}