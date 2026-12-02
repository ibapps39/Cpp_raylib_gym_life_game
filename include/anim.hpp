#pragma once
#include "common.hpp"
#include "assets.hpp"
#include <map>
#include <array>
#include <vector>

using SpriteSheetRectangle = Rectangle;
using ssr = SpriteSheetRectangle;

typedef enum ANIM_TYPES
{
    STILL,
    IDLE,
    WALK,
    RUN,
    RUN_BACK
} anim_t;
static const unsigned char n_anim = 5;

inline anim_t determine_animation(bool disp)
{
        if(SHIFT_DOWN && disp)
        {
            return RUN;
        }
        if(disp)
        {
            return WALK;
        }
        return IDLE;
}
typedef struct FRAME_VECTOR
{
    float x_start;
    float x_end;
} fv;
typedef struct AnimSpriteSheet
{
    anim_t type;
    unsigned char n_frames;
    // x_start, x_end
    std::vector<fv> frames;
    float frame_timing;
    float row;
} AnimSpriteSheet;

typedef struct AnimState
{
    int   frame = 0;
    float timer = 0.0f;
} AnimState;
constexpr int ANIMATION_START_X = 10;
AnimSpriteSheet IAN_STILL
{
    .type = IDLE,
    .n_frames = 1,
    .frames = {
        {ANIMATION_START_X,47},
    },
    .frame_timing = 0.0f,
    .row = 11
};
AnimSpriteSheet IAN_IDLE
{
    .type = IDLE,
    .n_frames = 8,
    .frames = {
        {ANIMATION_START_X,47},
        {94,120},
        {147,168},
        {190,215},
        {317,342},
        {387,413},
        {433,456},
        {488,511}
    },
    .frame_timing = 0.12f,
    .row = 11
};
AnimSpriteSheet IAN_WALK = IAN_IDLE;
AnimSpriteSheet IAN_RUN 
{
    .type = RUN,
    .n_frames = 8,
    .frames = {
        {ANIMATION_START_X,47},
        {94,120},
        {147,168},
        {190,215},
        {317,342},
        {387,413},
        {433,456},
        {488,511}
    },
    .frame_timing = 0.12f,
    .row = 413
};
AnimSpriteSheet IAN_RUN_BACK
{
    .type = RUN,
    .n_frames = 8,
    .frames = {
        {12,47},
        {94,120},
        {147,168},
        {190,215},
        {317,342},
        {387,413},
        {433,456},
        {488,511}
    },
    .frame_timing = 0.12f,
    .row = 513
};
typedef enum CHARACTERS
{
    IAN
} ppl;
std::map<std::string, ppl> peeps = {{"ian", IAN}};
constexpr unsigned char people_count = 1;
std::array<AnimSpriteSheet, n_anim> ian_animations_array = {IAN_STILL, IAN_IDLE, IAN_WALK, IAN_RUN, IAN_RUN_BACK};
std::array<std::array<AnimSpriteSheet, n_anim>, people_count> peeps_sheets = {ian_animations_array};

AnimSpriteSheet& get_person_anisheet(ppl person, anim_t type)
{
    return peeps_sheets[person][type];
}
ppl get_person(std::string name)
{
    return peeps.at(name);
}

namespace anim
{
        void animate(Rectangle& r, AnimState& ani_state, const AnimSpriteSheet& sheet, const float dt)
        {
            const float ft = sheet.frame_timing;
            ani_state.timer+=dt;

            if(ani_state.timer >= ft)
            {
                ani_state.timer -= sheet.frame_timing;
                ani_state.frame = (ani_state.frame+1) % sheet.n_frames;
            }
            const fv frame = sheet.frames[ani_state.frame];
            r.width = frame.x_end-frame.x_start;
            r.x = frame.x_start;
            r.y = sheet.row;
        }
        
}