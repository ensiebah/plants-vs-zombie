#ifndef zombiecutter_h 
#define zombiecutter_h 
#include "raylib.h"
#include <stdbool.h>
#include <math.h>
#include "background.h"
#define max_zomb 60 
#define max_THINKER 30 
#define zombie_frame 23
#define PEA_DAMAGE 20 
#define zombie_damage 20.0f
#define THINKER_FRAME 15 
#define MAX_SURVIVAL_ZOMB 200 
typedef struct {
    Vector2 pos ; 
    float speed ; 
    float base_speed ; 
    bool slowed ;
    bool attacking ;  
    int health ; 
    bool alive ; 
    int frame ; 
    float frame_timer ; 
    float frame_counter ; 
    int lane ; 
    float attack_timer;
    float attack_delay;
    float spawn_time ;
    bool spawn ;
} zombie ; 
typedef struct {
    Vector2 pos ; 
    int lane ; 
    bool active ; 
    bool used ; 
    float speed ; 
} cutter ;
typedef struct {
    int n ; 
    float s; 
    float q ; 
    int has_cutter ; 
    float weight ; 
} lane_info ; 
extern Texture2D zombie_tex[zombie_frame] ; 
extern Texture2D cutter_tex ;
extern zombie zomb[MAX_SURVIVAL_ZOMB] ;
extern cutter cut[5] ; 
extern lane_info lanes[5] ; 
extern Texture2D thinker_flag ; 
extern Texture2D win_lose_tex ;
extern Rectangle thinker_frames[THINKER_FRAME] ;  
extern zombie thinker[MAX_SURVIVAL_ZOMB] ;
extern float game_time  ; 
extern float ep4_best_record ;
extern int alive_zomb_count ;
extern int alive_thinker_count;
void load_ep4_record();
void save_ep4_record(float new_time);
void zomb_intialize(int num_zombs ,  zombie zombs[]) ; 
void move_zomb(zombie zombs[] , int count , float delta ,  game_state *state, int num_thinker_current_level) ; 
void load_flag() ; 
void draw_zombi() ; 
void draw_zomb(zombie zombs[] , int num_zombs) ; 
void intia_cutter(cutter cutters[]) ;
void cutter_active(cutter cutters[]  , int lane) ; 
void update_cutter(cutter cutters[] , float delta) ; 
void draw_cutter(cutter cutters[] , Texture2D cutter_tex) ; 
void cutter_kill_zomb(cutter cutters[] , zombie zombs[] , int num_zombs) ; 
void zombie_attack_plant(float delta , int num_zombie , zombie zomb[]) ; 
float lane_weight(lane_info lanes) ; 
void thinker_attack(float delta , int num_thinker) ; 
void update_lane_weight() ;
void move_thinker(float delta , int num_thinker ,game_state *state, int num_zom_current_level) ; 
void load_zombie_texture() ;
void draw_bullet(void);
bool zombie_in_lane(int lane , int num_zombie , zombie zomb[]);
void draw_thinker(zombie thinker[] , int num_thinker) ; 
void thinker_intialize(int num_zombs) ; 
void win_game(int num_zom , int num_thinker ,  zombie zombs[] , zombie thinker[] , game_state *state) ; 
void spawn_zombie_day4(float delta , zombie zomb[]) ;
void check_cutter_trigger(int num_zomb , zombie zomb[] , cutter cutters[]) ;
void draw_end_screen(game_state *state , const char* message, Color textColor);
void reset_game(game_state *state);
bool is_path_blocked(float current_x , int current_lane , int num_zomb , int num_thinker) ;
#endif
