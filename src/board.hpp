#pragma once
#include <bit>
#include <cstdint>
#include <iostream>
#include <utility>

class Board
{
public:
    uint64_t me;
    uint64_t opp;
    bool black_turn;
    Board() : me((1ULL << 28) | (1ULL << 35)), opp((1ULL << 27 | (1ULL << 36))), black_turn(true) {}
    Board(uint64_t m, uint64_t o, bool bt) : me(m), opp(o), black_turn(bt) {}

    uint64_t get_legal_moves() const
    {   
        uint64_t empty = ~(me | opp);
        uint64_t moves = 0ULL;
        auto shift_left = [&](int dir, uint64_t mask)
        {
            uint64_t k = opp & mask;
            uint64_t t = k & (me << dir);
            for(int i = 1; i <= 5; i++) t |= k & (t << dir);
            moves |= t << dir;
        };
        auto shift_right = [&](int dir, uint64_t mask)
        {
            uint64_t k = opp & mask;
            uint64_t t = k & (me >> dir);
            for(int i = 1; i <= 5; i++) t |= k & (t >> dir);
            moves |= t >> dir;
        };
        shift_left(1, H_MASK), shift_right(1, H_MASK);
        shift_left(8, V_MASK), shift_right(8, V_MASK);
        shift_left(9, D_MASK), shift_right(9, D_MASK);
        shift_left(7, D_MASK), shift_right(7, D_MASK);
        return moves & empty;
    }

    Board make_move(int pos) const
    {
        uint64_t p = 1ULL << pos;
        uint64_t m = me | p, o = opp;
        auto shift_left = [&](int dir, uint64_t mask)
        {
            uint64_t k = opp & mask;
            uint64_t t = k & (p << dir);
            for(int i = 1; i <= 5; i++) t |= k & (t << dir);
            if((t << dir) & me)
            {
                m |= t;
                o &= ~t;
            }
        };
        auto shift_right = [&](int dir, uint64_t mask)
        {
            uint64_t k = opp & mask;
            uint64_t t = k & (p >> dir);
            for(int i = 1; i <= 5; i++) t |= k & (t >> dir);
            if((t >> dir) & me)
            {
                m |= t;
                o &= ~t;
            }
        };
        shift_left(1, H_MASK), shift_right(1, H_MASK);
        shift_left(8, V_MASK), shift_right(8, V_MASK);
        shift_left(9, D_MASK), shift_right(9, D_MASK);
        shift_left(7, D_MASK), shift_right(7, D_MASK);
        return {o, m, !black_turn};
    }

    Board pass() const { return Board(opp, me, !black_turn); }

    bool is_game_over() const
    {
        return get_legal_moves() == 0 && pass().get_legal_moves() == 0;
    }
    int score_diff() const
    {
        return std::popcount(me) - std::popcount(opp); 
    }
    void print() const
    {
        uint64_t black = me, white = opp, moves = get_legal_moves();
        if(!black_turn) std::swap(black, white);
        
        std::cout << "   a b c d e f g h\n";
        for(int i = 0; i < 8; i++)
        {
            std::cout << i + 1 << "  ";
            for(int j = 0; j < 8; j++)
            {
                uint64_t bit = 1ULL << (i * 8 + j);
                if(black & bit) std::cout << "X ";
                else if(white & bit) std::cout << "O ";
                else if(moves & bit) std::cout << "* ";
                else std::cout << ". ";
            }
            std::cout << '\n';
        }
        std::cout << "BLACK(X): " << std::popcount(black) 
        << " | WHITE(O): " << std::popcount(white) 
        << " | TURN: " << (black_turn ? "BLACK(X)" : "WHITE(O)") << '\n';
    }

private:
    static constexpr uint64_t H_MASK = 0x7e7e7e7e7e7e7e7eULL;
    static constexpr uint64_t V_MASK = 0x00ffffffffffff00ULL;
    static constexpr uint64_t D_MASK = 0x007e7e7e7e7e7e00ULL;
};