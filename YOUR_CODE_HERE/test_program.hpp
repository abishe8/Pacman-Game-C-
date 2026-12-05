
#ifndef TEST_PROGRAM_HPP
#define TEST_PROGRAM_HPP

#include "ghost.hpp"

#include <memory>
#include <string>
#include <vector>

class TestProgram
{
public:
    TestProgram();

    void run();

private:
    void display_board() const;
    void handle_command(std::string const& line);

    Ghost* find_ghost(std::string const& color) const;

    bool valid_position(Point const& position) const;
    bool valid_direction(Point const& direction) const;

    Point player_position;
    Point player_direction;

    std::vector<std::unique_ptr<Ghost>> ghosts;

    Blinky* blinky;

    bool chase_mode;
    bool running;
};

#endif
