#pragma once

#include "globals.hpp"

namespace lichess
{
    struct Game
    {
        std::string id;
        std::string name;
        std::string fen;
        bool isEngineWhite;
    };

    struct Challenge
    {
        std::string id;
        std::string name;
    };

    template <typename T>
    struct MUIList : public std::vector<T>
    {
        uint16_t get_cnt(void *data)
        {
            return this->size();
        }
        const char *get_str(void *data, uint16_t index)
        {
            if ((this->size() == 0) || (index > this->size() - 1))
                return "\0";
            return (*this)[index].name.c_str();
        }
    };

    inline MUIList<Game> games{};
    inline MUIList<Challenge> challenges{};

    inline uint16_t challenges_get_cnt(void *data) { return challenges.get_cnt(data); }
    inline const char *challenges_get_str(void *data, uint16_t index) { return challenges.get_str(data, index); }

    inline uint16_t games_get_cnt(void *data) { return games.get_cnt(data); }
    inline const char *games_get_str(void *data, uint16_t index) { return games.get_str(data, index); }

    inline uint16_t friends_get_cnt(void *data) { return accounts[account_selection].friends.size(); }
    inline const char *friends_get_str(void *data, uint16_t index)
    {
        if (index > accounts[account_selection].friends.size() - 1)
            return "\0";
        return accounts[account_selection].friends[index].c_str();
    }

    void fetch_challenges();
    void fetch_games();
}