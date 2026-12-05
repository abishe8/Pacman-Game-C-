
#include "ghost.hpp"

#include <cstdlib>

// ---------- Ghost base class ----------

Ghost::Ghost(
    Pacman const& pacman,
    Point const& position,
    Point const& scatter_point
)
    : Ghost{
        [&pacman]() { return pacman.get_position(); },
        [&pacman]() { return pacman.get_direction(); },
        position,
        scatter_point
      }
{
}

Ghost::Ghost(
    PositionGetter get_player_position,
    PositionGetter get_player_direction,
    Point const& position,
    Point const& scatter_point
)
    : get_player_position{get_player_position},
      get_player_direction{get_player_direction},
      position{position},
      scatter_point{scatter_point}
{
}

void Ghost::set_position(Point new_position)
{
    position = new_position;
}

Point Ghost::get_position() const
{
    return position;
}

Point Ghost::get_pacman_position() const
{
    return get_player_position();
}

Point Ghost::get_pacman_direction() const
{
    return get_player_direction();
}

Point Ghost::get_scatter_point() const
{
    return scatter_point;
}

// ---------- Blinky ----------

Blinky::Blinky(
    Pacman const& pacman,
    Point const& position,
    Point const& scatter_point
)
    : Blinky{
        [&pacman]() { return pacman.get_position(); },
        [&pacman]() { return pacman.get_direction(); },
        position,
        scatter_point
      }
{
}

Blinky::Blinky(
    PositionGetter get_player_position,
    PositionGetter get_player_direction,
    Point const& position,
    Point const& scatter_point
)
    : Ghost{
        get_player_position,
        get_player_direction,
        position,
        scatter_point
      },
      angry{false}
{
}

Point Blinky::get_chase_point() const
{
    return get_pacman_position();
}

Point Blinky::get_scatter_point() const
{
    if (angry)
    {
        return get_chase_point();
    }

    return Ghost::get_scatter_point();
}

std::string Blinky::get_color() const
{
    return "red";
}

bool Blinky::is_angry() const
{
    return angry;
}

void Blinky::set_angry(bool status)
{
    angry = status;
}

// ---------- Pinky ----------

Pinky::Pinky(
    Pacman const& pacman,
    Point const& position,
    Point const& scatter_point
)
    : Pinky{
        [&pacman]() { return pacman.get_position(); },
        [&pacman]() { return pacman.get_direction(); },
        position,
        scatter_point
      }
{
}

Pinky::Pinky(
    PositionGetter get_player_position,
    PositionGetter get_player_direction,
    Point const& position,
    Point const& scatter_point
)
    : Ghost{
        get_player_position,
        get_player_direction,
        position,
        scatter_point
      }
{
}

Point Pinky::get_chase_point() const
{
    return get_pacman_position()
           + get_pacman_direction() * 2;
}

std::string Pinky::get_color() const
{
    return "pink";
}

// ---------- Clyde ----------

Clyde::Clyde(
    Pacman const& pacman,
    Point const& position,
    Point const& scatter_point,
    int threshold
)
    : Clyde{
        [&pacman]() { return pacman.get_position(); },
        [&pacman]() { return pacman.get_direction(); },
        position,
        scatter_point,
        threshold
      }
{
}

Clyde::Clyde(
    PositionGetter get_player_position,
    PositionGetter get_player_direction,
    Point const& position,
    Point const& scatter_point,
    int threshold
)
    : Ghost{
        get_player_position,
        get_player_direction,
        position,
        scatter_point
      },
      threshold{threshold}
{
}

Point Clyde::get_chase_point() const
{
    Point player_position = get_pacman_position();
    Point clyde_position = get_position();

    int dx = player_position.x - clyde_position.x;
    int dy = player_position.y - clyde_position.y;

    int distance = std::abs(dx) + std::abs(dy);

    if (distance > threshold)
    {
        return player_position;
    }

    return get_scatter_point();
}

std::string Clyde::get_color() const
{
    return "orange";
}
