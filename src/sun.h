#ifndef sun_h 
#define sun_h 
#include <stdbool.h>
#include <stdio.h>
#include "raylib.h"
#define max_sun 10 
#define sun_card_size 0.1f 
typedef struct {
    Vector2 pos ; 
    bool active ; 
    float speed ; 
    float life_time ; 
} falling_sun ; 
extern Texture2D sun_tex ;
extern falling_sun suns[max_sun] ; 
extern int sun_amount ; 
void sun_amou(int start_sun) ; 
void draw_sun();
void init_sun();
void creat_new_sun();
void draw_falling_sun();
void update_falling_sun(float delta);
void creat_sun_5(float delta);
void sun_card() ; 
void creat_sun_from_flower(Vector2 pos) ;
float ep4_survival_time(float delta , bool reset) ;
#endif 