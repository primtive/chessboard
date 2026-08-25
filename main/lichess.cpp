#include "network.hpp"
#include "lichess.hpp"
#include "nlohmann/json.hpp"

using nlohmann::json;

void lichess::fetch_challenges()
{
    challenges.clear();
    std::string res = httpGET("/api/challenge");
    for (auto &challenge : json::parse(res)["in"])
    {
        challenges.push_back(
            Challenge{
                challenge["id"],
                challenge["challenger"]["id"].get<std::string>(),
            });
    }
}

void lichess::fetch_games()
{
    games.clear();
    std::string res = httpGET("/api/account/playing");
    for (auto &game : json::parse(res)["nowPlaying"])
    {
        games.push_back(
            Game{
                game["gameId"],
                game["opponent"]["username"].get<std::string>(),
                game["fen"],
                game["color"].get<std::string>() != "white", // Для engine наоборот
            });
    }
}