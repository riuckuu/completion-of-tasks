#include "Game.h"

Game::Game(std::string name, int players, double rating) : name(name), players(players), 
                                                           rating(rating) 
{

}  

std::string Game::getName() const
{
    return name;
}

int Game::getPlayers() const
{
    return players;
}
double Game::getRating() const
{
    return rating;
}