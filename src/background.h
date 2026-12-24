#ifndef background_h 
#define background_h 
#include "raylib.h"
#include <stdbool.h>
typedef enum {
    MENU , 
    SELDECT_EP , 
    EP1 , 
    EP2 , 
    EP3 , 
    EP4 ,
    WIN , 
    LOSE , 
    SHOP
} game_state ;
extern bool is_night ; 
extern game_state last_episode ; 
extern bool is_episode4;
extern Texture2D background_menu ;
extern Texture2D background_ep ; 
extern Texture2D ep1_img ;
extern Texture2D ep2_img ;
extern Texture2D ep3_img ;
extern Texture2D ep4_img ;
extern Rectangle episode_1 ;
extern Rectangle episode_2 ;
extern Rectangle episode_3 ;
extern Rectangle episode_4 ;
extern Texture2D soil ;
extern Texture2D grass ; 
extern Texture2D stone ; 
extern Texture2D cutter_tex ;  
extern Music menu_music ;
extern Music bg_music ; 
extern Sound lose_music ; 
extern Sound win_music ;
extern Sound eat_music;
extern Sound cutter_sound ;
extern Sound plant_place;
extern Sound pea_shoot;
extern Sound potato ;  
extern Sound kill_zomb; 
extern bool ep1_initialized ;
extern bool ep2_initialized ;
extern bool ep3_initialized ;
extern bool ep4_initialized ;
extern bool menumusic_playing ; 
extern bool bg_music_playing ; 
extern bool keep_running  ; 
extern float survival_time ; 
extern bool lose_sound_played; 
extern  float ep4_last_survival_time ;
void draw_background(Texture2D grass ,Texture2D soil , Texture2D stone) ; 
void menu_upd_out()  ; 
void menu_upd_in(game_state *state) ; 
void ep_select_update_out() ;
void  ep_select_update_in(game_state *state) ;
void episode_one_out();
void episode_one_inside(game_state *state) ; 
void episode_two_out() ; 
void episode_two_inside(game_state *state) ;
void episode_three_out() ; 
void episode_three_inside(game_state *state) ;
void episode_four_out() ; 
void episode_four_inside(game_state *state) ;
void update_menu_music() ;

#endif