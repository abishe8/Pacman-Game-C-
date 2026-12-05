
#include "test_program.hpp"

#include "constants.hpp"

#include <cctype>
#include <iostream>
#include <sstream>

namespace
{
    bool read_point(std::istringstream& input, Point& point)
    {
        int x{};
        int y{};

        if (!(input >> x >> y))
        {
            return false;
        }

        point = Point{x, y};
        return true;
    }
}

// ---------- Constructor ----------

TestProgram::TestProgram()
    : player_position{1, 1},
      player_direction{1, 0},
      ghosts{},
      blinky{nullptr},
      chase_mode{true},
      running{true}
{
    // Create Blinky.
    ghosts.emplace_back(
        new Blinky{
            [this]() { return player_position; },
            [this]() { return player_direction; },
            Point{1, HEIGHT - 2},
            Point{WIDTH - 1, HEIGHT - 1}
        }
    );

    blinky = static_cast<Blinky*>(ghosts.back().get());

    // Create Pinky.
    ghosts.emplace_back(
        new Pinky{
            [this]() { return player_position; },
            [this]() { return player_direction; },
            Point{WIDTH / 2, HEIGHT / 2},
            Point{0, HEIGHT - 1}
        }
    );

    // Create Clyde.
    ghosts.emplace_back(
        new Clyde{
            [this]() { return player_position; },
            [this]() { return player_direction; },
            Point{WIDTH - 2, 2},
            Point{0, 0},
            8
        }
    );
}

// ---------- Main program loop ----------

void TestProgram::run()
{
    display_board();

    std::string line;

    while (running)
    {
        std::cout << "> ";

        if (!std::getline(std::cin, line))
        {
            running = false;
            break;
        }

        handle_command(line);

        if (running)
        {
            display_board();
        }
    }
}

// ---------- Board display ----------

void TestProgram::display_board() const
{
    std::vector<std::string> board(
        HEIGHT,
        std::string(WIDTH * 2, ' ')
    );

    // Draw ghost targets and positions.
    for (std::unique_ptr<Ghost> const& ghost : ghosts)
    {
        char letter = ghost->get_color().at(0);

        char target_letter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(letter))
        );

        char ghost_letter = static_cast<char>(
            std::toupper(static_cast<unsigned char>(letter))
        );

        Point target;

        if (chase_mode)
        {
            target = ghost->get_chase_point();
        }
        else
        {
            target = ghost->get_scatter_point();
        }

        Point position = ghost->get_position();

        // Draw the target in lowercase.
        if (valid_position(target))
        {
            board[target.y][target.x * 2] = target_letter;
        }

        // Draw the ghost in uppercase.
        if (valid_position(position))
        {
            board[position.y][position.x * 2] = ghost_letter;
        }
    }

    // Draw Pacman in the second character of the position.
    if (valid_position(player_position))
    {
        board[player_position.y][player_position.x * 2 + 1] = '@';
    }

    // Print the board from top to bottom.
    std::cout << "+"
              << std::string(WIDTH * 2, '-')
              << "+\n";

    for (int y = HEIGHT - 1; y >= 0; --y)
    {
        std::cout << "|" << board[y] << "|\n";
    }

    std::cout << "+"
              << std::string(WIDTH * 2, '-')
              << "+\n";
}

// ---------- Ghost lookup ----------

Ghost* TestProgram::find_ghost(std::string const& color) const
{
    for (std::unique_ptr<Ghost> const& ghost : ghosts)
    {
        if (ghost->get_color() == color)
        {
            return ghost.get();
        }
    }

    return nullptr;
}

// ---------- Input validation ----------

bool TestProgram::valid_position(Point const& position) const
{
    return position.x >= 0
           && position.x < WIDTH
           && position.y >= 0
           && position.y < HEIGHT;
}

bool TestProgram::valid_direction(Point const& direction) const
{
    return (direction.x == 1 && direction.y == 0)
           || (direction.x == 0 && direction.y == 1)
           || (direction.x == -1 && direction.y == 0)
           || (direction.x == 0 && direction.y == -1);
}

// ---------- Command handling ----------

void TestProgram::handle_command(std::string const& line)
{
    std::istringstream input{line};

    std::string command;
    input >> command;

    if (command.empty())
    {
        return;
    }

    // Quit the program.
    if (command == "quit")
    {
        running = false;
        return;
    }

    // Switch to chase mode.
    if (command == "chase")
    {
        chase_mode = true;
        return;
    }

    // Switch to scatter mode.
    if (command == "scatter")
    {
        chase_mode = false;
        return;
    }

    // Make Blinky angry.
    if (command == "anger")
    {
        blinky->set_angry(true);

        std::cout << "Blinky is angry.\n";
        return;
    }

    Point new_point;

    // Change Pacman's position.
    if (command == "pos")
    {
        if (!read_point(input, new_point))
        {
            std::cout << "Usage: pos x y\n";
            return;
        }

        if (!valid_position(new_point))
        {
            std::cout << "Position is outside the board.\n";
            return;
        }

        player_position = new_point;
        return;
    }

    // Change Pacman's direction.
    if (command == "dir")
    {
        if (!read_point(input, new_point))
        {
            std::cout << "Usage: dir x y\n";
            return;
        }

        if (!valid_direction(new_point))
        {
            std::cout
                << "Direction must be (1,0), (0,1), (-1,0), or (0,-1).\n";
            return;
        }

        player_direction = new_point;
        return;
    }

    // Find a ghost using its colour.
    Ghost* ghost = find_ghost(command);

    if (ghost == nullptr)
    {
        std::cout << "Unknown command: " << command << '\n';
        return;
    }

    // Read the new ghost position.
    if (!read_point(input, new_point))
    {
        std::cout << "Usage: " << command << " x y\n";
        return;
    }

    if (!valid_position(new_point))
    {
        std::cout << "Position is outside the board.\n";
        return;
    }

    ghost->set_position(new_point);
}
