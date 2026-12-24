#include "zombie_cutter.h"
#include "plants.h"
#include "background.h"
#include "raylib.h"
#include "sun.h"
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
Texture2D zombie_tex[zombie_frame] ; 
Texture2D thinker_flag ; 
Texture2D win_lose_tex ;
#define ZOMBIE_SPAWN_GAP 90.0f
#define ZOMBIE_WIDTH 110.0f   
#define ZOMBIE_MIN_GAP 20.0f 
Rectangle thinker_frames[THINKER_FRAME] ; 
cutter cut[5] ; 
zombie zomb[MAX_SURVIVAL_ZOMB] ;
zombie thinker[MAX_SURVIVAL_ZOMB] ; 
lane_info lanes[5] ;  
bool is_day = false ; 
float game_time  ; 
float ep4_best_record = 0.0f;
int alive_zomb_count = 0;
int alive_thinker_count = 0;
void zomb_intialize(int num_zombs ,  zombie zombs[num_zombs]){
    for (int i = 0 ; i < num_zombs ; i++){
        zombs[i].attacking = false;
        zombs[i].pos.x = 800  ; 
        zombs[i].slowed  = false ; 
        zombs[i].base_speed = 6 ; 
        zombs[i].speed = zombs[i].base_speed; 
        zombs[i].health = 100 ; 
        zombs[i].alive = false ; 
        zombs[i].frame = 0 ; 
        zombs[i].frame_timer = 0.1f ; 
        zombs[i].frame_counter = 0.0f ; 
        zombs[i].lane = GetRandomValue(1 , 5); 
        zombs[i].pos.y =zombs[i].lane  * 100 ; 
        zombs[i].attack_timer = 0.0f;
        zombs[i].attack_delay = 1.2f;
        if (i==0){
            zombs[i].spawn_time = 1.0f ; 
        }
        else if (i != 0){
            zombs[i].spawn_time = 15 + i * 11.0f ; 
        }
        
        zombs[i].spawn = false ; 
    }
}
void thinker_intialize(int num_zombs){
    for (int i = 0 ; i < num_zombs ; i++){

        if (i==0){
            thinker[i].spawn_time = 5.0f ; 
        }
        if (i !=0){
            thinker[i].spawn_time = 12 + i * 13.0f ; 
        }
        thinker[i].attacking = false;
        thinker[i].spawn = false ; 
        thinker[i].lane = GetRandomValue(1,5) ; 
        thinker[i].pos.y =  thinker[i].lane  * 100 ; 
        thinker[i].alive = false ;
        thinker[i].frame = 0 ; 
        thinker[i].frame_timer = 0.1f ; 
        thinker[i].frame_counter = 0.0f ; 
         thinker[i].pos.x = 800  ; 
        thinker[i].slowed  = false ; 
        thinker[i].base_speed = 7 ; 
       thinker[i].speed = thinker[i].base_speed; 
        thinker[i].health = 100 ; 
        thinker[i].alive = false ;
        thinker[i].attack_timer = 0.0f;
        thinker[i].attack_delay = 1.2f;
    }
}
void move_zomb(zombie zombs[],
               int count,
               float delta,
               game_state *state,
               int num_thinker_current_level)
{
    for (int i = 0; i < count; i++)
    {
        if (!zombs[i].spawn && game_time >= zombs[i].spawn_time)
        {
            int lane = zombs[i].lane;
            float spawn_x = 800.0f;
            while (is_path_blocked(spawn_x,
                                   lane,
                                   count,
                                   num_thinker_current_level))
            {
                spawn_x += ZOMBIE_SPAWN_GAP;
            }
            zombs[i].alive = true;
            zombs[i].spawn = true;
            zombs[i].pos.x = spawn_x;
            zombs[i].pos.y = lane * 100;
        }
        if (zombs[i].alive)
        {
            if (zombs[i].attacking)
            {
                zombs[i].speed = 0.0f;
            }
            else
            {
                float current_speed = zombs[i].slowed
                                      ? (zombs[i].base_speed / 3.0f)
                                      : zombs[i].base_speed;

                zombs[i].pos.x -= current_speed * delta;
                zombs[i].speed = current_speed;
            }

            zombs[i].frame_counter += delta;
        }
        if (zombs[i].frame_counter >= zombs[i].frame_timer)
        {
            zombs[i].frame = (zombs[i].frame + 1) % zombie_frame;
            zombs[i].frame_counter = 0.0f;
        }
        if (zombs[i].pos.x < 100 &&
            zombs[i].pos.x <= cut[zombs[i].lane - 1].pos.x + 20)
        {
            cutter_active(cut, zombs[i].lane);
        }
        if (zombs[i].alive && zombs[i].pos.x < 0)
        {
            if (!lose_sound_played)
            {
                StopMusicStream(bg_music);
                PlaySound(lose_music);
                lose_sound_played = true;
            }
            *state = LOSE;
        }
        if (zombs[i].pos.x < -100)
        {
            zombs[i].alive = false;
        }
    }
}
void load_zombie_texture() {
    for (int i = 0 ; i < zombie_frame ; i++){
        char path[64] ; 
        sprintf(path , "sprites/animation/zombie/frame_%02d_delay-0.04s.png" , i) ; 
        zombie_tex[i] = LoadTexture(path) ; 
    }
}
void load_flag(){
    thinker_flag = LoadTexture("sprites/Textures/flag.png") ; 
}
void draw_zomb(zombie zombs[] , int num_zombs){
    for (int  i = 0 ; i < num_zombs ; i++){
        Color tint = WHITE ; 
         if (zombs[i].alive){
            DrawTexture(
                zombie_tex[zombs[i].frame] ,
                zombs[i].pos.x ,
                zombs[i].pos.y ,
                tint  
            ) ; 
         }
    }   
}
void check_cutter_trigger(int num_zomb , zombie zomb[] , cutter cutters[]){
    for (int i = 0 ; i < 5 ; i++){
        if (cutters[i].used) continue ;
        for (int  j = 0 ; j < num_zomb ; j++){
            if (zomb[j].alive && cutters[i].lane == zomb[j].lane &&
                zomb[j].pos.x <= cutters[i].pos.x + 40 ){
                cutter_active(cutters, cutters[i].lane);
                break ;
                }
        } 
    }
}
void intia_cutter(cutter cutters[]){
    for (int  i = 0 ; i < 5 ; i++){
        cutters[i].pos.x = 0 ; 
        cutters[i].pos.y = (i+1) *100 ; 
        cutters[i].lane = i +1 ; 
        cutters[i].active  = false ; 
        cutters[i].used = false ; 
        cutters[i].speed = 600 ; 
    }
}
void cutter_active(cutter cutters[]  , int lane){
    for (int  i = 0 ; i < 5 ; i++){
        if (cutters[i].lane == lane && !cutters[i].used){
            cutters[i].active  = true ;
            cutters[i].used = true ;
            PlaySound(cutter_sound)  ; 
            break ;
        }
    }  
}
void update_cutter(cutter cutters[] , float delta){
    for (int  i = 0 ;  i < 5  ; i++){
        if (!cutters[i].active) continue ; 
            cutters[i].pos.x += cutters[i].speed * delta ; 
            if (cutters[i].pos.x > 1000){
                cutters[i].active = false ; 
            }
    }
}
void draw_cutter(cutter cutters[] , Texture2D cutter_tex){
    for (int  i = 0 ;  i < 5 ; i++){
        if (cutters[i].active || !cutters[i].used){
            DrawTexture(cutter_tex , 
            cutters[i].pos.x , 
            cutters[i].pos.y , 
            WHITE
        ) ; 
        }
    }
}
void cutter_kill_zomb(cutter cutters[] , zombie zombs[] , int num_zombs){
    for (int  i = 0 ; i < 5 ; i++){
        if (!cutters[i].active) continue ; 
            for (int  j = 0 ; j < num_zombs ; j++){
                if (zombs[j].alive && zombs[j].lane == cutters[i].lane
                && zombs[j].pos.x <= cutters[i].pos.x+40){
                    zombs[j].alive = false ; 
                }
            }
    }
}
bool zombie_in_lane(int lane , int num_zombie  , zombie zomb[] ){
    for (int  i =0 ; i < num_zombie ; i++){
        if (zomb[i].lane == lane &&  zomb[i].alive ){
            return true ; 
        }
    }
    return false ; 
}
void zombie_attack_plant(float delta , int num_zombie , zombie zomb[]){
    for (int  i = 0 ; i < num_zombie ; i++){
        if (!zomb[i].alive) continue ; 
        bool attacking = false ; 
        zomb[i].attack_timer += delta ; 
        for (int j = 0 ; j < max_plant ; j++){
            if (zomb[i].lane == plants[j].lane &&
                plants[j].alive &&
                plants[j].pos.x >= zomb[i].pos.x - 5 &&
                plants[j].pos.x <= zomb[i].pos.x + 35 &&
            plants[j].type != PLANT_FELEFEL)

            {
                attacking = true ;
                if (!zomb[i].attacking) {
                    zomb[i].attacking = true;
                    PlaySound(eat_music);
                }
                if (zomb[i].attack_timer >= zomb[i].attack_delay) {
                    plants[j].health -= zombie_damage;
                    zomb[i].attack_timer = 0.0f;
                }
                if (plants[j].health <= 0 ){
                    StopSound(eat_music) ; 
                        plants[j].alive  = false ; 
                        zomb[i].speed = zomb[i].slowed ? (zomb[i].base_speed / 3.0f) : zomb[i].base_speed ;
                    zomb[i].attacking = false ; 
                    } 
                    break ;  
                }
        }if (!attacking) {
            if (zomb[i].attacking) {
                StopSound(eat_music);
            }
            zomb[i].attacking = false;
            zomb[i].attack_timer = 0.0f;
        }

    }
}
void thinker_attack(float delta, int num_thinker) {
    for (int i = 0; i < num_thinker; i++) {
        if (!thinker[i].alive) continue;
        bool found_plant_to_eat = false;
        thinker[i].attack_timer += delta;
        for (int j = 0; j < max_plant; j++) {
            if (!plants[j].alive) continue;
            if (thinker[i].lane == plants[j].lane &&
                thinker[i].pos.x <= plants[j].pos.x + 40 && 
                thinker[i].pos.x >= plants[j].pos.x - 15 &&
            plants[j].type != PLANT_FELEFEL) 
            {
                found_plant_to_eat = true;
                thinker[i].speed = 0; 
                if (!thinker[i].attacking) {
                    PlaySound(eat_music);
                    thinker[i].attacking = true;
                }
                if (thinker[i].attack_timer >= thinker[i].attack_delay) {
                    plants[j].health -= zombie_damage;
                    thinker[i].attack_timer = 0.0f;
                }
                if (plants[j].health <= 0) {
                    plants[j].alive = false;
                    StopSound(eat_music);
                    thinker[i].attacking = false;
                    thinker[i].speed = thinker[i].base_speed; 
                }
                break; 
            }
        }
        if (!found_plant_to_eat) {
            if (thinker[i].attacking) {
                StopSound(eat_music);
                thinker[i].attacking = false;
            }
            thinker[i].speed = thinker[i].slowed ? (thinker[i].base_speed / 3.0f) : thinker[i].base_speed;
        }
    }
}

void update_lane_weight()
{
    for (int  i = 0 ; i < 5 ; i++){
        lane_info *l = &lanes[i] ; 
        l->n = 0 ; 
        l->q = 0.0f ; 
        l->s = 0.0f ; 
        l->has_cutter = false ; 
        for (int  j = 0 ; j < max_plant ; j++){
            if (plants[j].alive && plants[j].lane == i + 1 && (plants[j].type == PLANT_PEA || plants[j].type == PLANT_CHOMPER || plants[j].type == PLANT_POTATO || plants[j].type == PLANT_FELEFEL) ){
                l->n++ ; 
                float ratio = (float)plants[j].health / plants[j].max_health ; 
                l->s += ratio ; 
                l->q += ratio * ratio ; 
            }
        }
        for (int  k = 0 ; k < 5 ; k++){
            if (cut[k].lane == i + 1 && !cut[k].active && !cut[k].used){
                l->has_cutter = true ; 
                break  ; 
            }
        }
        float det = 1 + l->q * l->q + l->n * l->n + l->s * l->s;
        l->weight= (10.0f * (l->has_cutter ? 1.0f : 0.0f)) + det ; 
    }
}
bool is_path_blocked(float spawn_x,
                     int lane,
                     int num_zomb,
                     int num_thinker)
{
    const float min_dist = ZOMBIE_WIDTH + ZOMBIE_MIN_GAP;
    for (int i = 0; i < num_zomb; i++) {
        if (!zomb[i].alive) continue;
        if (zomb[i].lane != lane) continue;

        if (fabsf(zomb[i].pos.x - spawn_x) < min_dist)
            return true;
    }
    for (int i = 0; i < num_thinker; i++) {
        if (!thinker[i].alive) continue;
        if (thinker[i].lane != lane) continue;

        if (fabsf(thinker[i].pos.x - spawn_x) < min_dist)
            return true;
    }

    return false;
}

void move_thinker(float delta,
                  int num_thinker,
                  game_state *state,int num_zom_current_level)
{
    update_lane_weight();

    for (int i = 0; i < num_thinker; i++)
    {
        if (!thinker[i].spawn && game_time >= thinker[i].spawn_time)
        {
            float spawn_x = 800.0f;
            int lane = GetRandomValue(1, 5);
            while (is_path_blocked(spawn_x,
                                   lane,
                                   num_zom_current_level,
                                   num_thinker))
            {
                spawn_x += ZOMBIE_SPAWN_GAP;
            }

            thinker[i].alive = true;
            thinker[i].spawn = true;
            thinker[i].lane = lane;
            thinker[i].pos.x = spawn_x;
            thinker[i].pos.y = lane * 100;
            continue;
        }

        if (!thinker[i].alive)
            continue;
        int current_lane = thinker[i].lane;
        int idx = current_lane - 1;

        float w_now  = lanes[idx].weight;
        float w_up   = (current_lane > 1) ? lanes[idx - 1].weight : 1e9f;
        float w_down = (current_lane < 5) ? lanes[idx + 1].weight : 1e9f;

        int target_lane = current_lane;
        if (w_up < w_now && w_up <= w_down)
            target_lane = current_lane - 1;
        else if (w_down < w_now && w_down < w_up)
            target_lane = current_lane + 1;
            bool cutter_in_target_lane = false;
            for (int c = 0; c < 5; c++) {
             if (cut[c].lane == target_lane && cut[c].active) {
             cutter_in_target_lane = true;
            break;
    }
}
        if (!cutter_in_target_lane && !is_path_blocked(thinker[i].pos.x,
                             target_lane,
                             num_zom_current_level,
                             num_thinker))
        {
            thinker[i].lane = target_lane;
            thinker[i].pos.y = thinker[i].lane * 100;
        }
        if (thinker[i].attacking)
        {
            thinker[i].speed = 0.0f;
        }
        else
        {
            float current_speed = thinker[i].slowed
                                  ? (thinker[i].base_speed / 3.0f)
                                  : thinker[i].base_speed;
            thinker[i].speed = current_speed;
            thinker[i].pos.x -= thinker[i].speed * delta;
        }
        thinker[i].frame_counter += delta;
        if (thinker[i].frame_counter >= thinker[i].frame_timer)
        {
            thinker[i].frame =
                    (thinker[i].frame + 1) % zombie_frame;
            thinker[i].frame_counter = 0.0f;
        }
        if (thinker[i].alive && thinker[i].pos.x < 0)
{

    if (!lose_sound_played)
    {
        StopMusicStream(bg_music);
        PlaySound(lose_music);
        lose_sound_played = true;
    }

    *state = LOSE;
}

        if (thinker[i].pos.x < -100)
        {
            thinker[i].alive = false;
        }
    }
}
void draw_thinker(zombie thinker[] , int num_thinker){
    float wave = sinf(GetTime() * 6.0f) * 3.0f;
    for (int  i =0 ; i < num_thinker ; i++){
        if (!thinker[i].alive) continue ; 
    Color tint = WHITE ; 
    DrawTexture(
        zombie_tex[thinker[i].frame] , 
        thinker[i].pos.x , 
        thinker[i].pos.y , 
        tint 
    );
    if (thinker_flag.id != 0){
        DrawTextureEx(
            thinker_flag , 
            (Vector2){thinker[i].pos.x + 40 , thinker[i].pos.y +15 + wave} , 
            0.0f , 
            0.04f , 
            WHITE
        ) ; 
    }
    else {
        DrawRectangle(
            thinker[i].pos.x + 40 , 
            thinker[i].pos.y +15 , 
            30 ,
             20 ,
             RED
        );
    }
}
}
void win_game(int num_zom , int num_thinker ,  zombie zombs[] , zombie thinker[] , game_state *state){
    static bool sound_play = false ; 
    float win_check_delay = 15.0f ; 
    static float game_time = 0.0f ; 
    game_time +=GetFrameTime() ; 
    if (game_time < win_check_delay) return ; 
    bool all_zombie_died = true ; 
    for (int  i =0 ; i < num_zom ; i++){
        if (!zombs[i].spawn || zombs[i].alive){
           all_zombie_died = false ; 
            break ; 
        }
    }
    if (all_zombie_died){
        for (int i = 0 ; i < num_thinker ; i++){
            if (!thinker[i].spawn || thinker[i].alive){
                all_zombie_died = false ; 
                break ; 
            }
        }
    }
    if (game_time > win_check_delay && all_zombie_died) {
        if (!sound_play){
             StopMusicStream(bg_music);
             PlaySound(win_music) ; 
             sound_play = true ; 
        }
        last_episode = *state ;  
        *state = WIN;      
    } 
}
void spawn_zombie_day4(float delta, zombie zomb[])
{
    static float spawn_timer = 0.0f;
    spawn_timer += delta;
    if (spawn_timer < 17.0f)
        return;
    for (int i = 0; i < MAX_SURVIVAL_ZOMB; i++) {
        if (zomb[i].alive) continue;
        float spawn_x = 800.0f;
        int lane = GetRandomValue(1, 5);

        while (is_path_blocked(spawn_x, lane,
                               MAX_SURVIVAL_ZOMB,
                               MAX_SURVIVAL_ZOMB))
        {
            spawn_x += ZOMBIE_SPAWN_GAP;
        }
        zomb[i].alive = true;
        zomb[i].spawn = true;
        zomb[i].pos.x = spawn_x;
        zomb[i].lane = lane;
        zomb[i].pos.y = lane * 100;
        zomb[i].speed = 3.0f;
        zomb[i].health = 100; 
        spawn_timer = 0.0f; 
        alive_zomb_count++;
        
        break;
    }       
    }
void draw_end_screen(game_state *state , const char* message, Color textColor){
    DrawTexturePro(
        win_lose_tex , 
        (Rectangle){0 , 0 , win_lose_tex.width , win_lose_tex.height} ,
        (Rectangle){0 , 0 ,GetScreenWidth() , GetScreenHeight() } , 
         (Vector2){0, 0} , 
        0.0f , 
        WHITE
    ) ; 
    DrawText(message ,
     GetScreenWidth() /2 - MeasureText(message  ,60) /2 ,
     200 , 
     60 , 
     textColor
    );
    DrawText("PRESS [ENTER] TO RETURN TO MENU", 250, 450, 20, BLUE);
    if (is_episode4){
         DrawText(
    TextFormat("BEST RECORD = %.1f", ep4_best_record),
    GetScreenWidth()/2 - 150,
    350,
    20,
    GREEN
);

    DrawText(
        TextFormat("SURVIVAL TIME = %.1f", ep4_last_survival_time),
        GetScreenWidth()/2 - 170,
        325,
        20,
        GREEN
    );
    
}
    if (IsKeyPressed(KEY_ENTER)){
        is_episode4 = false; 
        game_time = 0.0f ;
        init_sun() ; 
        for (int  i = 0 ; i < max_plant ; i++){
            plants[i].alive = false ; 
            plants[i].buff_active = false ; 
            plants[i].fire_buff = false ; 
        }
        for (int  i = 0 ; i < max_bullet ; i++){
            bull[i].active = false ; 
        }
        selected_plant = plant_none ; 
        zomb_intialize(MAX_SURVIVAL_ZOMB , zomb) ; 
        thinker_intialize(MAX_SURVIVAL_ZOMB); 
        intia_cutter(cut) ; 
        ep4_survival_time(0 , true) ; 
        ep1_initialized = false ; 
        ep2_initialized = false ; 
        ep3_initialized = false ; 
        ep4_initialized = false ; 
        bg_music_playing = false ;
        lose_sound_played = false;
        StopMusicStream(bg_music) ; 
        *state = MENU ; 
        
    
    }   
}
void reset_game(game_state *state)
{
    game_time = 0.0f ;
    init_sun() ;
    for (int  i = 0 ; i < max_plant ; i++){
        plants[i].alive = false ;
        plants[i].buff_active = false ;
        plants[i].fire_buff = false ;
    }
    for (int  i = 0 ; i < max_bullet ; i++){
        bull[i].active = false ;
    }
    selected_plant = plant_none ;
    zomb_intialize(MAX_SURVIVAL_ZOMB , zomb) ;
    thinker_intialize(MAX_SURVIVAL_ZOMB);
    intia_cutter(cut) ;
    ep4_survival_time(0 , true) ;
    ep1_initialized = false ;
    ep2_initialized = false ;
    ep3_initialized = false ;
    ep4_initialized = false ;
    bg_music_playing = false ;
    StopMusicStream(bg_music) ;
    *state = MENU ;
    if(*state == EP3)
        sun_amou(1200);
    else
        sun_amou(150);
    lose_sound_played = false;
    is_episode4 = false;
}
void load_ep4_record() {
    FILE *file = fopen("ep4_record.txt", "r");
    if (file != NULL) {
        fscanf(file, "%f", &ep4_best_record);
        fclose(file);
    } else {
        ep4_best_record = 0.0f;
    }
}
void save_ep4_record(float new_time) {
    if (new_time > ep4_best_record) {
        ep4_best_record = new_time;

        FILE *file = fopen("ep4_record.txt", "w");
        if (file != NULL) {
            fprintf(file, "%.2f", ep4_best_record);
            fclose(file);
        }
    }
}


