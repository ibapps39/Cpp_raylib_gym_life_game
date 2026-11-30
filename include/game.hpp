#pragma once
#include "common.hpp"
#include "camera.hpp"
#include "movement.hpp"
#include "player.hpp"
#include "render_game.hpp"
#include "level.hpp"
#include <iostream>
typedef struct GAME
{  
    bool isMenuOpen{false};
    float dt;
    double play_time{0};
    level current_level;
    Player player;
    MASTER_RENDER mr;
} Game;

namespace game 
{

    const unsigned char IDLE_T_MIN = 10;
    void run(Game& g) 
    {   
        META:
            EXTERNAL_RES = {GetScreenWidth(), GetScreenHeight()};
            const double et = GetTime();
            static double idle_t = 0.0f;
            g.dt = GetFrameTime();
            const Vec2 player_prev_pos = g.player.pos;
        MOVE:
            g.player.dir = movement::move_input();
            g.player.pos = movement::move(g.player.pos, g.player.dir, movement::speed, g.dt);
            g.player.isPlayerDisplacing = Vector2DistanceSqr(g.player.pos, player_prev_pos) <= 0.1f;
            g.player.isPlayerMoving = true; // placeholder value on state
            if(IsKeyPressed(INV_KEY)) g.isMenuOpen = !g.isMenuOpen;
        ANIMATE:
        g.player.current_animation = IDLE;
        if(IsKeyDown(MOV_LEFT_KEY) || IsKeyDown(MOV_RIGHT_KEY)) anim::sprite_sheet::animate(g.player.ssr, g.player.frame_state, IAN_IDLE, MOV_DOWN_KEY, g.dt);
        RENDER:
            render_game::update_ssr(g.player.ssr, g.player.dir);
            render_game::render(g.mr, g.current_level, g.player, g.isMenuOpen);
    }
}