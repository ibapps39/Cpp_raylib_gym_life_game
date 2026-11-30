#pragma once

#include "common.hpp"
#include "player.hpp"
#include "level.hpp"
#include "assets.hpp"
#include "interface.hpp"
#include "anim.hpp"

typedef struct MASTER_RENDER
{
    Rectangle src;
    Rectangle dst;
    RenderTexture2D master_texture;
} master_render;

namespace render_game
{

    void draw(Player &p)
    {
        Rectangle src = {};
        src.x = p.ssr.x;
        src.y = p.ssr.y;
        src.width = p.ssr.width;
        src.height = p.ssr.height;
        
        Rectangle dst = {};
        dst.x = p.pos.x;
        dst.y = p.pos.y;
        dst.width = p.width;
        dst.height = p.height;

        DrawTexturePro(p.sprite_sheet, src, dst, {0.0f, 0.0f}, 0, WHITE);
    }
    void draw(Level &l)
    {
        DrawTexture(l.tex, 0, 0, WHITE);
    }
    void update_ssr(Rectangle& ssr, Vec2 dir)
    {
        ssr.width = fabsf(ssr.width) * (dir.x);
    }
    master_render render_setup(const Vec2i internal_res, const Vec2i output_res = EXTERNAL_RES)
    {
        master_render mr;
        mr.master_texture = LoadRenderTexture(internal_res.x, internal_res.y);
        mr.src = {
            .x = 0,
            .y = 0,
            .width = internal_res.x * 1.0f,
            .height = -1.0f * internal_res.y};
        mr.dst = {
            .x = 0,
            .y = 0,
            .width = 1.0f * output_res.x,
            .height = 1.0f * output_res.y};
        return mr;
    }
    void update(master_render &mr)
    {
        EXTERNAL_RES = {GetScreenWidth(), GetScreenHeight()};
        mr.dst.width = EXTERNAL_RES.x;
        mr.dst.height = EXTERNAL_RES.y;
    }
    void render(master_render &mr, level &l, Player &player, bool& inventory_state)
    {
        
        if (IsWindowResized()) { update(mr); }
        // assemble/compose texture
        BeginTextureMode(mr.master_texture);
            draw(l);
            draw(player);
            INTERFACE:
            if (inventory_state) { interface::draw(player); }
        EndTextureMode();

        // draw the renderingtexture2d
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(mr.master_texture.texture, mr.src, mr.dst, {0, 0}, 0, WHITE);
        EndDrawing();
    }
}