#include "common.hpp"
#include "camera.hpp"
#include "game.hpp"
#include "render_game.hpp"
#include "assets.hpp"
#include "assert.h"
#include "misc.hpp"


float CAMERA_MOVEMENT_SPEED = 100.0f;
int EXTERNAL_RESOLUTION_X = INTERNAL_RES_X;
int EXTERNAL_RESOLUTION_Y = INTERNAL_RES_Y;
Vec2i EXTERNAL_RES = { EXTERNAL_RESOLUTION_X, EXTERNAL_RESOLUTION_Y };

int main(void)
{
    const char* title = "MyLife";
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(EXTERNAL_RESOLUTION_X, EXTERNAL_RESOLUTION_Y, title);
    
    
    Player player = player::create("ian");
    
    lvl_t TEST_LEVEL = "test";
    level test_level;

    Game INSTANCE = 
    {
        .player = player,
        .current_level = test_level,
        .mr = render_game::render_setup(INTERNAL_RES, EXTERNAL_RES),
        .dt = 0.0f
    };
    // have to call to load the texture properly
    lvl::load(INSTANCE.current_level, TEST_LEVEL);
    assert(data_integrity_test1(SPRITE_SHEET_PATH) == true);   
    
    // TRACK PHOTO
    Texture2D t = LoadTexture(SPRITE_SHEET, "ian", INTERNAL_RES.x, INTERNAL_RES.y);
    while (!WindowShouldClose())
    {

        if(IsKeyPressed(KEY_ESCAPE)) break;
        //if(IsKeyDown(KEY_LEFT)) INSTANCE.player.width--;
        //if(IsKeyDown(KEY_RIGHT)) INSTANCE.player.width++;
        game::run(INSTANCE);
        //draw_track_photo(t);
    }
    UnloadTexture(t);
    CloseWindow();
    return 0;
}