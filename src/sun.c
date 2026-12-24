#include "sun.h"
#include <stdbool.h>
#include <stdio.h>
#include "background.h"
Texture2D sun_tex ; 
int sun_amount  ; 
falling_sun suns[max_sun] ;  
static const float sun_scale = 0.15f ; 
void sun_amou(int start_sun){
        sun_amount = start_sun;  
}
void draw_sun(){
    DrawTexture(sun_tex , 20 , 20 , WHITE) ; 
        DrawText(
            TextFormat("%d" , sun_amount) ,
            30 ,
            75 , 
            20 , 
            BLACK  
        );
}
void init_sun(){
    for (int  i = 0 ; i < max_sun ; i++){
        suns[i].active = false ; 
    }
}
void creat_new_sun(){
    for (int  i = 0 ; i < max_sun ; i++){
        if (!suns[i].active){
            suns[i].active  = true ; 
            suns[i].pos.x = GetRandomValue(100 , 700) ; 
            suns[i].pos.y = -50 ; 
            suns[i].speed = 35 ; 
            suns[i].life_time = 5.0f ; 
            break ;            
        }
}
    }   
void draw_falling_sun(){
    for (int  i = 0 ; i < max_sun ; i++){
        if (suns[i].active){
           DrawTextureEx(
                sun_tex,         
                suns[i].pos,     
                0.0f,            
                0.1f,           
                WHITE
            );
        }
    }
    }  
void update_falling_sun(float delta){
    for (int i = 0 ; i < max_sun ; i++){
        if (suns[i].active){
            suns[i].pos.y += suns[i].speed * delta ; 
            if (suns[i].pos.y >= 600-50){
                suns[i].pos.y = 600-50 ; 
                suns[i].life_time -= delta ; 
                if (suns[i].life_time <= 0 ){
                    suns[i].active = false ; 
                }
            }
            Vector2 m = GetMousePosition() ; 
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
               float sunSize = sun_tex.width * 0.15f;
               Rectangle sun_rect = {
                    suns[i].pos.x,
                    suns[i].pos.y,
                    sunSize,
                    sunSize
    };
                 if (CheckCollisionPointRec(m, sun_rect)){
                    sun_amount += 25;
                    suns[i].active = false ;  
        } 
            }
        }
    }
}     
void creat_sun_5(float delta){
    static float creat_new_sun_timer = 0.0f ; 
        float creat_new_sun_interval = 5.0f ; 
        creat_new_sun_timer += delta ; 
        if (creat_new_sun_timer  >= 5.0f){
            creat_new_sun();
            creat_new_sun_timer = 0.0f ; 
        }
    }
void sun_card(){
    DrawRectangle(20  ,20 , 80 , 80 , RAYWHITE) ; 
    DrawRectangleLines(20 , 20 , 80 , 80 , DARKGRAY) ; 
    DrawTextureEx(
        sun_tex ,
        (Vector2){10 , 10} , 
        0.0f , 
        0.1f , 
        WHITE
    ) ; 
    DrawText(
        TextFormat("%d" , sun_amount) , 
        50 , 
        5 , 
        20 , 
        BLACK
    ) ; 
}
void creat_sun_from_flower(Vector2 pos){
    for (int  i = 0 ; i < max_sun ; i++){
        if (!suns[i].active){
            suns[i].active  = true ; 
            suns[i].pos.x = pos.x +20 ; 
            suns[i].pos.y = pos.y -10 ; 
            suns[i].speed = 0 ; 
            suns[i].life_time = 6.0f ; 
            break ; 
        }
    }
}
float ep4_survival_time(float delta , bool reset){
    static float survival_time = 0.0f ; 
    if (reset){
        survival_time = 0.0f ;
    }
    if (!reset){
        survival_time += delta ; 
    }
    return survival_time ; 
}
