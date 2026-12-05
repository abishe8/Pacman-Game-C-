
#ifndef GHOST_HPP
#define GHOST_HPP

#include "given.hpp"

#include <functional>
#include <string>

class Ghost
{
public:
    using PositionGetter = std::function<Point()>;

    Ghost(
        Pacman const& pacman,
        Point const& position,
        Point const& scatter_point
    );

    Ghost(
        PositionGetter get_player_position,
        PositionGetter get_player_direction,
        Point const& position,
        Point const& scatter_point
    );

    virtual ~Ghost() = default;

    virtual Point get_chase_point() const = 0;
    virtual Point get_scatter_point() const;
    virtual std::string get_color() const = 0;

    void set_position(Point new_position);
    Point get_position() const;

protected:
    Point get_pacman_position() const;
    Point get_pacman_direction() const;

private:
    PositionGetter get_player_position;
    PositionGetter get_player_direction;

    Point position;
    Point const scatter_point;
};

class Blinky : public Ghost
{
public:
    Blinky(
        Pacman const& pacman,
        Point const& position,
        Point const& scatter_point
    );

    Blinky(
        PositionGetter get_player_position,
        PositionGetter get_player_direction,
        Point const& position,
        Point const& scatter_point
    );

    Point get_chase_point() const override;
    Point get_scatter_point() const override;
    std::string get_color() const override;

    bool is_angry() const;
    void set_angry(bool status);

private:
    bool angry;
};

class Pinky : public Ghost
{
public:
    Pinky(
        Pacman const& pacman,
        Point const& position,
        Point const& scatter_point
    );

    Pinky(
        PositionGetter get_player_position,
        PositionGetter get_player_direction,
        Point const& position,
        Point const& scatter_point
    );

    Point get_chase_point() const override;
    std::string get_color() const override;
};

class Clyde : public Ghost
{
public:
    Clyde(
        Pacman const& pacman,
        Point const& position,
        Point const& scatter_point,
        int threshold
    );

    Clyde(
        PositionGetter get_player_position,
        PositionGetter get_player_direction,
        Point const& position,
        Point const& scatter_point,
        int threshold
    );

    Point get_chase_point() const override;
    std::string get_color() const override;

private:
    int const threshold;
};

#endif
