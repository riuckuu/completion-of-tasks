#pragma once
#include <string>

class Game
{
    private:
    std::string name;
    int players;
    double rating;

    public:
    Game(std::string name, int players, double rating);

    int getPlayers() const;
    double getRating() const;
    std::string getName() const;
};