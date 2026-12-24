#include <stdbool.h>
#include "raylib.h"
#include "plants.h"
#include "zombie_cutter.h"
#include "background.h"
#include "sun.h"
#include "ep1.h"
Texture2D background_menu ;
Texture2D background_ep ; 
Texture2D ep1_img ;
Texture2D ep2_img ;
Texture2D ep3_img ;
Texture2D ep4_img ;
Rectangle episode_1 ;
Rectangle episode_2 ;
Rectangle episode_3 ;
Rectangle episode_4 ;
Texture2D soil ;
Texture2D grass ; 
Texture2D stone ; 
Texture2D cutter_tex ; 
Music menu_music ;
Music bg_music ; 
Sound lose_music ; 
Sound win_music ; 
Sound eat_music ;
Sound cutter_sound ;
Sound plant_place;
Sound pea_shoot;
Sound potato ; 
Sound kill_zomb;
bool ep1_initialized = false;
bool ep2_initialized = false;
bool ep3_initialized = false;
bool ep4_initialized = false;
bool is_night = false ;
bool is_episode4 = false;
bool menumusic_playing = false ; 
bool bg_music_playing = false ; 
 bool keep_running = true ;
 bool lose_sound_played = false; 
 float ep4_last_survival_time = 0.0f;
 game_state last_episode ;
void menu_upd_out(){
        menu_music = LoadMusicStream("music/Menu Music 07.mp3") ;
        SetMusicVolume(menu_music , 0.5f) ; 
    background_menu  = LoadTexture("sprites/Textures/menubg.jpg") ; }
void menu_upd_in(game_state *state){
        DrawText("START THE GAME" , 250 , 150 , 40 , WHITE) ; 
        DrawText("EXIT" , 250 ,210 , 40 , WHITE) ;
        if (!IsMusicStreamPlaying(menu_music)){
            PlayMusicStream(menu_music) ; 
        }
        UpdateMusicStream(menu_music) ; 
        Vector2 mousePos = GetMousePosition() ; 
        Rectangle start_rec = {250 , 150 , MeasureText("START THE GAME"  , 45) , 40} ;  
        Rectangle exit_rec = {250 , 210 , MeasureText("EXIT"  , 45) , 40} ; 
        Color exit_color = WHITE ; 
        if (CheckCollisionPointRec(mousePos , start_rec)) {
          DrawText("START THE GAME" , 250 , 150 , 40 , PURPLE) ;   
        }
         if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
             *state = SELDECT_EP ; 
         }
         else {
            DrawText("START THE GAME" , 250 , 150 , 40 , WHITE) ;
         }
        if (CheckCollisionPointRec(mousePos , exit_rec)) {
            DrawText("EXIT" , 250 , 210 , 40 , PURPLE) ; 
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                CloseWindow() ;  
            }
            else {
                DrawText("EXIT" , 250 , 210 , 40 , WHITE) ; 
            }
        }       
}
void draw_background(Texture2D grass ,Texture2D soil , Texture2D stone){
    for (int row  = 0 ; row < 5 ; row++){
        for (int col = 0 ; col < 10 ; col++){
            Vector2 pos  = {col * 100.0f , row * 100.0f + 100} ;
            if (col==0){DrawTexture(soil , pos.x , pos.y , WHITE) ; }
            else if (col==9){DrawTexture(stone , pos.x , pos.y , WHITE) ; }
            else {
                if ((row+col) %2 == 0){
                    DrawTexture(grass , pos.x , pos.y , WHITE) ; 
                }
                else {
                    DrawTexture(grass , pos.x , pos.y , (Color){100 , 100 , 100 , 255}) ; 
                }
            }
        }
    }   

}
void ep_select_update_out(){
     background_ep = LoadTexture("sprites/Textures/xQa52Dp-plants-vs-zombies-wallpaper.jpg");
     ep1_img = LoadTexture("sprites/Textures/sunflower.jpg") ; 
     ep2_img = LoadTexture("sprites/Textures/nut.jpg") ; 
     ep3_img = LoadTexture("sprites/Textures/lubi.png") ; 
     ep4_img = LoadTexture("sprites/Textures/cold.png") ; 
     episode_1 = (Rectangle){260 , 160 , 120 , 120} ; 
     episode_2 = (Rectangle){420 , 160 , 120 , 120} ; 
     episode_3 = (Rectangle){260 , 320 , 120 , 120} ; 
     episode_4 = (Rectangle){420 , 320 , 120 , 120} ; 
     menu_music = LoadMusicStream("music/Menu Music 07.mp3") ;
    PlayMusicStream(menu_music) ; 
    SetMusicVolume(menu_music , 0.5f) ; 
    }

void  ep_select_update_in(game_state *state) {  
    UpdateMusicStream(menu_music) ;  
        Color p = (Color){180 , 140 , 220  ,180} ; 
        DrawTextureEx(background_ep ,
         (Vector2) {0 ,0} ,
          0.0f ,
          0.55f , 
           WHITE) ;
        DrawRectangle(260 , 160 , 150 ,  150 ,  BLACK)  ; 
        DrawRectangle(420 , 160 , 150 ,  150 ,  BLACK)  ; 
        DrawRectangle(260 , 320 , 150 ,  150 ,  BLACK)  ;
        DrawRectangle(420 , 320 , 150 ,  150 ,  BLACK)  ;  
        Rectangle back_rec = {20 , 540 , MeasureText("BACK" , 30) , 30} ; 
        DrawTexturePro(
            ep1_img ,(Rectangle){0 , 0 , ep1_img.width , ep1_img.height } ,
            (Rectangle){270 , 160 , 120 , 130} , 
            (Vector2){0 , 0}, 
            0.0f , 
            WHITE
         ); 
          DrawTexturePro(
            ep2_img ,
            (Rectangle){0 , 0 , ep2_img.width , ep2_img.height } ,
            (Rectangle){430 , 160 , 120 , 130} , 
            (Vector2){0 , 0}, 
            0.0f , 
            WHITE
         ); 
          DrawTexturePro(
            ep3_img ,
            (Rectangle){0 , 0 , ep3_img.width , ep3_img.height } ,
            (Rectangle){290 , 330 , 80 , 100} , 
            (Vector2){0 , 0}, 
            0.0f , 
            WHITE
         ); 
          DrawTexturePro(
            ep4_img ,
            (Rectangle){0 , 0 , ep4_img.width , ep4_img.height } ,
            (Rectangle){450 , 330 , 80 , 100} , 
            (Vector2){0 , 0}, 
            0.0f , 
            WHITE
         );
         DrawText("EPISODE 1" , 290 , 280 , 14 , WHITE) ;  
         DrawText("EPISODE 2" , 450 , 280 , 14 , WHITE) ;  
         DrawText("EPISODE 3" , 290 , 440 , 14 , WHITE) ;  
         DrawText("EPISODE 4" , 450 , 440 , 14 , WHITE) ;  
         Vector2 mouse = GetMousePosition()  ; 
         Color ep_1color = BLACK ;
         if (CheckCollisionPointRec(mouse, back_rec)) {
            DrawText("BACK" , 20 , 540 , 30 , RED) ; 
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                *state = MENU ; 
            }
        }
            else {
                DrawText("BACK" ,20 , 540 , 30 , BLACK) ; 
            }
         
         if (CheckCollisionPointRec(mouse, episode_1) && 
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            *state = EP1 ; 
            DrawRectangleRec(episode_1 ,  ep_1color) ;
        StopMusicStream(menu_music);
         StopMusicStream(menu_music) ; 
     }
            if (CheckCollisionPointRec(mouse, episode_2) && 
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            *state = EP2 ; 
            DrawRectangleRec(episode_2 ,  ep_1color) ; 
             StopMusicStream(menu_music);
         StopMusicStream(menu_music) ; 
}
if (CheckCollisionPointRec(mouse, episode_3) && 
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            *state = EP3 ; 
            DrawRectangleRec(episode_3 ,  ep_1color) ; 
            StopMusicStream(menu_music);
             StopMusicStream(menu_music) ; 
}
if (CheckCollisionPointRec(mouse, episode_4) && 
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            *state = EP4 ; 
            DrawRectangleRec(episode_4 ,  ep_1color) ; 
            StopMusicStream(menu_music);
             StopMusicStream(menu_music) ; 
}
}
void episode_one_out(){
    is_night = false ; 
    if (!bg_music_playing){
        bg_music  = LoadMusicStream("music/Grasswalk IN-GAME.mp3") ;
        lose_music  = LoadSound("music/05. losemusic.mp3") ;
        win_music  = LoadSound("music/26. winmusic.mp3") ;
        eat_music = LoadSound("music/screen_recording_20210708-163854_chrome_1.wav");
        cutter_sound = LoadSound("music/SFX-lawnmower.wav");
        plant_place = LoadSound("music/plant.wav");
        pea_shoot   = LoadSound("music/shoot.wav");
        potato = LoadSound("music/potato.wav") ;
        kill_zomb = LoadSound("music/zombie_die.wav") ; 
        SetSoundVolume(kill_zomb, 0.9f); 
        SetSoundVolume(potato, 0.7f); 
        SetSoundVolume(plant_place, 0.8f);
        SetSoundVolume(pea_shoot, 0.7f); 
        SetSoundVolume(eat_music, 3.0f) ;
          SetSoundVolume(cutter_sound, 3.0f) ; 
        PlayMusicStream(bg_music) ; 
        SetMusicVolume(bg_music , 0.5f) ; 
        bg_music_playing = true ; 
    }  
    win_lose_tex = LoadTexture("sprites/Textures/24ET9cd-plants-vs-zombies-wallpaper.jpg") ;
    soil  = LoadTexture("sprites/Textures/soil.jpg") ; 
    grass = LoadTexture("sprites/Textures/grass.jpg") ; 
    stone = LoadTexture("sprites/Textures/asphalt.jpg") ; 
    cutter_tex = LoadTexture("sprites/Textures/cutter.png") ;
    sun_tex = LoadTexture("sprites/Textures/ChatGPT Image Jan 24, 2026, 10_27_58 AM.png") ;
    init_sun();
    load_plant_textures() ;
    zomb_intialize(30 , zomb) ;
    intia_cutter(cut) ; 
    for (int  i = 0 ;  i < max_plant ; i++)  {
        plants[i].alive = false ; 
    }
    load_zombie_texture() ; 
}
void episode_one_inside(game_state *state){
    if (!IsMusicStreamPlaying(bg_music)) {
        PlayMusicStream(bg_music);
        bg_music_playing = true;
    }
    Rectangle back_to = {900 , 10 , 80 , 30} ; 
    DrawText("BACK" , 910 , 15 , 20 , GREEN) ; 
    if (CheckCollisionPointRec(GetMousePosition() , back_to) &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        reset_game(state);
            StopMusicStream(bg_music) ; 
            PlayMusicStream(menu_music) ; 
            bg_music_playing = false ; 
            *state = SELDECT_EP ; 
        }
        UpdateMusicStream(bg_music) ;
    Color uicolor = (Color){190, 220, 170, 255};
        float delta = GetFrameTime();
        game_time += delta ; 
        draw_background(grass , soil , stone) ;
        if (!ep1_initialized){
        sun_amou(150) ;
        ep1_initialized = true ; 
    }
        sunflower_card() ; 
        pea_card();
        sun_card() ; 
        roze_card() ; 
        felfel_card() ;
        chomper_card();
        potato_card() ;
        select_plant();
        creat_sun_5(delta);
        update_falling_sun(delta);
        draw_falling_sun();
        plant_frame(delta , 30 , zomb);
         chomper_effect(30 , zomb);
        move_zomb(zomb , 30 , delta , state , 0) ; 
        update_bullet(delta , 30 , zomb) ;
        update_explosions(delta);
          draw_explosions();
        update_cooldown(delta)  ; 
        draw_bullet() ;
        draw_zomb(zomb , 30) ; 
        zombie_attack_plant(delta , 30 , zomb) ;
        check_cutter_trigger(30 , zomb , cut) ; 
        update_cutter(cut , delta) ; 
        draw_cutter(cut , cutter_tex) ; 
        cutter_kill_zomb(cut , zomb , 30) ; 
         win_game(30 , 0 , zomb , thinker , state) ; 
}
void episode_two_out(){
     is_night = false ; 
     if (!bg_music_playing){
        bg_music  = LoadMusicStream("music/Grasswalk IN-GAME.mp3") ;
        lose_music  = LoadSound("music/05. losemusic.mp3") ;
        win_music  = LoadSound("music/26. winmusic.mp3") ;
         eat_music = LoadSound("music/screen_recording_20210708-163854_chrome_1.wav");
          cutter_sound = LoadSound("music/SFX-lawnmower.wav") ;
         plant_place = LoadSound("music/plant.wav");
         pea_shoot   = LoadSound("music/shoot.wav");
         potato = LoadSound("music/potato.wav") ;
        kill_zomb = LoadSound("music/zombie_die.wav") ; 
        SetSoundVolume(kill_zomb, 0.9f); 
        SetSoundVolume(potato, 0.7f); 
         SetSoundVolume(plant_place, 0.8f);
         SetSoundVolume(pea_shoot, 0.7f);
           SetSoundVolume(eat_music, 3.0f) ;
          SetSoundVolume(cutter_sound, 1.0f) ;
        PlayMusicStream(bg_music) ; 
        SetMusicVolume(bg_music , 0.5f) ; 
        bg_music_playing = true ; 
    }   
    win_lose_tex = LoadTexture("sprites/Textures/24ET9cd-plants-vs-zombies-wallpaper.jpg") ;
    soil  = LoadTexture("sprites/Textures/soil.jpg") ; 
    grass = LoadTexture("sprites/Textures/grass.jpg") ; 
    stone = LoadTexture("sprites/Textures/asphalt.jpg") ; 
    cutter_tex = LoadTexture("sprites/Textures/cutter.png") ;
    sun_tex = LoadTexture("sprites/Textures/ChatGPT Image Jan 24, 2026, 10_27_58 AM.png") ;
    init_sun();
    load_plant_textures() ;
    thinker_intialize(30) ; 
    for (int  i = 0 ;  i < max_plant ; i++)  {
        plants[i].alive = false ; 
    }
    load_zombie_texture() ; 
    load_flag() ; 
}
void episode_two_inside(game_state *state){
    if (!IsMusicStreamPlaying(bg_music)) {
        PlayMusicStream(bg_music);
        bg_music_playing = true;
    }
    Rectangle back_to = {900 , 10 , 80 , 30} ; 
    DrawText("BACK" , 910 , 15 , 20 , GREEN) ; 
    if (CheckCollisionPointRec(GetMousePosition() , back_to) &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        reset_game(state);
            StopMusicStream(bg_music) ; 
            PlayMusicStream(menu_music) ; 
            bg_music_playing = false ; 
            *state = SELDECT_EP ; 
        }
        UpdateMusicStream(bg_music) ;
    Color uicolor = (Color){190, 220, 170, 255};
        float delta = GetFrameTime();
         game_time += delta ; 
        draw_background(grass , soil , stone) ;
        if (!ep2_initialized){
        sun_amou(150) ; 
        ep2_initialized = true ; 
    }
        sunflower_card() ; 
        pea_card();
        sun_card() ; 
        roze_card() ; 
        chomper_card();
        felfel_card() ; 
         potato_card() ;
        select_plant();
        creat_sun_5(delta);
        update_falling_sun(delta); 
        draw_falling_sun();
        chomper_effect(30 , thinker);
         move_thinker( delta , 30 ,state , 0) ; 
        plant_frame(delta , 30 ,  thinker);
        update_bullet(delta , 30 ,  thinker) ;
        update_explosions(delta);
          draw_explosions();
        update_cooldown(delta)  ; 
        draw_bullet() ;
        draw_thinker(thinker , 30) ; 
        thinker_attack(delta , 30) ;
        zombie_attack_plant(delta , 30 , thinker) ;
        win_game( 0 , 30 ,  thinker , zomb , state) ; 
}
void episode_three_out(){
     if (!bg_music_playing){
        bg_music  = LoadMusicStream("music/Grasswalk IN-GAME.mp3") ;
        lose_music  = LoadSound("music/05. losemusic.mp3") ;
        win_music  = LoadSound("music/26. winmusic.mp3") ;
         eat_music = LoadSound("music/screen_recording_20210708-163854_chrome_1.wav");
          cutter_sound = LoadSound("music/SFX-lawnmower.wav") ;
         plant_place = LoadSound("music/plant.wav");
         pea_shoot   = LoadSound("music/shoot.wav");
         potato = LoadSound("music/potato.wav") ;
        kill_zomb = LoadSound("music/zombie_die.wav") ; 
        SetSoundVolume(kill_zomb, 0.9f); 
        SetSoundVolume(potato, 0.7f); 
         SetSoundVolume(plant_place, 0.8f);
         SetSoundVolume(pea_shoot, 0.7f);
           SetSoundVolume(eat_music, 3.0f) ;
          SetSoundVolume(cutter_sound, 1.0f) ;
        PlayMusicStream(bg_music) ; 
        SetMusicVolume(bg_music , 0.5f) ; 
        bg_music_playing = true ; 
    }   
    is_night = true ;
    win_lose_tex = LoadTexture("sprites/Textures/24ET9cd-plants-vs-zombies-wallpaper.jpg") ;
    soil  = LoadTexture("sprites/Textures/soil.jpg") ; 
    grass = LoadTexture("sprites/Textures/grass.jpg") ; 
    stone = LoadTexture("sprites/Textures/asphalt.jpg") ; 
    cutter_tex = LoadTexture("sprites/Textures/cutter.png") ;
    sun_tex = LoadTexture("sprites/Textures/ChatGPT Image Jan 24, 2026, 10_27_58 AM.png") ;
    init_sun();
    load_plant_textures() ;
    zomb_intialize(15 , zomb) ;
    intia_cutter(cut) ; 
    thinker_intialize(15) ; 
    for (int  i = 0 ;  i < max_plant ; i++)  {
        plants[i].alive = false ; 
    }
    load_zombie_texture() ; 
    load_flag() ; 
}
void episode_three_inside(game_state *state){
    if (!IsMusicStreamPlaying(bg_music)) {
        PlayMusicStream(bg_music);
        bg_music_playing = true;
    }
    Rectangle back_to = {900 , 10 , 80 , 30} ; 
    DrawText("BACK" , 910 , 15 , 20 , GREEN) ; 
    if (CheckCollisionPointRec(GetMousePosition() , back_to) &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        reset_game(state);

        StopMusicStream(bg_music) ;
            PlayMusicStream(menu_music) ; 
            bg_music_playing = false ; 
            *state = SELDECT_EP ; 
        }
        UpdateMusicStream(bg_music) ;
    Color uicolor = (Color){190, 220, 170, 255};
        float delta = GetFrameTime();
         game_time += delta ; 
        draw_background(grass , soil , stone) ;
         if (!ep3_initialized){
        sun_amou(1200) ; 
        ep3_initialized = true ; 
    } 
        pea_card(); 
        roze_card() ;
        sun_card() ;
        felfel_card() ;   
        chomper_card();
         potato_card() ;
        select_plant(); 
        plant_frame(delta , 15 , zomb);
        plant_frame(delta , 15 , thinker);
         chomper_effect(15 , zomb);
        chomper_effect(15 , thinker);
        move_zomb(zomb , 15 , delta , state ,15) ; 
        move_thinker( delta , 15 ,state ,  15) ; 
        update_bullet(delta , 15 , zomb) ;
        update_bullet(delta , 15 , thinker) ;
          draw_explosions();
        update_explosions(delta);
        update_cooldown(delta)  ; 
        draw_bullet() ;
        draw_zomb(zomb , 15) ; 
        draw_thinker(thinker , 15) ; 
        thinker_attack(delta , 15) ;
        zombie_attack_plant(delta , 15 , zomb) ;
         zombie_attack_plant(delta , 15 , thinker) ;
        check_cutter_trigger(15 , zomb , cut) ; 
       check_cutter_trigger(15 , thinker , cut) ; 
        update_cutter(cut , delta) ; 
        draw_cutter(cut , cutter_tex) ; 
        cutter_kill_zomb(cut , zomb , 15) ; 
          cutter_kill_zomb(cut , thinker , 15) ; 
         win_game(15 , 15 , thinker , zomb , state) ; 
}
void episode_four_out(){
    is_episode4 = true;
    ep4_survival_time( 0 , true) ; 
    if (!bg_music_playing){
        bg_music  = LoadMusicStream("music/Grasswalk IN-GAME.mp3") ;
        lose_music  = LoadSound("music/05. losemusic.mp3") ;
        win_music  = LoadSound("music/26. winmusic.mp3") ;
        eat_music = LoadSound("music/screen_recording_20210708-163854_chrome_1.wav");
         cutter_sound = LoadSound("music/SFX-lawnmower.wav") ;
        plant_place = LoadSound("music/plant.wav");
        pea_shoot   = LoadSound("music/shoot.wav");
        potato = LoadSound("music/potato.wav") ;
        kill_zomb = LoadSound("music/zombie_die.wav") ; 
        SetSoundVolume(kill_zomb, 0.9f); 
        SetSoundVolume(potato, 0.7f); 
        SetSoundVolume(plant_place, 0.8f);
        SetSoundVolume(pea_shoot, 0.7f);
         SetSoundVolume(eat_music, 3.0f) ;
          SetSoundVolume(cutter_sound, 1.0f) ;
        PlayMusicStream(bg_music) ; 
        SetMusicVolume(bg_music , 0.5f) ; 
        bg_music_playing = true ; 
    } 
     is_night = false ;  
    win_lose_tex = LoadTexture("sprites/Textures/24ET9cd-plants-vs-zombies-wallpaper.jpg") ;
    soil  = LoadTexture("sprites/Textures/soil.jpg") ; 
    grass = LoadTexture("sprites/Textures/grass.jpg") ; 
    stone = LoadTexture("sprites/Textures/asphalt.jpg") ; 
    cutter_tex = LoadTexture("sprites/Textures/cutter.png") ;
    sun_tex = LoadTexture("sprites/Textures/ChatGPT Image Jan 24, 2026, 10_27_58 AM.png") ;
    init_sun();
    load_ep4_record();
    load_plant_textures() ;
    zomb_intialize(MAX_SURVIVAL_ZOMB , zomb) ;
    intia_cutter(cut) ; 
    thinker_intialize(MAX_SURVIVAL_ZOMB) ; 
    for (int  i = 0 ;  i < max_plant ; i++)  {
        plants[i].alive = false ; 
    }
    load_zombie_texture() ; 
    load_flag() ; 
}
void episode_four_inside(game_state *state){
    if (!IsMusicStreamPlaying(bg_music)) {
        PlayMusicStream(bg_music);
        bg_music_playing = true;
    }
        UpdateMusicStream(bg_music) ;
    Rectangle back_to = {900 , 10 , 80 , 30} ;
    DrawText("BACK" , 910 , 15 , 20 , GREEN) ; 
    if (CheckCollisionPointRec(GetMousePosition() , back_to) &&
        IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        reset_game(state);

        StopMusicStream(bg_music) ;
            PlayMusicStream(menu_music) ; 
            bg_music_playing = false ; 
            *state = SELDECT_EP ; 
        }
        Color uicolor = (Color){190, 220, 170, 255};
        float delta = GetFrameTime();
         game_time += delta ; 
        draw_background(grass , soil , stone) ;
        float t = ep4_survival_time( delta , false) ; 
         DrawText(
        TextFormat("SURVIVAL TIME = %.1f" , t) , 720 , 70 , 20 , GREEN
    ) ; 
     if (!ep4_initialized){
        sun_amou(150) ; 
        ep4_initialized = true ; 
    } 
        sunflower_card(); 
        pea_card(); 
        roze_card() ;
        sun_card() ;
        felfel_card() ;   
        chomper_card();
         potato_card() ;
        select_plant();
        creat_sun_5(delta);
        update_falling_sun(delta); 
        draw_falling_sun();
        plant_frame(delta , MAX_SURVIVAL_ZOMB , zomb);
        plant_frame(delta , MAX_SURVIVAL_ZOMB , thinker);
        spawn_zombie_day4(delta , zomb) ; 
        spawn_zombie_day4(delta , thinker) ; 
         chomper_effect(MAX_SURVIVAL_ZOMB , zomb);
        chomper_effect(MAX_SURVIVAL_ZOMB , thinker);
        move_zomb(zomb , MAX_SURVIVAL_ZOMB , delta , state , MAX_SURVIVAL_ZOMB) ; 
        move_thinker( delta , MAX_SURVIVAL_ZOMB ,state ,  MAX_SURVIVAL_ZOMB) ; 
        update_bullet(delta , MAX_SURVIVAL_ZOMB , zomb) ;
        update_bullet(delta , MAX_SURVIVAL_ZOMB , thinker) ;
        update_explosions(delta);
          draw_explosions();
        update_cooldown(delta)  ; 
        draw_bullet() ;
        draw_zomb(zomb , MAX_SURVIVAL_ZOMB) ; 
        draw_thinker(thinker , MAX_SURVIVAL_ZOMB) ; 
        thinker_attack(delta , MAX_SURVIVAL_ZOMB) ;
        zombie_attack_plant(delta , MAX_SURVIVAL_ZOMB , zomb) ;
         zombie_attack_plant(delta , MAX_SURVIVAL_ZOMB , thinker) ;
       check_cutter_trigger(MAX_SURVIVAL_ZOMB , zomb , cut) ; 
       check_cutter_trigger(MAX_SURVIVAL_ZOMB , thinker , cut) ; 
        update_cutter(cut , delta) ; 
        draw_cutter(cut , cutter_tex) ; 
        cutter_kill_zomb(cut , zomb , MAX_SURVIVAL_ZOMB) ; 
          cutter_kill_zomb(cut , thinker , MAX_SURVIVAL_ZOMB) ; 
         win_game(MAX_SURVIVAL_ZOMB ,MAX_SURVIVAL_ZOMB , zomb , thinker , state) ; 
         if (*state == WIN || *state == LOSE) {
            ep4_last_survival_time = t; 
    save_ep4_record(t);
}
}
