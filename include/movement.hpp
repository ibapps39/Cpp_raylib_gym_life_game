#pragma once
#include "common.hpp"

inline constexpr Vec2 UP = {0.0f, -1.0f};
inline constexpr Vec2 DOWN = {0.0f, 1.0f};
inline constexpr Vec2 RIGHT = {1.0f, 0.0f};
inline constexpr Vec2 LEFT = {-1.0f, 0.0f};

namespace movement
{
    constexpr unsigned char speed = 250;
    inline Vec2 move_input()
    {
        Vec2 dir = {0};

        if (IsKeyDown(MOV_UP_KEY))
            dir = dir + UP;
        if (IsKeyDown(MOV_DOWN_KEY))
            dir = dir + DOWN;
        if (IsKeyDown(MOV_RIGHT_KEY))
            dir = dir + RIGHT;
        if (IsKeyDown(MOV_LEFT_KEY))
            dir = dir + LEFT;
        return dir;
    }

    inline Vec2 move(const Vec2 pos, const Vec2 direction_unit_vector, const float speed, const float dt)
    {
        return pos + (direction_unit_vector * (speed * dt));
    }
}
