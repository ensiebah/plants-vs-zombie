#include "raylib.h"
#include "plants.h"
#include "zombie_cutter.h"
#include "sun.h"
#include "background.h"
#include <stdio.h>
#include <math.h>
Texture2D sunflower_tex[SUNFLOWER_FRAMES];
Texture2D pea_tex[PEA_FRAMES];
Texture2D chomper_tex ; 
Texture2D roze_tex; 
Texture2D potato_tex ;
Texture2D felfel_tex ; 
Rectangle roze_frame[ROZE_FRAMES] ; 
plant_type selected_plant = plant_none ; 
plant plants[max_plant] ;
bullet bull[max_bullet] ;  
float sunflower_cooldown = 0.0f ; 
float pea_cooldown = 0.0f ; 
float chomper_cooldown  = 0.0f ; 
float roze_cooldown = 0.0f  ;
float potato_cooldown = 0.0f ;
float felfel_cooldown = 0.0f ;
void load_plant_textures() {
    for (int i = 0; i < SUNFLOWER_FRAMES; i++) {
        char path[128];
        sprintf(path,
            "sprites/animation/sunflower/frame_%02d_delay-0.03s.png", i);
        sunflower_tex[i] = LoadTexture(path);
    }

    for (int i = 0; i < PEA_FRAMES; i++) {
        char path[128];
        sprintf(path,
            "sprites/animation/peashutter/frame_%d_delay-0.1s.png", i);
        pea_tex[i] = LoadTexture(path);
    }
    chomper_tex = LoadTexture("sprites/Textures/chomper.png") ;
    roze_tex = LoadTexture("sprites/Textures/roze.png");
    potato_tex = LoadTexture("sprites/Textures/NicePng_potatoe-png_4230760.png") ;
    felfel_tex = LoadTexture("sprites/Textures/FELFEL.png")   ; 
}
void update_plant_animation(plant *p, float delay, int max_frames, float delta , int num_zomb , zombie zombs[] ) {
    if (!p->alive) return;
    if (p->type != PLANT_ROZE){
         p->frame_counter += delta;
    if (p->frame_counter >= delay) {
        p->frame = (p->frame + 1) % max_frames;
        p->frame_counter = 0;
    }
    }
    else if (p->type == PLANT_ROZE){
        p->frame_counter += delta;
        if (p->frame_counter >= ROZE_FRAME_DELAY){
            p->frame = (p->frame +1) % ROZE_FRAMES ; 
            p->frame_counter = 0;
        }
    }
   
    p->time_shooter += delta ; 
    if (p->type == plant_sunflower && !is_night){
        p->sun_timer+=delta ; 
        if (p->sun_timer >= SUNFLOWER_PRODUCE_DELAY){
            creat_sun_from_flower(p->pos) ; 
            p->sun_timer = 0 ; 
        }
    }
    else if (p->type == PLANT_PEA){
        if (zombie_in_lane(p->lane , num_zomb , zombs) && p->time_shooter >= PEA_SHOOT_DELAY){
            shoot_pea(p) ; 
            p->time_shooter = 0 ; 
        }
    }
    else if (p->type == PLANT_CHOMPER){
        p->life_time -= delta ; 
        if (p->life_time <= 0){
            p->alive = false ;   
        }
    }
    else if (p->type == PLANT_FELEFEL)
{
    p->jalapeno_timer += delta;

    if (p->jalapeno_timer >= 3.0f && !p->jalapeno_exploded)
    {
      jalapeno_kill_lane_all_safe(p->lane,
                            MAX_SURVIVAL_ZOMB, zomb,
                            MAX_SURVIVAL_ZOMB, thinker);

        p->jalapeno_exploded = true;
        p->alive = false ; 
    }
}
    else if (p->type == PLANT_ROZE){
        p->life_time -= delta ;
        if  (p->life_time > 0 ){
            roze_effect(p , delta) ; 
            p->buff_active = true  ; 
        }
        else if(p->life_time <=0 && p->buff_active) {
            remove_roze_effect(p ) ; 
            p->buff_active = false ; 
            p->alive = false ;         
    }
}
 else if (p->type == PLANT_POTATO)
{
    p->potato_timer += delta;
    if (p->potato_state == POTATO_GROWING && p->potato_timer >= 5.0f)
    {
        p->potato_state = POTATO_ARMED;
    }
    if (p->potato_state == POTATO_ARMED)
    {
        for (int i = 0; i < num_zomb; i++)
        {
            if (!zombs[i].alive) continue;
            if (zombs[i].lane == p->lane &&
                (int)((zombs[i].pos.x) / 100) == p->col)
            {
                explode_potato(p, num_zomb, zombs);
               
                break;
            }
        }
    }
}

}
void update_bullet(float delta , int num_zomb , zombie zomb[]){
    for (int i = 0 ; i < max_bullet ; i++){
        if (bull[i].active){
            bull[i].pos.x += bull[i].speed * delta ; 
            for (int j = 0 ; j < num_zomb ; j++){
                if (zomb[j].alive && zomb[j].lane == bull[i].lane && bull[i].pos.x >= zomb[j].pos.x &&
                fabs(bull[i].pos.y - zomb[j].pos.y) < 40  &&    
                bull[i].pos.x <= zomb[j].pos.x + 80){
                    zomb[j].health -= PEA_DAMAGE ;
                    bull[i].active = false ; 
                    if (zomb[j].health <= 0) {
                        zomb[j].alive = false ;
                        PlaySound(kill_zomb); 
                    }
                    break ; 
                }
            }
            if (bull[i].pos.x > 800){
                bull[i].active = false ; 
            }
        }
    }
}
void draw_sunflower(plant *p) {
    if (p->alive) {
        DrawTexture(
            sunflower_tex[p->frame],
            p->pos.x,
            p->pos.y,
            WHITE
        );
    }
}
void draw_felfel(plant *p){
     if (!p->alive) return ; 
    float wobble = sin(GetTime() *5) *2 ; 
    float scale = 0.08f + 0.01f * sin(GetTime() * 3 ) ; 
    DrawTextureEx(felfel_tex ,
        (Vector2){p->pos.x , p->pos.y + wobble} , 
        0.0f , 
        scale , 
        WHITE 
    ) ; 
}
void draw_roze(plant *p){
    if (!p->alive) return ; 
    float wobble = sin(GetTime() *5) *2 ; 
    float scale = 0.07f + 0.005f * sin(GetTime() * 3 ) ; 
    DrawTextureEx(roze_tex ,
        (Vector2){p->pos.x , p->pos.y + wobble} , 
        0.0f , 
        scale , 
        WHITE 
    ) ; 
    
}
void draw_pea(plant *p){
    if (p->alive) {
        DrawTexture(
            pea_tex[p->frame],
            p->pos.x,
            p->pos.y,
            WHITE
        );
    }
}
void draw_bullet(){
    for (int  i = 0 ; i < max_bullet ; i++){
        if (bull[i].active){
            if (bull[i].on_fire){
                DrawCircleV(bull[i].pos , 10 , RED) ; 
            }
            else{
                DrawCircleV(bull[i].pos , 10 , GREEN) ; 
            }
            
        }
    }
}
void draw_chomper(plant *p){
    if (!p->alive) return ; 
    float wobble = sin(GetTime() *5) *2 ; 
    float scale = 0.1f + 0.003f * sin(GetTime() * 3 ) ; 
    DrawTextureEx(chomper_tex ,
        (Vector2){p->pos.x , p->pos.y - wobble - 25} , 
        0.0f , 
        scale , 
        WHITE 
    ) ; 
}
void draw_potato(plant *p){
    if (!p->alive)return ; 
    float wobble = sin(GetTime() *5) *2 ; 
    float scale = 0.05f + 0.005f * sin(GetTime() * 3 ) ; 
    DrawTextureEx(potato_tex ,
        (Vector2){p->pos.x , p->pos.y + wobble} , 
        0.0f , 
        scale , 
        WHITE 
    ) ; 
}
void plant_roze(int lane , int col){
    for (int  i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
            plants[i].alive = true ; 
            plants[i].lane = lane ; 
            plants[i].col = col ; 
            plants[i].pos.x = col * 100 ; 
            plants[i].pos.y =  lane * 100 ; 
            plants[i].frame = 0 ; 
            plants[i].frame_counter = 0 ; 
            plants[i].type = PLANT_ROZE ; 
            plants[i].life_time = 10.0f ; 
            plants[i].health = 150 ; 
            plants[i].max_health = 150 ; 
            plants[i].buff_active = false ;
            for (int j = 0 ; j < max_plant ; j++){
                if (plants[j].alive && plants[j].type == PLANT_PEA &&
                plants[j].lane == lane){
                    plants[j].fire_buff = true ; 
                }
            }
            return ; 
        }
    }
}
void plant_felfel(int lane , int col){
     for (int  i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
           plants[i].alive = true;
            plants[i].lane = lane;
            plants[i].col = col;
            plants[i].pos.x = col * 100;
            plants[i].pos.y = lane * 100;
            plants[i].frame = 0;
            plants[i].frame_counter = 0;
            plants[i].type = PLANT_FELEFEL;
            plants[i].health = 9999;          
            plants[i].max_health = 9999;
            plants[i].jalapeno_timer = 0.0f;
            plants[i].jalapeno_exploded = false;
            return;
        }
    }

}
void plant_sun(int lane , int col){
    for (int i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
            plants[i].alive = true ; 
            plants[i].lane = lane ; 
            plants[i].col = col ; 
            plants[i].pos.x = col * 100 ; 
            plants[i].pos.y = lane * 100 ; 
            plants[i].frame = 0 ; 
            plants[i].frame_counter = 0 ; 
            plants[i].type  = plant_sunflower ;
            plants[i].sun_timer = 0 ; 
            plants[i].health = 100 ; 
            plants[i].max_health = 150 ; 
            return ;  
        }
    }
}
void plant_pea(int lane , int col){
    for (int  i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
            plants[i].alive = true ; 
            plants[i].lane = lane ; 
            plants[i].col = col ; 
            plants[i].pos.x = col * 100 ; 
            plants[i].pos.y = lane * 100 ; 
            plants[i].frame = 0 ; 
            plants[i].frame_counter = 0 ; 
            plants[i].frame_timer = PEA_FRAME_DELAY ; 
            plants[i].type = PLANT_PEA  ; 
            plants[i].time_shooter = 0 ;
            plants[i].health = 175 ; 
            plants[i].max_health = 150 ;
            plants[i].fire_buff  = false ; 
            for (int j = 0 ; j < max_plant ; j++){
                if (plants[j].alive && plants[j].type == PLANT_ROZE && 
                plants[j].lane == plants[i].lane){
                    plants[i].fire_buff = true ; 
                    break ; 
                }
            } 
            return ; 
        }
    }
}
void plant_chomper(int lane , int col){
    for (int  i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
            plants[i].alive  = true ; 
            plants[i].col = col ; 
            plants[i].lane  = lane ; 
            plants[i].pos.x = col * 100 ; 
            plants[i].pos.y = lane * 100 ; 
            plants[i].frame = 0 ; 
            plants[i].frame_counter = 0 ; 
            plants[i].type = PLANT_CHOMPER ; 
            plants[i].life_time = 20.0f ; 
            plants[i].health = 150 ; 
            return ; 
        }
    }
}
void plant_potato(int lane , int col){
    for (int  i = 0 ; i < max_plant ; i++){
        if (!plants[i].alive){
            plants[i].alive  = true ; 
            plants[i].col = col ; 
            plants[i].lane  = lane ; 
            plants[i].pos.x = col * 100 ; 
            plants[i].pos.y = lane * 100 ; 
            plants[i].frame = 0 ; 
            plants[i].frame_counter = 0 ; 
            plants[i].type = PLANT_POTATO ;  
            plants[i].health = 150 ; 
            plants[i].potato_timer = 0;
            plants[i].potato_state = 0;   
            plants[i].frame = 0;
            plants[i].frame_counter = 0;
            return ; 
        }
    }
}
void sunflower_card(){
    Rectangle sun_rect = {320 , 20 , 80 , 80} ; 
    bool sunflower_ready = sun_amount >= SUNFLOWER_COST && sunflower_cooldown <= 0 ; 
    Color card_color = (sunflower_ready) ? RAYWHITE : GRAY;
    DrawRectangle(320 , 20 , 80 , 80 , card_color) ; 
    DrawTextureEx(sunflower_tex[0] ,
         (Vector2) {320 ,15} ,
          0.0f ,
          0.9f , 
           WHITE) ; 
    DrawText("50" , 355 , 5 , 20 , BLACK) ; 
     if (sunflower_ready && CheckCollisionPointRec(GetMousePosition() , sun_rect) && 
     IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = plant_sunflower ; 
         }
}
void roze_card(){
     Rectangle roze_rect = {420 , 20 , 80 , 80} ; 
    bool roze_ready = sun_amount >= ROZE_COST &&roze_cooldown<=0 ; 
    Color card_color = (roze_ready) ? RAYWHITE : GRAY;
    DrawRectangle(420 , 20 , 80 , 80 , card_color) ;
    DrawTextureEx(roze_tex ,
         (Vector2) {430 ,15} ,
          0.0f ,
          0.065f , 
           WHITE) ; 
    DrawText("175" , 455, 5 , 20 , BLACK) ; 
    if (roze_ready && CheckCollisionPointRec(GetMousePosition() , roze_rect) &&
    IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = PLANT_ROZE ; 
         } 
}
void pea_card(){
    Rectangle pea_rect = {120 , 20 , 80 , 80} ; 
    bool pea_ready = sun_amount >= PEA_COST && pea_cooldown <= 0 ; 
    Color card_color = (pea_ready) ? RAYWHITE : GRAY;
    DrawRectangle(120 , 20 , 80 , 80 , card_color) ;
    DrawTexture(pea_tex[0] , 130 , 22 , WHITE) ; 
    DrawText("100" , 155 , 5 , 20 , BLACK) ; 
    if (pea_ready && CheckCollisionPointRec(GetMousePosition() , pea_rect) &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = PLANT_PEA ; 
         } 
}
void chomper_card(){
    Rectangle chomper_rect = {220 , 20 , 80 , 80} ; 
    bool chomper_ready = sun_amount >= CHOMPER_COST &&chomper_cooldown<=0 ; 
    Color card_color = (chomper_ready) ? RAYWHITE : GRAY;
    DrawRectangle(220 , 20 , 80 , 80 , card_color) ;
    DrawTextureEx(chomper_tex ,
         (Vector2) {220 ,0} ,
          0.0f ,
          0.09f , 
           WHITE) ; 
    DrawText("150" , 255, 5 , 20 , BLACK) ; 
    if (chomper_ready && CheckCollisionPointRec(GetMousePosition() , chomper_rect) &&
    IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = PLANT_CHOMPER ; 
         } 
}
void potato_card(){
    Rectangle potato_rect = {520 , 20 , 80 , 80} ; 
    bool potato_ready = sun_amount >= POTATO_COST && potato_cooldown <= 0 ; 
    Color card_color = (potato_ready) ? RAYWHITE : GRAY;
    DrawRectangle(520 , 20 , 80 , 80 , card_color) ; 
    DrawTextureEx(potato_tex ,
         (Vector2) {520 ,17} ,
          0.0f ,
          0.05f , 
           WHITE) ; 
    DrawText("50" , 555 , 5 , 20 , BLACK) ; 
     if (potato_ready && CheckCollisionPointRec(GetMousePosition() , potato_rect) && 
     IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = PLANT_POTATO ; 
         }
}
void felfel_card(){
    Rectangle felfel_rect = {620 , 20 , 80 , 80} ; 
    bool felfel_ready = sun_amount >= FELFEL_COST && felfel_cooldown <= 0 ; 
    Color card_color = (felfel_ready) ? RAYWHITE : GRAY;
    DrawRectangle(620 , 20 , 80 , 80 , card_color) ; 
    DrawTextureEx(felfel_tex ,
         (Vector2) {620 ,10} ,
          0.0f ,
          0.08f , 
           WHITE) ; 
    DrawText("50" , 655 , 5 , 20 , BLACK) ; 
     if (felfel_ready && CheckCollisionPointRec(GetMousePosition() , felfel_rect) && 
     IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selected_plant = PLANT_FELEFEL ; 
         }
}
void select_plant(){
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 m = GetMousePosition() ; 
            if (m.y <= 100) return ; 
            int col = m.x / 100 ; 
            int lane = (m.y)/100 ; 
            if (lane >= 1 && lane <=
                5 && col>=0 && col < 9){
                if (is_cell_occupied(lane , col))
                    return ;

                else if (selected_plant == plant_none)
                    return ;

                if (selected_plant == plant_sunflower){
                    DrawRectangleLines(320 , 20 , 80  , 80 , BLACK) ; 
                    if (sun_amount >= SUNFLOWER_COST){
                        plant_sun(lane , col) ; 
                        sun_amount -= SUNFLOWER_COST ; 
                        sunflower_cooldown = SUNFLOWER_COOLDOWN_TIME ;
                        PlaySound(plant_place);

                    }
                
            }
                if (selected_plant == PLANT_PEA){
                    DrawRectangleLines(120 , 20 , 80  , 80 , BLACK) ;
                    if (sun_amount >= PEA_COST){
                        plant_pea(lane , col);
                        sun_amount -= PEA_COST;
                        pea_cooldown = PEA_COOLDOWN_TIME;
                        PlaySound(plant_place);
                    }

                }
                if (selected_plant == PLANT_FELEFEL){
                    DrawRectangleLines(620 , 20 , 80  , 80 , BLACK) ;
                    if (sun_amount >= FELFEL_COST){
                        plant_felfel(lane , col);
                        sun_amount -= FELFEL_COST;
                        felfel_cooldown = FELFEL_COOLDOWN_TIME;
                        PlaySound(plant_place);
                    }

                }
                if (selected_plant == PLANT_CHOMPER){
                    DrawRectangleLines(220 , 20 , 80  , 80 , BLACK) ;
                    if (sun_amount >= CHOMPER_COST){
                        plant_chomper(lane , col);
                        sun_amount -= CHOMPER_COST;
                        chomper_cooldown = CHOMPER_COOLDOWN_TIME;
                        PlaySound(plant_place);
                    }

                }
                if (selected_plant == PLANT_ROZE){
                    DrawRectangleLines(420 , 20 , 80  , 80 , BLACK) ;
                    if (sun_amount >= ROZE_COST){
                        plant_roze(lane , col);
                        sun_amount -= ROZE_COST;
                        roze_cooldown = ROZE_COOLDOWN_TIME;
                        PlaySound(plant_place);
                    }

                }
                 if (selected_plant == PLANT_POTATO){
                    DrawRectangleLines(520 , 20 , 80  , 80 , BLACK) ; 
                    if (sun_amount >= POTATO_COST){
                        plant_potato(lane , col) ; 
                        sun_amount -= POTATO_COST ; 
                        potato_cooldown = POTATO_COOLDOWN_TIME ;
                        PlaySound(plant_place);
                    }     
            }
                selected_plant = plant_none ; 
            }
        }
}
void plant_frame(float delta ,int  num_zomb , zombie zombs[]){
    for (int i = 0 ;  i < max_plant ; i++){
        if (!plants[i].alive) continue ; 
            if (plants[i].type == plant_sunflower){
                update_plant_animation(&plants[i] , SUNFLOWER_FRAME_DELAY, SUNFLOWER_FRAMES, delta , num_zomb  , zombs);
                draw_sunflower(&plants[i]);
            }
            else if (plants[i].type == PLANT_PEA){
                update_plant_animation(&plants[i] , PEA_FRAME_DELAY, PEA_FRAMES, delta , num_zomb ,zombs);
                draw_pea(&plants[i]) ; 
            }
            else if (plants[i].type == PLANT_CHOMPER){
                update_plant_animation(&plants[i] , 0 , 1 , delta , num_zomb ,zombs ) ; 
                draw_chomper(&plants[i]);
            }
            else if (plants[i].type == PLANT_ROZE){
                update_plant_animation(&plants[i] , ROZE_FRAME_DELAY , ROZE_FRAMES , delta , num_zomb ,zombs ) ; 
                draw_roze(&plants[i]);
            }
            else if (plants[i].type == PLANT_POTATO){
                update_plant_animation(&plants[i] , 0 , 1 , delta , num_zomb ,zombs ) ; 
                draw_potato(&plants[i]);
            }
            else if (plants[i].type == PLANT_FELEFEL){
                update_plant_animation(&plants[i] , 0 , 1 , delta , num_zomb ,zombs ) ; 
                draw_felfel(&plants[i]);
            }
            
        }
} 
void shoot_pea(plant *p){
    for (int  i = 0 ; i < max_bullet ; i++ ){
        if (!bull[i].active){
            bull[i].active = true ; 
            bull[i].lane = p->lane ; 
            bull[i].pos.x = p->pos.x +  50; 
            bull[i].pos.y = p->pos.y + 25 ; 
            bull[i].speed = p->fire_buff ? 240.0f : 200.0f ; 
            bull[i].on_fire = p->fire_buff ;
            PlaySound(pea_shoot);
            return ; 
        }
    }
}
bool is_cell_occupied(int lane , int col){
    for (int  i = 0 ; i < max_plant ; i++){
        if (plants[i].alive && plants[i].lane  == lane && plants[i].col == col){
            return true ;
        }
    }
    return false ; 
}
void update_cooldown(float delta){
    if (sunflower_cooldown > 0 ){
        sunflower_cooldown -= delta ; 
    }
    if (pea_cooldown > 0 ){
        pea_cooldown -= delta ; 
    }
    if (chomper_cooldown > 0){
        chomper_cooldown -= delta ; 
    }
    if (roze_cooldown > 0){
        roze_cooldown -= delta ; 
    }
     if (potato_cooldown > 0){
        potato_cooldown -= delta ; 
    }
    if (felfel_cooldown >0){
        felfel_cooldown -= delta ; 
    }
}
void chomper_effect(int num_zomb , zombie zomb[]){
    for (int  i = 0 ; i < num_zomb ; i++){
        if (!zomb[i].alive){
            zomb[i].speed = zomb[i].base_speed ; 
            zomb[i].slowed = false ; 
            continue ;
            
        }  
        bool chomper_exists = false ; 
        for (int  j = 0 ; j < max_plant ; j++){
            if (zomb[i].alive && plants[j].type == PLANT_CHOMPER &&
                 plants[j].lane == zomb[i].lane ){
                    chomper_exists = true  ;
                    break ;  
                 }
        }
        zomb[i].slowed  = chomper_exists ; 
    }
}
void roze_effect(plant *p , float delta ){
     for (int  i = 0 ; i < max_plant ; i++){
                if (plants[i].lane == p->lane && plants[i].alive){
                    plants[i].health += plants[i].health * 0.1f * delta ; 
                    if (plants[i].health > plants[i].max_health){
                        plants[i].health = plants[i].max_health ; 
                    }
                }
            }
            }  
void remove_roze_effect(plant *p ){
                for (int  i =0 ; i < max_plant ; i++){
                        if (plants[i].lane == p->lane && plants[i].alive && plants[i].type == PLANT_PEA){
                            plants[i].fire_buff = false;
                        }
                }
}
void explode_potato(plant *p, int num_zomb, zombie zombs[])
{
    for (int i = 0; i < num_zomb; i++)
    {
        if (!zombs[i].alive) continue;

        int zomb_col = (int)((zombs[i].pos.x) / 100);
        if (zombs[i].lane == p->lane &&
            zomb_col == p->col)
        {
            zombs[i].alive = false;
        }
    }
    create_explosion(p->pos);
    PlaySound(potato);  
    p->alive = false; 
}
void create_explosion(Vector2 pos)
{
    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        if (!explosions[i].active)
        {
            explosions[i].active = true;
            explosions[i].center = (Vector2){pos.x + 50, pos.y + 50};
            explosions[i].radius = 10;
            explosions[i].timer = 0;
            break;
        }
    }
}
void update_explosions(float delta)
{
    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        if (!explosions[i].active) continue;

        explosions[i].timer += delta;
        explosions[i].radius += 300 * delta; 

        if (explosions[i].timer >= 0.4f)
        {
            explosions[i].active = false;
        }
    }
}
void draw_explosions()
{
    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        if (!explosions[i].active) continue;

        float alpha = 1.0f - (explosions[i].timer / 0.4f);

        Color c = (Color){255, 140, 0, (unsigned char)(alpha * 255)};
        DrawCircleV(explosions[i].center, explosions[i].radius, c);
    }
}
void jalapeno_kill_lane_all_safe(int lane,
                                int num_zomb, zombie zombs[],
                                int num_thinker, zombie thinker[])
{
    for (int i = 0; i < num_zomb; i++)
    {
        if (!zombs[i].alive) continue;
        if (zombs[i].lane == lane)
        {
            zombs[i].alive = false;
        }
    }

    for (int i = 0; i < num_thinker; i++)
    {
        if (!thinker[i].alive) continue;
        if (thinker[i].lane == lane)
        {
            thinker[i].alive = false;
        }
    }

    PlaySound(potato);
}